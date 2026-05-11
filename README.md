# esp32_led_pro

Proyecto de PlatformIO para ESP32 (Arduino) con una librería simple para controlar un LED.

## ¿Qué hace?
- Inicializa la comunicación serial.
- Configura un LED en un pin definido en `include/config.h`.
- En el `loop()` realiza un parpadeo (blink) usando la clase `LedController`.

---

## Explicación línea por línea del código

### 1) `src/main.cpp`
```cpp
#include <Arduino.h>
```
Incluye las APIs de Arduino (funciones como `Serial`, `pinMode`, `digitalWrite`, etc.).

```cpp
#include "config.h"
#include "LedController.h"
```
Incluye la configuración del proyecto (por ejemplo `LED_PIN`) y la clase que controla el LED.

```cpp
LedController led(LED_PIN);
```
Crea un objeto `LedController` llamado `led`, pasando el pin donde está conectado el LED.

```cpp
void setup() {
    Serial.begin(115200);
```
`setup()` se ejecuta una sola vez al arrancar. `Serial.begin(115200)` configura la velocidad del puerto serie.

```cpp
    led.begin();
```
Inicializa el hardware del LED: configura el pin como salida.

```cpp
    Serial.println("Sistema LED Profesional Iniciado");
}
```
Imprime un mensaje en el monitor serial para confirmar que el sistema inició correctamente.

```cpp
void loop() {
    led.blink(500);
}
```
`loop()` se ejecuta en forma repetida. Llama a `blink(500)` para encender/apagar el LED con 500 ms de espera entre cambios.

---

### 2) `include/config.h`
```cpp
#ifndef CONFIG_H
#define CONFIG_H
```
Guardas de cabecera para evitar múltiples inclusiones del mismo archivo.

```cpp
#define LED_PIN 2
```
Define el GPIO del ESP32 conectado al LED (por defecto: GPIO 2).

```cpp
#endif
```
Cierra la condición del include guard.

---

### 3) `lib/LedController/LedController.h`
```cpp
#ifndef LED_CONTROLLER_H
#define LED_CONTROLLER_H
```
Include guard para el header.

```cpp
class LedController {
public:
    LedController(int pin);
```
Declara la clase y su constructor: recibe el pin del LED.

```cpp
    void begin();
    void turnOn();
    void turnOff();
    void blink(int delayTime);
```
Declara la interfaz pública.
- `begin()`: configura el pin como salida.
- `turnOn()`: enciende (HIGH).
- `turnOff()`: apaga (LOW).
- `blink(delayTime)`: parpadeo usando el parámetro `delayTime`.

```cpp
private:
    int _pin;
};
```
Asegura que el pin quede como dato privado de la clase.

```cpp
#endif
```
Cierra el include guard.

---

### 4) `lib/LedController/LedController.cpp`
```cpp
#include <Arduino.h>
#include "LedController.h"
```
Incluye Arduino y la declaración de la clase.

```cpp
LedController::LedController(int pin) {
    _pin = pin;
}
```
Implementa el constructor. Guarda el pin en la variable miembro `_pin`.

```cpp
void LedController::begin() {
    pinMode(_pin, OUTPUT);
}
```
Configura el pin del LED como salida.

```cpp
void LedController::turnOn() {
    digitalWrite(_pin, HIGH);
}
```
Escribe `HIGH` en el pin: enciende el LED.

```cpp
void LedController::turnOff() {
    digitalWrite(_pin, LOW);
}
```
Escribe `LOW` en el pin: apaga el LED.

```cpp
void LedController::blink(int delayTime) {
    turnOn();
    delay(delayTime);

    turnOff();
    delay(delayTime);
}
```
Hace el parpadeo de forma secuencial:
- Enciende
- espera `delayTime` ms
- apaga
- espera `delayTime` ms

> Nota: `delay()` es bloqueante; mientras espera, el programa no ejecuta otras tareas.

## Estructura del proyecto
- `src/main.cpp`: Código principal del firmware.
- `include/config.h`: Configuración del proyecto (ej. pin del LED).
- `lib/LedController/`: Librería privada con la clase `LedController`.
  - `LedController.h`: Declaración de la clase.
  - `LedController.cpp`: Implementación (begin/turnOn/turnOff/blink).

## Hardware requerido
- Placa **ESP32 Dev** (o compatible con `esp32dev`).
- LED con resistencia limitadora.
- Conexión del LED al pin definido en `include/config.h`.

> Por defecto, `LED_PIN` está configurado en **GPIO 2**.

## Configuración
El pin del LED se define en:

- `include/config.h`

```cpp
#define LED_PIN 2
```

Si tu cableado usa otro pin, cambia `LED_PIN` y recompila.

## Funcionalidades de `LedController`
La clase ofrece:
- `begin()`: configura el pin como salida.
- `turnOn()`: enciende el LED (HIGH).
- `turnOff()`: apaga el LED (LOW).
- `blink(int delayTime)`: enciende, espera `delayTime` ms, apaga y vuelve a esperar `delayTime` ms.

## Compilación y carga (PlatformIO)
1. Compila:
   ```bash
   pio run
   ```
2. Carga a la placa:
   ```bash
   pio run --target upload
   ```
3. Monitor serial (si usas el monitor integrado):
   ```bash
   pio device monitor
   ```

## Monitor serial
La aplicación envía el siguiente mensaje en el arranque:
- `Sistema LED Profesional Iniciado`

## Consideraciones
- El parpadeo usa `delay()`, por lo que bloquea la ejecución mientras espera.
- Si deseas un comportamiento no bloqueante, habría que migrar a `millis()`.

