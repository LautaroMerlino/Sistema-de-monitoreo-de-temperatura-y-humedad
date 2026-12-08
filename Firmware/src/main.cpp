#include <Arduino.h>
#include "../include/uart.h"
#include "../include/SensorHumedad.h"
#include "../include/SensorTemperatura.h"
#include "../include/Pantalla.h"

void setup() {
  uartInit();
  sensorTemperaturaInit(); // DHT11
  pantallaInit();          // LCD 1602 por I2C
}

void loop() {
  uartRead();

  // Cada TIEMPO_LECTURA ms se mide con el DHT11, se actualizan las dos salidas PWM
  // y se muestran las mediciones en la pantalla
  static unsigned long ultimaLectura = 0;
  if (millis() - ultimaLectura >= TIEMPO_LECTURA) {
    ultimaLectura = millis();
    float temperatura = sensorTemperaturaLeer();
    float humedad = SensorHRead();
    pantallaMostrar(temperatura, humedad);
  }
  
  delay(1);
}