# Instructivo de práctica: captura de datos con sensores

**Basado en:** `Lecture.md` y los sketches `Practice_Touch/`, `Practice_Distancia/`, `Practice_Distancia_Analogica/`, `Practice_IMU/` · **Curso:** Computación Ubicua (ISWZ2401), Unidad 2
**Objetivo de la práctica:** cablear y leer, uno a la vez, los cuatro sensores de la sesión (touch, distancia por ultrasonido, distancia por triangulación óptica analógica, y el IMU, la unidad de medición inercial que combina acelerómetro y giroscopio en un solo chip), verificando en el monitor serial el tipo de señal y el comportamiento descrito en la clase.

---

## Materiales

- Arduino Nano 33 IoT
- Módulo touch TTP223
- Sensor de distancia ultrasónico HC-SR04P
- Sensor de distancia infrarrojo Sharp GP2Y0E03 (4-50 cm, salida analógica y digital I2C simultáneas)
- Módulo IMU MPU-6050 (acelerómetro + giroscopio)
- Cables jumper macho-macho / macho-hembra según el módulo
- Protoboard (opcional, facilita el cableado)
- Cable USB para programar y alimentar la placa

## Antes de empezar

1. Instalar el **Arduino IDE** (o tenerlo ya instalado desde la Sesión 16).
2. En **Herramientas > Placa**, tener instalado el paquete de la placa **Arduino Nano 33 IoT** (Arduino SAMD Boards) y seleccionarla.
3. En **Herramientas > Puerto**, seleccionar el puerto correspondiente una vez conectada la placa por USB.
4. Instalar, desde el **Gestor de Librerías** (`Herramientas > Administrar Bibliotecas`), las siguientes librerías (solo necesarias para la Etapa 4, el IMU):
   - `Adafruit MPU6050`
   - `Adafruit Unified Sensor`
   - `Adafruit BusIO`
   - `Wire` ya viene incluida con el IDE, no requiere instalación.

## Importante: cómo usar los sketches

El código está dividido en **cuatro sketches independientes**, uno por sensor, cada uno en su propia carpeta (convención estándar del Arduino IDE: la carpeta y el archivo `.ino` deben llamarse igual):

- `Practice_Touch/Practice_Touch.ino`
- `Practice_Distancia/Practice_Distancia.ino`
- `Practice_Distancia_Analogica/Practice_Distancia_Analogica.ino`
- `Practice_IMU/Practice_IMU.ino`

Cada uno se abre y se sube a la placa por separado; no hay que comentar ni borrar nada de otro sensor para compilar uno solo.

Se recomienda avanzar en el mismo orden en que aparecen arriba y en `Lecture.md`: touch, luego las dos variantes de distancia, luego IMU. Es el orden de menor a mayor complejidad de cableado y de señal (digital simple → temporización digital → analógica → bus I2C).

---

## Etapa 1: Touch (TTP223)

### Cableado

| Pin del módulo   | Pin en el Nano 33 IoT | Qué hace ese pin                                                          | Nota                                  |
| ---------------- | ----------------------- | ---------------------------------------------------------------------------- | -------------------------------------- |
| VCC              | 3.3V                     | Alimenta el circuito interno del sensor (el que detecta el cambio de capacitancia). |                                         |
| GND              | GND                      | Referencia de tierra común entre el sensor y la placa; sin ella la señal digital no tiene un 0V de referencia válido. |                                         |
| SIG / OUT / I/O  | D2                       | Lleva la señal digital de salida del sensor: HIGH cuando detecta un toque, LOW cuando no. Es un pin de **entrada** para la placa. | Coincide con `TOUCH_PIN` en el código |

### Pasos

1. Abrir `Practice_Touch/Practice_Touch.ino` en el Arduino IDE.
2. Compilar y subir a la placa.
3. Abrir el **Monitor Serial**, configurado a **115200 baudios**.
4. Tocar el módulo y soltarlo varias veces, observando la salida.

### Comportamiento esperado

```
Touch sensor initialized.
Sensor state: Touched! ✋
Sensor state: Released! ⭕
```

### Verificación de comprensión

- El tipo de señal que se está leyendo aquí es **digital on/off** (HIGH/LOW): no hay ningún valor intermedio, a diferencia de los sensores de las etapas siguientes.
- Tocar el sensor una sola vez, de forma breve. Si aparece más de una transición por cada toque real, eso es *rebote* (*debounce*), mencionado en `Lecture.md`. El `delay(50)` en el código es, precisamente, el filtro contra ese ruido.

---

## Etapa 2: Distancia (HC-SR04P)

### Cableado

| Pin del módulo | Pin en el Nano 33 IoT | Qué hace ese pin                                                                                                    | Nota                                                                                          |
| --------------- | ----------------------- | ---------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------- |
| VCC              | **3.3V**, no 5V         | Alimenta el emisor y el receptor ultrasónico, y la electrónica que mide el tiempo de eco.                             | El Nano 33 IoT tiene lógica de 3.3V y sus pines **no son tolerantes a 5V**; alimentar el sensor a 3.3V mantiene el nivel de la señal Echo dentro de un rango seguro para el pin de entrada. |
| GND              | GND                      | Referencia de tierra común entre el sensor y la placa.                                                                |                                                                                                   |
| Trig             | D5                       | Pin de **salida** desde la placa hacia el sensor: al ponerlo en HIGH durante 10 µs, dispara el pulso ultrasónico de 40 kHz. | Coincide con `trigPin` en el código                                                             |
| Echo             | D6                       | Pin de **entrada** a la placa: el sensor lo pone en HIGH justo cuando emite el pulso y lo baja a LOW en cuanto recibe el eco. Ese tiempo en HIGH es lo que `pulseIn()` mide. | Coincide con `echoPin` en el código                                                             |

### Pasos

1. Abrir `Practice_Distancia/Practice_Distancia.ino` en el Arduino IDE.
2. Compilar y subir a la placa.
3. Abrir el Monitor Serial a **115200 baudios**.
4. Acercar y alejar la mano (u otra superficie plana) frente al sensor, observando cómo cambia el valor.

### Comportamiento esperado

```
Distance: 23.45 cm
Distance: 18.02 cm
Distance: 45.61 cm
```

### Verificación de comprensión

- Este sensor mide **tiempo**, no distancia directamente: `pulseIn(echoPin, HIGH)` obtiene el tiempo que tarda el eco en volver, y la línea `distance = duration * 0.034 / 2;` lo convierte a centímetros usando la velocidad del sonido. Es el principio de *tiempo de vuelo* descrito en `Lecture.md`.
- Probar acercar la mano en ángulo, o usar una superficie muy blanda (como tela), y observar si las lecturas se vuelven inestables o inexistentes: es una limitación real del ultrasonido, no un error del cableado.

### Cómo funciona `pulseIn()`

```cpp
long duration = pulseIn(echoPin, HIGH);
```

`pulseIn(pin, valor)` es una función del núcleo de Arduino que **mide, en microsegundos, cuánto tiempo permanece un pin en el estado indicado**, y no devuelve nada hasta que ese pulso termina. Con `HIGH` como segundo argumento, hace exactamente esto:

1. Se queda esperando, bloqueando el resto del `loop()`, hasta que `echoPin` pasa de LOW a HIGH (el sensor acaba de emitir el pulso ultrasónico).
2. Empieza a contar microsegundos apenas detecta ese cambio a HIGH.
3. Deja de contar en el instante en que `echoPin` vuelve a LOW (el eco ya regresó) y devuelve ese conteo como un `long`.

Ese número es, entonces, el tiempo de ida y vuelta del pulso, no una distancia todavía: por eso la línea siguiente en el código lo multiplica por la velocidad del sonido y lo divide entre dos, para quedarse solo con el trayecto de ida.

Dos detalles importantes, ambos ya reflejados en `Practice_Distancia.ino`:

- **`pulseIn()` es bloqueante**: mientras espera el pulso, el microcontrolador no hace nada más. Para un solo sensor como este no es un problema, pero es la razón por la que no conviene usarla si en el futuro necesitan leer varios sensores de tiempo crítico al mismo tiempo.
- **Tiene un timeout por defecto de 1 segundo**: si no llega ningún eco en ese tiempo (objeto fuera de rango, o nada frente al sensor), `pulseIn()` deja de esperar y devuelve `0`. Por eso el código verifica `if (duration == 0)` antes de calcular la distancia: sin ese chequeo, un `0` de timeout se leería, incorrectamente, como "0 cm de distancia" en vez de "no hay eco".

---

## Etapa 3: Distancia analógica (Sharp GP2Y0E03)

Este sensor mide la misma magnitud que el de la Etapa 2 (distancia al objeto más cercano), pero con un principio físico distinto: **triangulación óptica** en vez de tiempo de vuelo. Ver `Lecture.md` para el detalle del principio. Esta etapa solo cablea su **salida analógica** (pin Vout); el mismo sensor también entrega el dato ya digitalizado por I2C, pero esa parte queda fuera de esta práctica.

### Cableado

| Pin del módulo | Pin en el Nano 33 IoT | Qué hace ese pin                                                                                     | Nota                                            |
| --------------- | ----------------------- | --------------------------------------------------------------------------------------------------------- | -------------------------------------------------- |
| VCC              | 3.3V                     | Alimenta el emisor infrarrojo y la electrónica interna del sensor.                                       |                                                     |
| GND              | GND                      | Referencia de tierra común entre el sensor y la placa.                                                   |                                                     |
| Vout             | A0                       | Salida **analógica**: un voltaje continuo que varía con la distancia detectada. Es un pin de **entrada** para la placa. | Coincide con `SENSOR_PIN` en el código             |

### Pasos

1. Abrir `Practice_Distancia_Analogica/Practice_Distancia_Analogica.ino` en el Arduino IDE.
2. Compilar y subir a la placa.
3. Abrir el Monitor Serial a **115200 baudios**.
4. Acercar y alejar un objeto frente al sensor, dentro de su rango (4-50 cm), observando cómo cambian el conteo crudo del ADC y el voltaje calculado.

### Comportamiento esperado

```
Sharp GP2Y0E03 (analog) initialized.
Raw ADC: 412 | Voltage: 1.328 V
Raw ADC: 287 | Voltage: 0.925 V
Raw ADC: 601 | Voltage: 1.938 V
```

### Verificación de comprensión

- El código **no** convierte el voltaje a centímetros: solo imprime el conteo crudo del ADC (0-1023) y el voltaje equivalente (`voltage = rawReading * (3.3 / 1023)`). Convertir ese voltaje a una distancia exacta requiere la curva de calibración específica del fabricante, que no es una fórmula simple y queda fuera del alcance de esta práctica.
- Este es, de los cuatro sensores de la práctica, el que mejor ilustra la diferencia entre señal analógica y digital descrita en `Lecture.md`: el mismo GP2Y0E03, midiendo la misma distancia en el mismo instante, también podría leerse por I2C como un valor ya digitalizado. Aquí solo se cableó el lado analógico a propósito, para ver ese voltaje "crudo" antes de cualquier conversión.
- Comparar el comportamiento de este sensor con el de la Etapa 2 frente al mismo objeto: ambos miden distancia, pero uno mide un **tiempo** (HC-SR04P) y el otro mide un **voltaje** (GP2Y0E03); son dos principios físicos distintos resolviendo la misma pregunta.

---

## Etapa 4: IMU, acelerómetro y giroscopio (MPU-6050)

### Cableado

| Pin del módulo | Pin en el Nano 33 IoT | Qué hace ese pin                                                                                  | Nota                        |
| --------------- | ----------------------- | ------------------------------------------------------------------------------------------------------ | ---------------------------- |
| VCC              | 3.3V                     | Alimenta el chip MPU-6050 (la masa vibrante del giroscopio y las placas capacitivas del acelerómetro). |                               |
| GND              | GND                      | Referencia de tierra común entre el sensor y la placa.                                                |                               |
| SDA              | SDA / A4                | Línea de **datos** del bus I2C: por aquí viajan, en ambas direcciones, los bytes ya digitalizados del acelerómetro y el giroscopio. | En el Nano 33 IoT, SDA es el mismo pin físico que A4, no un pin aparte |
| SCL              | SCL / A5                | Línea de **reloj** del bus I2C: la placa la genera para marcar el ritmo en que se lee cada bit de SDA. | En el Nano 33 IoT, SCL es el mismo pin físico que A5, no un pin aparte |

### Pasos

1. Confirmar que las tres librerías de Adafruit mencionadas en "Antes de empezar" están instaladas.
2. Abrir `Practice_IMU/Practice_IMU.ino` en el Arduino IDE.
3. Compilar y subir a la placa.
4. Abrir el Monitor Serial a **115200 baudios**.
5. Mover e inclinar la placa suavemente en distintas direcciones, observando los tres ejes.

### Comportamiento esperado

```
MPU6050 Found!
Accel X: 0.12, Y: -0.34, Z: 9.78 m/s^2
Gyro X: 0.01, Y: -0.02, Z: 0.00 rad/s
Accel X: 1.05, Y: 0.22, Z: 8.91 m/s^2
Gyro X: 0.55, Y: 0.03, Z: -0.12 rad/s
```

Si en cambio aparece repetidamente `Failed to find MPU6050 chip`, revisar primero el cableado de SDA/SCL antes que el código: es casi siempre un problema de conexión I2C, no de software.

### Verificación de comprensión

- Con la placa completamente quieta y en posición horizontal, el eje Z del acelerómetro no marca cero: marca aproximadamente **9.8 m/s²**, la aceleración de la gravedad. Es la misma idea señalada en `Lecture.md`: el acelerómetro mide la suma de aceleración real y gravedad, no una por separado.
- El código imprime, en una misma lectura de `mpu.getEvent(&a, &g, &temp)`, tanto `a.acceleration` (el acelerómetro) como `g.gyro` (el giroscopio, en rad/s): un solo chip, dos magnitudes físicas distintas.

**Ejercicio:** con la placa quieta, muevan las líneas de `Gyro` (por ejemplo comentándolas) y observen únicamente el acelerómetro; luego restáurenlas y comparen. **Trasladen** la placa de un lado a otro sin rotarla: verán cambiar el acelerómetro y el giroscopio casi en cero. Ahora **rotenla** sobre sí misma, sin desplazarla: el giroscopio reacciona con fuerza y el acelerómetro apenas cambia (más allá de cómo se reparte la gravedad entre los ejes). Es la forma más directa de sentir, con las manos, la diferencia entre aceleración lineal y velocidad angular.

---

## Solución de problemas comunes

| Síntoma                                              | Causa probable                                                                 |
| ----------------------------------------------------- | -------------------------------------------------------------------------------- |
| El Monitor Serial no muestra nada                    | Baudios del monitor distintos a 115200, o puerto/placa mal seleccionados en el IDE |
| El sketch no compila                                 | Se abrió la carpeta equivocada, o el nombre del `.ino` no coincide con el de su carpeta |
| El touch nunca cambia de estado                      | VCC/GND invertidos, o el pin de salida no está en D2                             |
| La distancia marca 0 o un valor fijo que no cambia   | Trig/Echo invertidos, o el sensor alimentado a un voltaje distinto al esperado   |
| El voltaje analógico del GP2Y0E03 no cambia o marca ~0V | Vout conectado a un pin que no es A0, o VCC/GND invertidos                    |
| `Failed to find MPU6050 chip`                        | SDA/SCL invertidos, o falta alguna de las tres librerías de Adafruit             |

## Cierre de la práctica

Al terminar las cuatro etapas, cada estudiante debería poder señalar, para cada sensor probado, el tipo de señal (digital on/off, temporización digital, analógica, o bus I2C) sin mirar el código, solo por lo que observó en el Monitor Serial. Esta misma habilidad es la que se evalúa de forma práctica en la Sesión 30 (ver `Test.md`), y la que se usa en la Sesión 24 para llevar estas lecturas a Python.
