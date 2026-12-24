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
namespace {
bool busReady=false, fresh=false;
angle_t filtered;
uint32_t lastGood=0;
uint32_t good=0,nacks=0,timeouts=0,other=0,rejected=0,probes=0,displayErrors=0,invalidFrames=0;
constexpr uint32_t timeoutMs=15;
// Use the same ESP32 I2C controller as Wire, with typed errors instead of
// Wire.requestFrom printing every failed transaction to the LX200 channel.
bool sensorOk(esp_err_t result) {
    if (result==ESP_OK) return true;
    if (result==ESP_ERR_TIMEOUT) ++timeouts;
    else if (result==ESP_FAIL) ++nacks;
    else ++other;
    return false;
}
bool readRegs(uint8_t addr, uint8_t reg, uint8_t* data, size_t length) {
    size_t got=0;
    if (!sensorOk(i2cWriteReadNonStop(0,addr,&reg,1,data,length,timeoutMs,&got))) return false;
    if (got==length) return true;
    ++other;
    return false;
}
}
String Gyro::diagnostics() {
    // Uptime, good samples, NACK, timeout, other, g rejected, MPU probes,
    // failed display transmissions, invalid frames, age of last good sample.
    String out="LV1,";
    out+=String(millis())+","+String(good)+","+String(nacks)+","+String(timeouts)+","+String(other)+",";
    out+=String(rejected)+","+String(probes)+","+String(displayErrors)+","+String(invalidFrames)+",";
    out+=(good ? String(millis()-lastGood) : String("-1"));
    return out+"#";
}
#endif

void Gyro::startup()
/* Starts up the MPU-6050 device.
   Reads the WHO_AM_I register to verify if the device is present.
   Wakes device from power-down.
   Sets accelerometers to minimum bandwidth to reduce measurement noise.
*/
{
    // Initialize interface to the MPU6050
    LOG(DEBUG_INFO, "[GYRO]:: Starting");
#if OAE_XIAO_LEVEL == 1
    if (isPresent) return;
    fresh=false;
#endif
    isPresent = false;
#if defined(GYRO_SDA_PIN) && defined(GYRO_SCL_PIN)
    static bool ready = false;
    if (!ready)
        ready = Wire.begin(GYRO_SDA_PIN, GYRO_SCL_PIN, 50000U);
    if (!ready)
        return;
#if OAE_XIAO_LEVEL == 1
    Wire.setTimeOut(10);
    busReady=true;
#endif
#else
    Wire.begin();
#endif

#if OAE_XIAO_LEVEL == 1
    ++probes;
    uint8_t id=0;
    if(!readRegs(MPU6050_I2C_ADDR,MPU6050_REG_WHO_AM_I,&id,1)) return;
    if(((id>>1)&0x3f)!=0x34) { ++other; return; }
    const uint8_t wake[]={MPU6050_REG_PWR_MGMT_1,0};
    const uint8_t bandwidth[]={MPU6050_REG_CONFIG,6};
    isPresent=sensorOk(i2cWrite(0,MPU6050_I2C_ADDR,wake,sizeof(wake),timeoutMs)) &&
              sensorOk(i2cWrite(0,MPU6050_I2C_ADDR,bandwidth,sizeof(bandwidth),timeoutMs));
#else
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

#endif
    LOG(DEBUG_INFO, "[GYRO]:: Started");
}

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
    if (fresh && millis()-lastGood < 100U) return filtered;
    angle_t missing;
    missing.pitchAngle=missing.rollAngle=NAN;
    return missing;
}

void Gyro::service(float pitchRef, float rollRef)
{
    static uint32_t sampled=0, probed=0, sent=0, interval=100;
    static bool tried=false;
    static uint8_t failures=0,emptySamples=0;
    static uint32_t lastMotion=0, previous=0;
    static bool bumped=false, haveVector=false;
    static float bx=0, by=0, bz=0;
    uint32_t now=millis();
    if (now-sampled<25U) return;
    sampled=now;
    if (!isPresent && (!tried || now-probed>=250U)) {
        tried=true;
        probed=now;
        startup();
        failures=emptySamples=0;
        return; // give MPU time to wake
    }
    if (!busReady) return;
    if (isPresent) {
        uint8_t raw[6];
        if (!readRegs(MPU6050_I2C_ADDR,MPU6050_REG_ACCEL_XOUT_H,raw,sizeof(raw))) {
            // Retry on the next 25 ms sample. Never extend the last-good timestamp.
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
                if (++emptySamples>=4) {isPresent=false; probed=now;}
            } else emptySamples=0;
            // Reject motion or a stuck sensor well outside one g (+/-2 g range).
            float g=sqrtf(x*x+y*y+z*z)/16384.f;
            // Compare all three axes against a slow baseline, even on samples
            // rejected for leveling. Latch a bump long enough for a 10 Hz packet.
            if (g>0.10f) {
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
            } else haveVector=false;
            if (g<0.85f || g>1.15f) {
                ++rejected;
                fresh=false;
            } else {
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
    if (now-sent<interval) return;
    sent=now;
    auto a=getCurrentAngles();
    float p=a.pitchAngle-pitchRef, r=a.rollAngle-rollRef;
    bool ok=isfinite(p) && isfinite(r) && fabsf(p)<=180 && fabsf(r)<=180;
    LevelLink::Frame frame;
    if (now-lastMotion>=400U) bumped=false;
    frame.set(ok,ok?lroundf(p*100):0,ok?lroundf(r*100):0,bumped);
    if (!ok) ++invalidFrames;
    if (i2cWrite(0,LevelLink::address,frame.bytes,LevelLink::length,timeoutMs)==ESP_OK) interval=100;
    else { ++displayErrors; interval=250; }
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
    if (!isPresent)
        return 99.0f;  // Gyro is not available

#if OAE_XIAO_LEVEL == 1
    uint8_t temp[2];
    if(!readRegs(MPU6050_I2C_ADDR,MPU6050_REG_TEMP_OUT_H,temp,2)) return 99.0f;
    int16_t tempValue=int16_t((uint16_t(temp[0])<<8)|temp[1]);
#else
    // Execute 2 byte read from MPU6050_REG_TEMP_OUT_H
    Wire.beginTransmission(MPU6050_I2C_ADDR);
    Wire.write(MPU6050_REG_TEMP_OUT_H);
    Wire.endTransmission(false);
    Wire.requestFrom(MPU6050_I2C_ADDR, 2, 1);            // Read 2 registers total, the temperature value is stored in 2 registers
    int16_t tempValue = Wire.read() << 8 | Wire.read();  // Raw Temperature value

#endif
    // Calculating the actual temperature value
    float result = static_cast<float>(tempValue) / 340.0f + 36.53f;
    return result;
}
#endif
