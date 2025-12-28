#include "EnvironmentSensor.h"
#include "Config.h"
#include "PinDefinitions.h"  // 添加这行
#include <Wire.h>

EnvironmentSensor::EnvironmentSensor() 
    : _dht(DHT_PIN, DHT22), _sgp30Found(false) {}

bool EnvironmentSensor::begin() {
    Serial.println("Initializing environment sensors...");
    
    // 初始化DHT22
    _dht.begin();
    

    // 检查SGP30是否存在
    Wire.beginTransmission(0x58);
    _sgp30Found = (Wire.endTransmission() == 0);
    
    Serial.printf("SGP30 %s\n", _sgp30Found ? "found" : "not found");
    
    return true;
}

bool EnvironmentSensor::readSGP30(uint16_t* eCO2, uint16_t* TVOC) {
    if (!_sgp30Found) return false;
    
    // 发送测量命令
    Wire.beginTransmission(0x58);
    Wire.write(0x20);
    Wire.write(0x08);
    if (Wire.endTransmission() != 0) {
        return false;
    }
    
    delay(12);
    
    // 读取数据
    Wire.requestFrom(0x58, 6);
    if (Wire.available() < 6) {
        return false;
    }
    
    uint8_t data[6];
    for (int i = 0; i < 6; i++) {
        data[i] = Wire.read();
    }
    
    *eCO2 = (data[0] << 8) | data[1];
    *TVOC = (data[3] << 8) | data[4];
    
    return true;
}

void EnvironmentSensor::readAll() {
    sensorReadings.environment.temperature = readTemperature();
    sensorReadings.environment.humidity = readHumidity();
    sensorReadings.environment.airQuality = readAirQuality();
    sensorReadings.environment.pressureDiff = readPressureDiff();
    
    Serial.printf("Environment: %.1f°C, %.1f%%, AQ: %d, PressureDiff: %d\n",
                 sensorReadings.environment.temperature,
                 sensorReadings.environment.humidity,
                 sensorReadings.environment.airQuality,
                 sensorReadings.environment.pressureDiff);
}

float EnvironmentSensor::readTemperature() {
    float temp = _dht.readTemperature();
    return isnan(temp) ? 25.0f : temp;
}

float EnvironmentSensor::readHumidity() {
    float humidity = _dht.readHumidity();
    return isnan(humidity) ? 50.0f : humidity;
}

int EnvironmentSensor::readAirQuality() {
    uint16_t eCO2, TVOC;
    if (readSGP30(&eCO2, &TVOC)) {
        int aqi = map(constrain(TVOC, 0, 1000), 0, 1000, 0, 100);
        return aqi;
    }
    
    // 模拟数据
    static int simulatedAQI = 35;
    simulatedAQI = constrain(simulatedAQI + random(-2, 3), 20, 60);
    return simulatedAQI;
}

int EnvironmentSensor::readPressureDiff() {
    const int numReadings = 5;
    long sum = 0;
    
    for (int i = 0; i < numReadings; i++) {
        sum += analogRead(PRESSURE_PIN);
        delay(2);
    }
    
    int average = sum / numReadings;
    int pressureDiff = map(average, 0, 4095, 0, 100);
    
    return constrain(pressureDiff, 0, 100);
}

bool EnvironmentSensor::isSGP30Found() const {
    return _sgp30Found;
}