#include "../include/Pantalla.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

static LiquidCrystal_I2C lcd(PANTALLA_DIR, 16, 2);

void pantallaInit(void) {
    Wire.begin(PANTALLA_SDA, PANTALLA_SCL);
    lcd.init();
    lcd.backlight();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Iniciando...    ");
}

void pantallaMostrar(float temperatura, float humedad) {
    char linea1[17];
    char linea2[17];

    if (isnan(temperatura) || isnan(humedad) || temperatura < 0 || humedad < 0) {
        snprintf(linea1, sizeof(linea1), "Error de sensor  ");
        snprintf(linea2, sizeof(linea2), "                ");
    } else {
        snprintf(linea1, sizeof(linea1), "Temp: %5.1f %cC   ", temperatura, (char)223); //233 es el simbolo de grado
        snprintf(linea2, sizeof(linea2), "Hum:  %5.1f %%    ", humedad);
    }

    lcd.setCursor(0, 0);
    lcd.print(linea1);
    lcd.setCursor(0, 1);
    lcd.print(linea2);
}