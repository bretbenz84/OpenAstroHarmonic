#include "../Configuration.hpp"
#include "Utility.hpp"
#include "Gyro.hpp"

#if USE_GYRO_LEVEL == 1

PUSH_NO_WARNINGS
    #include <Wire.h>  // I2C communication library
POP_NO_WARNINGS

/**
 * Tilt, roll, and temperature measurementusing the MPU-6050 MEMS gyro.
 * See: https://invensense.tdk.com/products/motion-tracking/6-axis/mpu-6050/
 * Datasheet: https://invensense.tdk.com/wp-content/uploads/2015/02/MPU-6000-Datasheet1.pdf
 * Register descriptions: https://invensense.tdk.com/wp-content/uploads/2015/02/MPU-6000-Register-Map1.pdf
 * */

bool Gyro::isPresent(false);
#if OAE_XIAO_LEVEL == 1
#include "LevelLink.hpp"
#include <esp32-hal-i2c.h>
#include "LevelBus.hpp"
namespace {
// Only worker touches the live sensor state. The loop never waits for I2C.
static SemaphoreHandle_t busLock=nullptr;
static portMUX_TYPE stateLock=portMUX_INITIALIZER_UNLOCKED;
static float pitchZero=0,rollZero=0;
struct Snapshot {
    angle_t angles;
    bool valid=false, present=false;
    float temperature=99;
    uint32_t at=0,good=0,nacks=0,timeouts=0,other=0,rejected=0,probes=0,displayErrors=0,invalidFrames=0;
};
static Snapshot published;
#ifdef OAE_TOUCH
uint32_t currentReplies=0,staleReplies=0,invalidReplies=0;
#endif
static Snapshot snapshot() {
    portENTER_CRITICAL(&stateLock);
    Snapshot copy=published;
    portEXIT_CRITICAL(&stateLock);
    return copy;
}
static bool fresh=false;
static angle_t filtered;
static float temperature=99;
static uint32_t lastGood=0;
static uint32_t good=0,nacks=0,timeouts=0,other=0,rejected=0,probes=0,displayErrors=0,invalidFrames=0;
bool sensorOk(esp_err_t result) {
    if (result==ESP_OK) return true;
    if (result==ESP_ERR_TIMEOUT) ++timeouts;
    else if (result==ESP_FAIL) ++nacks;
    else ++other;
    return false;
}
bool readRegs(uint8_t addr, uint8_t reg, uint8_t* data, size_t length) {
    return sensorOk(LevelBus::transfer(addr,&reg,1,data,length));
}
}
String Gyro::diagnostics() {
    auto v=snapshot();
    String out="LV1,";
    out+=String(millis())+","+String(v.good)+","+String(v.nacks)+","+String(v.timeouts)+","+String(v.other)+",";
    out+=String(v.rejected)+","+String(v.probes)+","+String(v.displayErrors)+","+String(v.invalidFrames)+",";
    out+=(v.good ? String(millis()-v.at) : String("-1"));
#ifdef OAE_TOUCH
    portENTER_CRITICAL(&stateLock);
    const uint32_t ok=currentReplies,old=staleReplies,bad=invalidReplies;
    portEXIT_CRITICAL(&stateLock);
    out+=","+String(ok)+","+String(old)+","+String(bad);
#endif
    return out+"#";
}
bool Gyro::available() { return snapshot().present; }
// FreeRTOS semaphore and tick macros cast their own handle types.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wuseless-cast"
void Gyro::startup() {
    if(busLock) return;
    busLock=xSemaphoreCreateMutex();
    if(!busLock) return;
    // Keep the level worker away from the stepper task on core 0.
    if(xTaskCreatePinnedToCore(worker,"Level",4096,nullptr,1,nullptr,1)!=pdPASS) {
        vSemaphoreDelete(busLock);
        busLock=nullptr;
    }
}
void Gyro::service(float pitchRef,float rollRef) {
    static uint32_t last=0;
    uint32_t now=millis();
    if(busLock && now-last<25U) return;
    last=now;
    portENTER_CRITICAL(&stateLock);
    pitchZero=pitchRef; rollZero=rollRef;
    portEXIT_CRITICAL(&stateLock);
    startup();
}
#ifdef OAE_TOUCH
// Only the existing sensor worker drives the shared pins. The main loop
// owns all motor commands and rejects replies for an older poll token.
namespace {
TouchLink::Status outbound;
TouchLink::Request inbound;
struct PanelRead {
    uint32_t token, duration;
    int result;
    TouchLink::Request bytes;
};
PanelRead reads[2]={};
uint32_t writeErrors=0, readErrors=0;
bool haveStatus=false,haveReply=false;
void servicePanelBus() {
    TouchLink::Status packet;
    portENTER_CRITICAL(&stateLock);
    bool send=haveStatus;
    if(send) { packet=outbound; haveStatus=false; }
    portEXIT_CRITICAL(&stateLock);
    if(send) {
        if(LevelBus::transfer(TouchLink::address,reinterpret_cast<const uint8_t*>(&packet),
                              sizeof(packet),nullptr,0,25000U)!=ESP_OK) {
            ++displayErrors;
            portENTER_CRITICAL(&stateLock);
            ++writeErrors;
            portEXIT_CRITICAL(&stateLock);
            return;
        }
        // Keep the bus quiet until the C3's one preloaded response is read.
        // Only this worker waits. Never drain the FIFO a second time.
        vTaskDelay(pdMS_TO_TICKS(3)+1);
        TouchLink::Request request={};
        const uint32_t started=micros();
        const esp_err_t result=LevelBus::transfer(TouchLink::address,nullptr,0,
            reinterpret_cast<uint8_t*>(&request),sizeof(request),sizeof(request)>10 ? 25000U : 12000U);
        const uint32_t elapsed=micros()-started;
        portENTER_CRITICAL(&stateLock);
        reads[1]=reads[0];
        reads[0]=PanelRead{packet.token,elapsed,int(result),request};
        if(result!=ESP_OK) {
            ++readErrors;
            ++displayErrors;
            portEXIT_CRITICAL(&stateLock);
            return;
        }
        if(!TouchLink::valid(request)) ++invalidReplies;
        else if(request.token!=packet.token) ++staleReplies;
        else ++currentReplies;
        inbound=request;
        haveReply=true;
        portEXIT_CRITICAL(&stateLock);
    }
}
}
String Gyro::panelTrace() {
    PanelRead copy[2];
    portENTER_CRITICAL(&stateLock);
    memcpy(copy,reads,sizeof(copy));
    const uint32_t we=writeErrors,re=readErrors;
    portEXIT_CRITICAL(&stateLock);
    String out=String("P1,")+String(we)+","+String(re);
    const char *hex="0123456789ABCDEF";
    for(const auto &r:copy) {
        out+=","+String(r.token)+","+String(r.duration)+","+String(r.result)+",";
        const auto *bytes=reinterpret_cast<const uint8_t*>(&r.bytes);
        for(size_t i=0;i<sizeof(r.bytes);++i) {
            out+=hex[bytes[i]>>4];
            out+=hex[bytes[i]&15];
        }
    }
    return out+"#";
}
void Gyro::postPanel(const TouchLink::Status &status) {
    portENTER_CRITICAL(&stateLock);
    outbound=status;
    haveStatus=true;
    haveReply=false;
    portEXIT_CRITICAL(&stateLock);
}
bool Gyro::takePanel(TouchLink::Request &request) {
    portENTER_CRITICAL(&stateLock);
    bool ok=haveReply;
    if(ok) request=inbound;
    haveReply=false;
    portEXIT_CRITICAL(&stateLock);
    return ok;
}
#endif
void Gyro::worker(void *) {
    bool initialized=false;
    for(;;) {
        if(xSemaphoreTake(busLock,portMAX_DELAY)==pdTRUE) {
            if(!initialized) { LevelBus::begin(); initialized=true; }
            portENTER_CRITICAL(&stateLock);
            float p=pitchZero,r=rollZero;
            portEXIT_CRITICAL(&stateLock);
            sample(p,r);
#ifdef OAE_TOUCH
            servicePanelBus();
#endif
            portENTER_CRITICAL(&stateLock);
            published.angles=filtered;
            published.valid=fresh;
            published.present=isPresent;
            published.temperature=temperature;
            published.at=lastGood;
            published.good=good; published.nacks=nacks; published.timeouts=timeouts;
            published.other=other; published.rejected=rejected; published.probes=probes;
            published.displayErrors=displayErrors; published.invalidFrames=invalidFrames;
            portEXIT_CRITICAL(&stateLock);
            xSemaphoreGive(busLock);
        }
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}
bool Gyro::beginDisplayUpdate() {
    if(!busLock || xSemaphoreTake(busLock,pdMS_TO_TICKS(150))!=pdTRUE) return false;
    LevelBus::releaseLines();
    if(i2cInit(0,GYRO_SDA_PIN,GYRO_SCL_PIN,50000U)==ESP_OK) return true;
    LevelBus::begin();
    xSemaphoreGive(busLock);
    return false;
}
void Gyro::endDisplayUpdate() {
    i2cDeinit(0);
    LevelBus::begin();
    xSemaphoreGive(busLock);
}
#pragma GCC diagnostic pop
void Gyro::probe() {
    fresh=false;
    ++probes;
    uint8_t id=0;
    if(!readRegs(MPU6050_I2C_ADDR,MPU6050_REG_WHO_AM_I,&id,1)) return;
    if(((id>>1)&0x3f)!=0x34) { ++other; return; }
    const uint8_t wake[]={MPU6050_REG_PWR_MGMT_1,0};
    const uint8_t bandwidth[]={MPU6050_REG_CONFIG,6};
    isPresent=sensorOk(LevelBus::transfer(MPU6050_I2C_ADDR,wake,sizeof(wake))) &&
              sensorOk(LevelBus::transfer(MPU6050_I2C_ADDR,bandwidth,sizeof(bandwidth)));
}
#else
void Gyro::startup() {
    LOG(DEBUG_INFO, "[GYRO]:: Starting");
    isPresent=false;
#if defined(GYRO_SDA_PIN) && defined(GYRO_SCL_PIN)
    static bool ready=false;
    if(!ready) ready=Wire.begin(GYRO_SDA_PIN,GYRO_SCL_PIN,50000U);
    if(!ready) return;
#else
    Wire.begin();
#endif
    // Execute 1 byte read from MPU6050_REG_WHO_AM_I
    // This is a read-only register which should have the value 0x68
    Wire.beginTransmission(MPU6050_I2C_ADDR);
    Wire.write(MPU6050_REG_WHO_AM_I);
    if (Wire.endTransmission(true) != 0)
    {
        isPresent = false;
        return;
    }
    if (Wire.requestFrom(MPU6050_I2C_ADDR, 1, 1) != 1)
        return;
    byte id   = (Wire.read() >> 1) & 0x3F;
    isPresent = (id == 0x34);
    if (!isPresent)
    {
        LOG(DEBUG_INFO, "[GYRO]:: Not found!");
        return;
    }

    // Execute 1 byte write to MPU6050_REG_PWR_MGMT_1
    Wire.beginTransmission(MPU6050_I2C_ADDR);
    Wire.write(MPU6050_REG_PWR_MGMT_1);
    Wire.write(0);  // Disable sleep, 8 MHz clock
    if (Wire.endTransmission(true) != 0)
    {
        isPresent = false;
        return;
    }

    // Execute 1 byte write to MPU6050_REG_PWR_MGMT_1
    Wire.beginTransmission(MPU6050_I2C_ADDR);
    Wire.write(MPU6050_REG_CONFIG);
    Wire.write(6);  // 5Hz bandwidth (lowest) for smoothing
    if (Wire.endTransmission(true) != 0)
    {
        isPresent = false;
        return;
    }

    LOG(DEBUG_INFO, "[GYRO]:: Started");
}
#endif

void Gyro::shutdown()
/* Shuts down the MPU-6050 device.
   Currently does nothing.
*/
{
    LOG(DEBUG_INFO, "[GYRO]: Shutdown");
    // Nothing to do
}

#if OAE_XIAO_LEVEL == 1
angle_t Gyro::getCurrentAngles()
{
    auto v=snapshot();
    if (v.valid && millis()-v.at < 100U) return v.angles;
    angle_t missing;
    missing.pitchAngle=missing.rollAngle=NAN;
    return missing;
}

void Gyro::sample(float pitchRef, float rollRef)
{
    static uint32_t sampled=0, probed=0, sent=0, interval=100;
    static bool tried=false;
    static uint8_t failures=0,emptySamples=0,retries=0;
    static uint32_t lastMotion=0, previous=0;
    static bool bumped=false, haveVector=false;
    static float bx=0, by=0, bz=0;
    uint32_t now=millis();
    if (!retries && now-sampled<25U) return;
    sampled=now;
    if (!isPresent && (!tried || now-probed>=250U)) {
        tried=true;
        probed=now;
        probe();
        retries=failures=emptySamples=0;
        return; // give MPU time to wake
    }

    if (isPresent) {
        uint8_t raw[8];
        if (!readRegs(MPU6050_I2C_ADDR,MPU6050_REG_ACCEL_XOUT_H,raw,sizeof(raw))) {
            // Retry only on a later worker tick. A failed read never refreshes lastGood.
            if (++retries<=2) return;
            retries=0;
            if (++failures>=3) {
                fresh=isPresent=haveVector=false;
                probed=now;
            }
        } else {
            failures=0;
            auto axis=[&raw](int i) -> float {
                return int16_t((uint16_t(raw[i])<<8)|raw[i+1]);
            };
            float x=axis(0), y=axis(2), z=axis(4);

            if (x==0 && y==0 && z==0) {
                if (++emptySamples>=9) {isPresent=false; probed=now; retries=0;}
            } else emptySamples=0;
            // Reject motion or a stuck sensor well outside one g (+/-2 g range).
            float g=sqrtf(x*x+y*y+z*z)/16384.f;
            const bool plausible=g>=0.85f && g<=1.15f;
            // Do not feed corrupt vectors into the motion baseline or angle filter.
            if (plausible) {
                if (haveVector && now-previous<150U) {
                    float dx=x-bx, dy=y-by, dz=z-bz;
                    constexpr float threshold=0.12f*16384.f;
                    if (dx*dx+dy*dy+dz*dz >= threshold*threshold) {
                        bumped=true;
                        lastMotion=now;
                    }
                    bx+=0.125f*dx; by+=0.125f*dy; bz+=0.125f*dz;
                } else {
                    bx=x; by=y; bz=z;
                }
                haveVector=true;
                previous=now;
            }
            if (!plausible) {
                ++rejected;
                if (isPresent && ++retries<=2) return;
                retries=0;
                if (g>1.15f) { bumped=true; lastMotion=now; }
            } else {
                retries=0;
                temperature=axis(6)/340.0f+36.53f;
#if GYRO_AXIS_SWAP == 1
                float tmp=x; x=y; y=tmp;
#endif
                float pitch=atan2f(-x,sqrtf(y*y+z*z))*RAD_TO_DEG;
                float roll=atan2f(-y,sqrtf(x*x+z*z))*RAD_TO_DEG;
                float k=(fresh && now-lastGood<300U)?0.20f:1.f;
                filtered.pitchAngle+=k*(pitch-filtered.pitchAngle);
                filtered.rollAngle+=k*(roll-filtered.rollAngle);
                ++good;
                lastGood=now;
                fresh=true;
            }
        }
    }
    // A single bad burst may reuse only a still-fresh sample.
    if (millis()-lastGood>=100U) fresh=false;
    if (now-sent<interval) return;
    sent=now;
    const auto &a=filtered;
    float p=a.pitchAngle-pitchRef, r=a.rollAngle-rollRef;
    bool ok=fresh && millis()-lastGood<100U && isfinite(p) && isfinite(r) && fabsf(p)<=180 && fabsf(r)<=180;
    LevelLink::Frame frame;
    if (now-lastMotion>=400U) bumped=false;
    frame.set(ok,ok?lroundf(p*100):0,ok?lroundf(r*100):0,bumped);
    if (!ok) ++invalidFrames;
#ifdef OAE_TOUCH
    (void)frame;
#else
    if (LevelBus::transfer(LevelLink::address,frame.bytes,LevelLink::length)==ESP_OK) interval=100;
    else { ++displayErrors; interval=250; }
#endif
}
#else
angle_t Gyro::getCurrentAngles()
/* Returns roll & tilt angles from MPU-6050 device in angle_t object in degrees.
   Return invalid angles if the sensor is absent or a sample is incomplete.
*/
{
    const int windowSize = 16;
    // Read the accelerometer data
    struct angle_t result;
    result.pitchAngle = 0;
    result.rollAngle  = 0;
    if (!isPresent)
    {
        result.pitchAngle = result.rollAngle = NAN;
        return result;
    }

    for (int i = 0; i < windowSize; i++)
    {
        // Read one complete XYZ sample.
        Wire.beginTransmission(MPU6050_I2C_ADDR);
        Wire.write(MPU6050_REG_ACCEL_XOUT_H);
        if (Wire.endTransmission(false) != 0 || Wire.requestFrom(MPU6050_I2C_ADDR, 6, 1) != 6)
        {
            result.pitchAngle = result.rollAngle = NAN;
            return result;
        }

        int16_t AcX = Wire.read() << 8 | Wire.read();  // X-axis value
        int16_t AcY = Wire.read() << 8 | Wire.read();  // Y-axis value
        int16_t AcZ = Wire.read() << 8 | Wire.read();  // Z-axis value

        // Calculating the Pitch angle (rotation around Y-axis)
        result.pitchAngle += ((atanf(-1 * AcX / sqrtf(powf(AcY, 2) + powf(AcZ, 2))) * 180.0f / static_cast<float>(PI)) * 2.0f) / 2.0f;
        // Calculating the Roll angle (rotation around X-axis)
        result.rollAngle += ((atanf(-1 * AcY / sqrtf(powf(AcX, 2) + powf(AcZ, 2))) * 180.0f / static_cast<float>(PI)) * 2.0f) / 2.0f;

        delay(10);  // Decorrelate measurements
    }

    result.pitchAngle /= windowSize;
    result.rollAngle /= windowSize;
    #if GYRO_AXIS_SWAP == 1
    float temp        = result.pitchAngle;
    result.pitchAngle = result.rollAngle;
    result.rollAngle  = temp;
    #endif
    return result;
}

#endif
float Gyro::getCurrentTemperature()
/* Returns MPU-6050 device temperature in degree C.
   If MPU-6050 is not found then returns 99 (C).
*/
{
#if OAE_XIAO_LEVEL == 1
    auto v=snapshot();
    return (v.valid && millis()-v.at<100U)?v.temperature:99.0f;
#else
    if (!isPresent) return 99.0f;
    // Execute 2 byte read from MPU6050_REG_TEMP_OUT_H
    Wire.beginTransmission(MPU6050_I2C_ADDR);
    Wire.write(MPU6050_REG_TEMP_OUT_H);
    Wire.endTransmission(false);
    Wire.requestFrom(MPU6050_I2C_ADDR, 2, 1);            // Read 2 registers total, the temperature value is stored in 2 registers
    int16_t tempValue = Wire.read() << 8 | Wire.read();  // Raw Temperature value

    // Calculating the actual temperature value
    float result = static_cast<float>(tempValue) / 340.0f + 36.53f;
    return result;
#endif
}
#endif
