#pragma once
#include <Wire.h>
#include <DHT.h>
#include "Config.h"

class EnvironmentSensor {
private:
    DHT _dht;
    bool _sgp30Found;
    
    float readTemperature();
    float readHumidity();
    int readAirQuality();
    int readPressureDiff();
    bool readSGP30(uint16_t* eCO2, uint16_t* TVOC);
    bool initSGP30();
    
public:
    EnvironmentSensor();
    bool begin();
    void readAll();
    bool isSGP30Found() const;
};