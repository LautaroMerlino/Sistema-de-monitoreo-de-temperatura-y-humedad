# Sistema de monitoreo de temperatura y humedad

Proyecto final de la parte teorica de la materia. Es una mejora del sistema de monitoreo hecho en la parte práctica de Informática II: una placa ESP32-S3 mide temperatura y humedad con un sensor DHT11, envía los datos por puerto serie a una computadora (interfaz gráfica en Python) y ahora además los muestra en una pantalla LCD 1602 conectada por I2C.

**UTN FRSFCO** · Integrantes: Merlino, Noriega

## Hardware

- Placa ESP32-S3-DevKitC-1
- Sensor DHT11
- Pantalla LCD 1602 (16 columnas x 2 renglones) con módulo I2C (PCF8574T)

## Conexiones

**DHT11**

- S (señal): GPIO15
- +: 3V3
- -: GND

**LCD (I2C)**

- SDA: GPIO10
- SCL: GPIO11
- VCC: 3V3
- GND: GND

**Otras salidas**

- PWM de temperatura: GPIO13
- PWM de humedad: GPIO38
- LED integrado: GPIO48

La dirección I2C de la pantalla es `0x27`.

## Estructura del repositorio

- `Firmware/`: proyecto de PlatformIO (código de la ESP32-S3)
- `Software/`: interfaz gráfica en Python
- `Documentacion/`: diagrama y documentación

## Firmware

Se desarrolló en PlatformIO con el framework de Arduino. Librerías:

- DHT sensor library 1.4.7 (Adafruit)
- LiquidCrystal_I2C 1.1.4 (Schwartz)

Abrir la carpeta `Firmware` como espacio de trabajo en VS Code y, desde ahí:

```powershell
pio run
```

```powershell
pio run -t upload
```

## Interfaz gráfica

Requiere Python 3 y pyserial:

```powershell
pip install pyserial
```

```powershell
python Software\interfaz.py
```

En la interfaz se elige el puerto COM donde aparece la placa y se conecta.

## Protocolo serie

9600 baudios, 8N1. Cada comando se responde con una línea:

- `E` o `A`: responde `OK`
- `T`: responde la temperatura
- `H`: responde la humedad
- `S`: responde `T:xx.x;H:xx.x`
- Cualquier otro comando: responde `ERROR`

## Pantalla LCD

Se actualiza cada 1 segundo con las últimas mediciones.

Si el sensor no responde, muestra `Error de sensor`.