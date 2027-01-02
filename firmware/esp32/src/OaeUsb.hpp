#pragma once
#include <esp_ota_ops.h>
#include <esp_system.h>
#include <mbedtls/base64.h>
#include <mbedtls/ecdsa.h>
#include <mbedtls/sha256.h>
#include <esp32-hal-i2c.h>
#include "Gyro.hpp"
#ifdef OAE_TOUCH
#include "C3Link.hpp"
#endif
#include "DialProtocol.h"
#include "UpdateKey.h"

#if !CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE || TRACK_ON_BOOT || WIFI_ENABLED
#error "OAE serial updates require rollback, tracking off at boot and Wi-Fi off"
#endif

// Arduino normally accepts a new image before setup(). Require the host's health check instead.
extern "C" bool verifyRollbackLater() { return true; }

String gpsAidCommand(char op,const uint8_t *xyz);
namespace OaeUsb {
static bool trial = false;
static uint32_t started;
static constexpr size_t slotSize = 0x140000;
static uint8_t frame[196];
static char line[270];
static uint8_t page[1024];

static bool correctBoard() {
    const uint8_t target[] = OAE_TARGET_MAC;
    static_assert(sizeof(target)==6, "Expected six MAC bytes");
    uint8_t addr[6];
    return esp_efuse_mac_get_default(addr)==ESP_OK && memcmp(target,addr,6)==0;
}

static bool parked() {
    return mount.getStatusString().startsWith("Parked,------,") &&
        mount.isSlewingIdle() && !mount.isGuiding() && !mount.isSlewingTRK() &&
        !mount.isAxisRunning(RA_STEPS) && !mount.isAxisRunning(DEC_STEPS) &&
        !mount.isRunningAZ() && !mount.isRunningALT();
}

static void begin() {
    esp_ota_img_states_t state;
    trial = esp_ota_get_state_partition(esp_ota_get_running_partition(), &state)==ESP_OK &&
        state==ESP_OTA_IMG_PENDING_VERIFY;
    started = millis();
}

static void tick() {
    if (trial && millis()-started > 90000U) {
        esp_ota_mark_app_invalid_rollback_and_reboot();
        ESP.restart();
    }
}

static void info() {
    const auto *p=esp_ota_get_running_partition();
    esp_app_desc_t desc;
    if (!correctBoard() || !p || esp_ota_get_partition_description(p,&desc)!=ESP_OK) {
        Serial.print("ERR,BOARD#"); return;
    }
    Serial.printf("%s,%s,%c,",OAE_USB_ID,p->label,trial?'T':'V');
    for (auto b:desc.app_elf_sha256) Serial.printf("%02X",b);
    Serial.print(",F460800#");
}

// A frame has no LX200 ':' or '#' delimiters, even if the ESP resets mid-transfer.
static bool fastLink=false;
static bool readLine() {
    const uint32_t t=millis();
    size_t n=0;
    while (millis()-t<(fastLink?3500U:12000U)) {
        int c=Serial.read();
        if (c<0) {delay(1); continue;}
        if (c=='\n') {line[n]=0; return n>1 && line[0]=='!';}
        if (c<33 || c>126 || n>=sizeof(line)-1) return false;
        line[n++]=char(c);
    }
    return false;
}
static bool decode(size_t expected) {
    size_t n=0;
    return readLine() && mbedtls_base64_decode(frame,sizeof(frame),&n,
        reinterpret_cast<const unsigned char*>(line+1),strlen(line+1))==0 && n==expected;
}
static uint32_t word(const uint8_t *p) {
    return uint32_t(p[0]) | uint32_t(p[1])<<8 | uint32_t(p[2])<<16 | uint32_t(p[3])<<24;
}

// Signed header = OAEUSB01, uint32 LE image size, SHA-256, P-256 signature (r||s).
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

static void normalRate() {
    if(!fastLink) return;
    Serial.flush();
    Serial.updateBaudRate(SERIAL_BAUDRATE);
    fastLink=false;
}
static const char* receive(bool fast=false) {
    if(trial || !correctBoard() || !parked()) return "ERR,NOT_IDLE#";
    auto current=esp_ota_get_running_partition();
    auto next=esp_ota_get_next_update_partition(nullptr);
    if(!current || !next || current->size!=slotSize || next->size!=slotSize ||
       esp_ota_get_boot_partition()!=current ||
       !((current->address==0x10000 && next->address==0x150000) ||
         (current->address==0x150000 && next->address==0x10000))) return "ERR,SLOTS#";
    if(fast) {
        Serial.print("SWITCH460800#");
        Serial.flush();
        delay(25);
        Serial.updateBaudRate(460800);
        fastLink=true;
        if(!readLine()) return "ERR,SPEED#";
        if(!strcmp(line,"!TEST")) {
            // No writes. Exercise full sized frames with deterministic content.
            for(unsigned i=0;i<128;i++) {
                Serial.printf("TEST,%u#",i);
                if(!decode(196)) return "ERR,TEST#";
                for(unsigned j=0;j<196;j++) if(frame[j]!=uint8_t(i+j)) return "ERR,DATA#";
            }
            return "TESTED#";
        }
        if(strcmp(line,"!FAST")) return "ERR,SPEED#";
    }
    Serial.print("HEADER#");
    if(!decode(108) || !authentic()) return "ERR,SIGNATURE#";
    const uint32_t size=word(frame+8);
    if(size<65536 || size>slotSize || size%16 || !parked()) return "ERR,BOUNDS#";
    uint8_t expected[32];
    memcpy(expected,frame+12,32);
    esp_ota_handle_t handle;
    if(esp_ota_begin(next,OTA_WITH_SEQUENTIAL_WRITES,&handle)!=ESP_OK) return "ERR,BEGIN#";
    for(uint32_t pos=0;pos<size;) {
        Serial.printf("NEXT,%u#",pos);
        uint32_t n=size-pos;
        if(n>192) n=192;
        if(!decode(n+4) || word(frame)!=pos || (!pos && frame[4]!=0xe9) ||
            esp_ota_write(handle,frame+4,n)!=ESP_OK) {
            esp_ota_abort(handle);
            return "ERR,FRAME#";
        }
        pos+=n;
    }
    if(esp_ota_end(handle)!=ESP_OK || !readback(next,size,expected)) return "ERR,IMAGE#";
    Serial.print("VERIFIED#");
    normalRate(); // Commit and reboot always use the normal baud rate.
    if(!readLine() || strcmp(line,"!COMMIT") || !parked()) return "ERR,CANCEL#";
    if(esp_ota_set_boot_partition(next)!=ESP_OK) return "ERR,SELECT#";
    Serial.print("REBOOT#");
    Serial.flush();
    delay(100);
    ESP.restart();
    return "ERR,REBOOT#";
}

#ifndef OAE_TOUCH
#include "DialRelay.hpp"
#endif
#ifdef OAE_TOUCH
#include "C3Relay.hpp"
#endif
static bool handle(const String& cmd) {
#ifdef OAE_TOUCH
    if(cmd==":XUF") {ScreenRelay::stats();return true;}
    if(cmd==":XUP" || cmd==":XUT") {ScreenRelay::handlePanel(cmd==":XUP");return true;}
    if(cmd==":XUD") {Serial.print("ERR,DIAL#");return true;}
#else
    if(cmd==":XUD") {
        if(trial || !correctBoard() || !parked() || !Gyro::beginDisplayUpdate()) {
            Serial.print("ERR,DIAL#"); return true;
        }
        const char *reply=Relay::run();
        Gyro::endDisplayUpdate();
        Serial.print(reply);
        return true;
    }
#endif
    if(cmd==":XUI") {info(); return true;}
    if(cmd==":XUC") {
        if(!trial || !parked() || esp_ota_mark_app_valid_cancel_rollback()!=ESP_OK) {
            Serial.print("ERR,CONFIRM#");
        } else {trial=false; Serial.print("ACCEPTED#");}
        return true;
    }
    if(cmd==":XU2") {
        const char *result=receive(true);
        Serial.print(result);
        normalRate();
        return true;
    }
    if(cmd==":XU1") {
        Serial.print(receive());
        return true;
    }
    if(cmd==":gP" || cmd==":gQ" || cmd.startsWith(":gA")) {
        if(trial || !correctBoard() || !parked()){Serial.print("AID,NOT_IDLE#");return true;}
        uint8_t xyz[12];size_t n=0;
        if(cmd[2]=='A' && (cmd.length()!=19 ||
            mbedtls_base64_decode(xyz,sizeof(xyz),&n,(const uint8_t*)cmd.c_str()+3,16)!=0 || n!=12)){
            Serial.print("AID,FORMAT#");return true;
        }
        Serial.print(gpsAidCommand(cmd[2],cmd[2]=='A'?xyz:nullptr));
        return true;
    }
    // While unconfirmed, permit only identification and status.
    if(trial && cmd!=":GVP" && cmd!=":GVN" && cmd!=":GX" && cmd!=":XGM") {
        Serial.print("ERR,TRIAL#"); return true;
    }
    return false;
}
}
