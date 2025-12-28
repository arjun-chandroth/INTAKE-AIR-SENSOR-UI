#include "DFRobot_AirQualitySensor.h"
#include "Wire.h"
#include "esp_log.h"

static const char *TAG = "PM25_CPP";
static DFRobot_AirQualitySensor* g_pm25_sensor = NULL;

// Define global Wire instance
TwoWire Wire;

extern "C" {
    void pm25_cpp_init(void)
    {
        if (g_pm25_sensor == NULL) {
            g_pm25_sensor = new DFRobot_AirQualitySensor(&Wire, 0x19);
            
            if (g_pm25_sensor->begin()) {
                uint8_t version = g_pm25_sensor->gainVersion();
                ESP_LOGI(TAG, "PM2.5 Sensor initialized! Version: 0x%02X", version);
            } else {
                ESP_LOGE(TAG, "PM2.5 Sensor not found!");
                delete g_pm25_sensor;
                g_pm25_sensor = NULL;
            }
        }
    }
    
    uint16_t pm25_cpp_get_pm1_0(void)
    {
        if (g_pm25_sensor == NULL) return 0;
        return g_pm25_sensor->gainParticleConcentration_ugm3(PARTICLE_PM1_0_ATMOSPHERE);
    }
    
    uint16_t pm25_cpp_get_pm2_5(void)
    {
        if (g_pm25_sensor == NULL) return 0;
        return g_pm25_sensor->gainParticleConcentration_ugm3(PARTICLE_PM2_5_ATMOSPHERE);
    }
    
    uint16_t pm25_cpp_get_pm10(void)
    {
        if (g_pm25_sensor == NULL) return 0;
        return g_pm25_sensor->gainParticleConcentration_ugm3(PARTICLE_PM10_ATMOSPHERE);
    }
}
