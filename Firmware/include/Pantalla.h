#ifndef PANTALLA_H
#define PANTALLA_H

#include <Arduino.h>

#define PANTALLA_SDA 10 // GPIO10
#define PANTALLA_SCL 11 // GPIO11
#define PANTALLA_DIR 0x27

void pantallaInit(void);
void pantallaMostrar(float temperatura, float humedad);

#endif
