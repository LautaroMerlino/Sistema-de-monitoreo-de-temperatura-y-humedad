#include "SensorTemperatura.h"

DHT dht(PIN_SENSOR_TEMP, DHT_TYPE);

void sensorTemperaturaInit(void) {
    dht.begin();
}

float sensorTemperaturaLeer(void) {
    float temperatura = dht.readTemperature();
    if (isnan(temperatura)) {
        return -1.0; // Indicar error (el mensaje ERROR lo envia uart.cpp)
    }
    return temperatura;
}

void sensorTemperaturaEnviar(float temperatura) {
    Serial.print("T:");
    Serial.println(temperatura, 1);
}

float sensorHumedadLeer(void) {
    float humedad = dht.readHumidity(); // % de humedad relativa del mismo DHT11
    if (isnan(humedad)) {
        return -1.0; // Indicar error
    }
    return humedad;
}

void sensorHumedadEnviar(float humedad) {
    Serial.print("H:");
    Serial.println(humedad, 1);
}