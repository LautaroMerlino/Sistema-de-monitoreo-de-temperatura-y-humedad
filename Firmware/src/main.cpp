#include <Arduino.h>
#include "../include/uart.h"
#include "../include/SensorHumedad.h"
#include "../include/SensorTemperatura.h"
#include "../include/Pantalla.h"

void setup() {
  uartInit();
  sensorTemperaturaInit(); // DHT11 + salida PWM de temperatura
  SensorHInit();           // salida PWM de humedad
  pantallaInit();          // LCD 1602 por I2C
}

void loop() {
  uartRead();

  // Cada TIEMPO_LECTURA ms se mide con el DHT11, se actualizan las dos salidas PWM
  // y se muestran las mediciones en la pantalla
  static unsigned long ultimaLectura = 0;
  if (millis() - ultimaLectura >= TIEMPO_LECTURA) {
    ultimaLectura = millis();
    float temperatura = sensorTemperaturaLeer();  // actualiza el PWM de temperatura
    float humedad = SensorHRead();
    if (humedad >= 0) {
      PWMWrite(humedad);                          // actualiza el PWM de humedad
    }
    pantallaMostrar(temperatura, humedad);
  }
  //otras actividades no bloqueantes
  delay(1);
}