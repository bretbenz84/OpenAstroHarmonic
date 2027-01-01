#pragma once

#if USE_GYRO_LEVEL == 1
struct angle_t {
    float pitchAngle = 0;
    float rollAngle  = 0;
};

#ifdef OAE_TOUCH
#include "TouchLink.hpp"
#endif
class Gyro
{
  public:
    static void startup();
#ifdef OAE_TOUCH
    static String panelTrace();
    static void postPanel(const TouchLink::Status &status);
    static bool takePanel(TouchLink::Request &request);
#endif
#if OAE_XIAO_LEVEL == 1
    static String diagnostics();
    static void service(float pitchRef, float rollRef);
#endif
#if OAE_XIAO_LEVEL == 1
    static bool available();
    static bool beginDisplayUpdate();
    static void endDisplayUpdate();
#else
    static bool available() { return isPresent; }
#endif
    static void shutdown();
    static angle_t getCurrentAngles();
    static float getCurrentTemperature();

  private:
#if OAE_XIAO_LEVEL == 1
    static void probe();
    static void sample(float pitchRef, float rollRef);
    static void worker(void *);
#endif
    // MPU6050 constants
    enum
    {
        MPU6050_I2C_ADDR = 0x68,  // I2C address of the MPU6050 accelerometer

        // Register addresses
        MPU6050_REG_CONFIG       = 0x1A,
        MPU6050_REG_ACCEL_XOUT_H = 0x3B,
        MPU6050_REG_TEMP_OUT_H   = 0x41,
        MPU6050_REG_PWR_MGMT_1   = 0x6B,
        MPU6050_REG_WHO_AM_I     = 0x75
    };

    static bool isPresent;  // True if gyro correctly detected on startup
};
#endif
