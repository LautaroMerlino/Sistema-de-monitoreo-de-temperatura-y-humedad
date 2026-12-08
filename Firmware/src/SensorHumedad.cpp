#include <Arduino.h>
#include "SensorHumedad.h"
#include "SensorTemperatura.h"

float SensorHRead(){
  return sensorHumedadLeer(); // % de humedad relativa medido por el DHT11 (-1.0 si falla)
}