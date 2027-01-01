#pragma once
#include "C3Link.hpp"
#include <esp_ota_ops.h>
#include <esp_system.h>
#include <mbedtls/ecdsa.h>
#include <mbedtls/sha256.h>
#include "UpdateKey.h"
#if !CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE || !CONFIG_IDF_TARGET_ESP32C3
#error "C3 screen updates require the rollback bootloader"
#endif
extern "C" bool verifyRollbackLater() {return true;}
namespace ScreenOta {
using namespace C3Link;
// Keep a model identifier in the application for the Windows signing tool.
static const char *marker="OAH-C3-PANEL-OTA-v1";
static portMUX_TYPE lock=portMUX_INITIALIZER_UNLOCKED;
static Report report={};
static uint8_t frame[108],page[1024],block[chunk];
static uint32_t started,last,receivedCount,total;
static uint16_t used;
static bool cancel,commit;
static esp_ota_handle_t handle;
static const esp_partition_t *target;
static uint32_t word(const uint8_t *p) {
    return uint32_t(p[0]) | uint32_t(p[1])<<8 | uint32_t(p[2])<<16 | uint32_t(p[3])<<24;
}
static bool authentic(const char* type="OAEUSB01") {
    uint8_t digest[32];
    if (memcmp(frame,type,8) || mbedtls_sha256_ret(frame,44,digest,0)) return false;
    mbedtls_ecdsa_context ctx;
    mbedtls_ecdsa_init(&ctx);
    mbedtls_mpi r,s;
    mbedtls_mpi_init(&r); mbedtls_mpi_init(&s);
    const bool ok = !mbedtls_ecp_group_load(&ctx.grp, MBEDTLS_ECP_DP_SECP256R1) &&
        !mbedtls_ecp_point_read_binary(&ctx.grp,&ctx.Q,signingKey,sizeof(signingKey)) &&
        !mbedtls_ecp_check_pubkey(&ctx.grp,&ctx.Q) &&
        !mbedtls_mpi_read_binary(&r,frame+44,32) && !mbedtls_mpi_read_binary(&s,frame+76,32) &&
        !mbedtls_ecdsa_verify(&ctx.grp,digest,32,&ctx.Q,&r,&s);
    mbedtls_mpi_free(&s); mbedtls_mpi_free(&r);
    mbedtls_ecdsa_free(&ctx);
    return ok;
}

static bool readback(const esp_partition_t* part,uint32_t size,const uint8_t *expected) {
    uint8_t digest[32];
    mbedtls_sha256_context sha;
    mbedtls_sha256_init(&sha);
    bool ok=mbedtls_sha256_starts_ret(&sha,0)==0;
    for(uint32_t pos=0;ok && pos<size;pos+=sizeof(page)) {
        size_t n=size-pos;
        if(n>sizeof(page)) n=sizeof(page);
        ok=esp_partition_read(part,pos,page,n)==ESP_OK && mbedtls_sha256_update_ret(&sha,page,n)==0;
        if(pos%32768==0) delay(1);
    }
    ok=ok && !mbedtls_sha256_finish_ret(&sha,digest) && !memcmp(digest,expected,32);
    mbedtls_sha256_free(&sha);
    return ok;
}


inline void begin() {
    const auto *p=esp_ota_get_running_partition();
    target=esp_ota_get_next_update_partition(nullptr);
    esp_app_desc_t desc;
    esp_ota_img_states_t state;
    bool pending=esp_ota_get_state_partition(p,&state)==ESP_OK && state==ESP_OTA_IMG_PENDING_VERIFY;
    report.tag=0xC4;
    report.state=pending?Trial:Ready;
    report.slot=p->subtype-ESP_PARTITION_SUBTYPE_APP_OTA_0;
    esp_efuse_mac_get_default(report.mac);
    if(esp_ota_get_partition_description(p,&desc)==ESP_OK) memcpy(report.id,desc.app_elf_sha256,8);
    started=millis();
    Serial.println(marker);
}
inline void pollSeen() {
    portENTER_CRITICAL(&lock);
    ++receivedCount;
    portEXIT_CRITICAL(&lock);
}
// Wire task: accept only ordered fragments, no flash operations.
inline void receive(const Packet& p) {
    if(p.tag!=0xc3 || check(p)!=p.crc) return;
    if(p.op==Query) {
        portENTER_CRITICAL(&lock);
        Report snapshot=report;
        portEXIT_CRITICAL(&lock);
        snapshot.crc=check(snapshot);
        I2C0.fifo_conf.tx_fifo_rst=1;
        I2C0.fifo_conf.tx_fifo_rst=0;
        Wire.slaveWrite((const uint8_t*)&snapshot,sizeof(snapshot));
        return;
    }
    portENTER_CRITICAL(&lock);
    if(p.op==Abort) cancel=true;
    if(p.op==Commit && report.state==Verified && p.pos==total) commit=true;
    if(p.op==Header && (report.state==Ready || report.state==Failed) && !p.pos) {
        report.pos=0;report.error=0;used=0;cancel=false;commit=false;
        report.state=Loading;total=0;
    }
    if(report.state==Loading && ((total && p.op==Data) || (!total && p.op==Header))) {
        const uint32_t size=total?total:sizeof(frame);
        if(p.pos==report.pos+used && p.pos<size) {
            size_t n=size-p.pos;
            if(n>sizeof(p.data)) n=sizeof(p.data);
            if(n+used<=(total?sizeof(block):sizeof(frame))) {
                memcpy((total?block:frame)+used,p.data,n);
                used+=n;
                last=millis();
                if(used==chunk || p.pos+n==size) report.state=Writing;
            }
        }
    }
    portEXIT_CRITICAL(&lock);
}
static void finish(uint8_t state,uint8_t error=0,uint32_t size=0,uint32_t pos=0) {
    if(state==Failed && handle) {esp_ota_abort(handle);handle=0;}
    portENTER_CRITICAL(&lock);
    report.state=state;report.error=error;report.pos=pos;
    used=0;total=size;last=millis();
    portEXIT_CRITICAL(&lock);
}
inline bool tick() {
    portENTER_CRITICAL(&lock);
    const Report s=report;
    const uint32_t age=millis()-last, good=receivedCount;
    const bool aborting=cancel,apply=commit;
    portEXIT_CRITICAL(&lock);
    if(s.state==Trial) {
        if(good>=12 && millis()-started>3000 && esp_ota_mark_app_valid_cancel_rollback()==ESP_OK)
            finish(Ready);
        else if(millis()-started>45000) {esp_ota_mark_app_invalid_rollback_and_reboot();ESP.restart();}
        return false;
    }
    if(s.state==Ready || s.state==Failed) return false;
    if(aborting || age>18000) {finish(Failed,1);return false;}
    if(s.state==Writing) {
        if(!total) {
            uint32_t size=word(frame+8);
            if(!authentic("OAEC3V01") || !target || target==esp_ota_get_running_partition() ||
               esp_ota_get_boot_partition()!=esp_ota_get_running_partition() ||
               size<65536 || size>target->size) finish(Failed,2);
            else if(esp_ota_begin(target,OTA_WITH_SEQUENTIAL_WRITES,&handle)!=ESP_OK) finish(Failed,3);
            else finish(Loading,0,size);
        } else {
            const uint32_t end=s.pos+used;
            if((!s.pos && (block[0]!=0xe9 || block[12]!=5 || block[13]!=0)) ||
               esp_ota_write(handle,block,used)!=ESP_OK) finish(Failed,4);
            else if(end==total) {
                esp_err_t result=esp_ota_end(handle);handle=0;
                if(result!=ESP_OK || !readback(target,total,frame+12)) finish(Failed,5);
                else finish(Verified,0,total,end);
            } else finish(Loading,0,total,end);
        }
    } else if(s.state==Verified && apply) {
        if(esp_ota_set_boot_partition(target)!=ESP_OK) finish(Failed,6);
        else {finish(Restarting);delay(50);ESP.restart();}
    }
    delay(1);
    return true;
}
}
