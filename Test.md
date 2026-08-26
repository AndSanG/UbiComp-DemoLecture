# Evaluaciones: Captura de datos mediante sensores

**Basado en:** `Lecture.md` · **Curso:** Computación Ubicua (ISWZ2401), Unidad 2
**Tres momentos de evaluación:** diagnóstica (antes de la clase), formativa (durante/cierre de la clase), sumativa (Sesión 30, fuera del alcance de esta sesión).

---

## 1. Evaluación diagnóstica: preguntas de sondeo

**Cuándo:** al inicio de la sesión, antes de revelar contenido nuevo. **Formato:** oral, sin nota, mano alzada o respuesta rápida en voz alta. **Objetivo:** activar la base previa (Sesiones 16-22) y detectar vacíos o concepciones erróneas antes de construir sobre ellas.

1. Si tuvieran que explicarle a alguien que no ha tomado este curso qué es un sensor, ¿qué le dirían con sus propias palabras?
2. Ya han leído datos de la placa IoT Micro Trainer con RealTerm y con Python. ¿Qué tenían en común esos datos, sin importar de dónde venían?
3. ¿Qué diferencia intuyen entre una señal analógica y una señal digital? (No hay respuesta incorrecta todavía, solo se busca la intuición de partida.)
4. Ya vieron I2C y SPI como protocolos de comunicación digital. ¿Para qué le serviría a un sensor tener su propio protocolo, en lugar de simplemente entregar un voltaje?
5. Piensen en un objeto cotidiano que "reacciona" cuando lo tocan, se le acercan, o se mueve. ¿Qué tendría que pasar por dentro para que ese objeto se dé cuenta?
6. En la sesión anterior se habló de privacidad en la recolección de datos de IoT. ¿Qué tipo de dato les preocuparía más que un dispositivo capturara sobre ustedes sin que lo supieran?

**Uso de las respuestas:** no se corrigen en el momento; se usan para ajustar énfasis durante la clase (por ejemplo, si nadie distingue analógico de digital, la sección "El hilo conductor: tipos de señal" se explica con más ejemplos antes de avanzar a los sensores).

---

## 2. Evaluación formativa: cuestionario en línea

**Cuándo:** al cierre de la sesión, o como tarea corta inmediatamente después. **Formato:** cuestionario en línea (Google Forms / Kahoot / Socrative), autocalificado, de bajo peso o sin nota. **Objetivo:** verificar los tres objetivos de aprendizaje de la sesión antes de la evaluación sumativa de la Sesión 30.

### Opción múltiple

**1.** Un sensor entrega un voltaje continuo que varía proporcionalmente con la magnitud medida. ¿Qué tipo de señal es?
a) Digital on/off
b) Analógica ✅
c) Bus digital (I2C/SPI)
d) Ninguna de las anteriores

**2.** El módulo TTP223 usado en la demostración de hoy mide presencia por cambio de:
a) Resistencia
b) Capacitancia ✅
c) Inductancia
d) Temperatura

**3.** El sensor Sharp GP2Y0E03 es un buen ejemplo para esta sesión porque:
a) Es el único sensor digital de los cuatro.
b) Mide una magnitud distinta a los demás.
c) Entrega el mismo dato al mismo tiempo como señal analógica y como señal digital I2C. ✅
d) No requiere transductor.

**4.** El MPU-6050 usado en la demostración combina:
a) Touch y distancia
b) Acelerómetro y giroscopio ✅
c) Giroscopio y touch
d) Distancia y temperatura

**5.** Un acelerómetro en caída libre uniforme reporta una lectura:
a) Máxima, igual al límite de su rango
b) Negativa
c) Cercana a cero, similar a estar en reposo ✅
d) Aleatoria e impredecible

**6.** El giroscopio, usado solo y sin corrección, acumula con el tiempo:
a) Ruido térmico
b) Error de deriva (*drift*) ✅
c) Saturación de rango
d) Rebote (*debounce*)

**7.** El principio físico detrás del sensor ultrasónico HC-SR04P es:
a) Triangulación óptica
b) Efecto Coriolis
c) Tiempo de vuelo (*time-of-flight*) ✅
d) Cambio de capacitancia

### Verdadero o falso

**8.** El LiDAR usado en vehículos autónomos es una tecnología distinta al principio de tiempo de vuelo del sensor ultrasónico. → **Falso** (es el mismo principio, escalado a múltiples ángulos).

**9.** Elegir un sensor para un proyecto depende únicamente de cuál está disponible en el momento. → **Falso** (es una decisión de ingeniería: precisión, costo, condiciones ambientales).

**10.** El acelerómetro y el giroscopio son sustitutos entre sí: cualquiera de los dos puede reemplazar al otro. → **Falso** (son complementarios: uno mide aceleración lineal, el otro velocidad angular).

### Interpretación de datos (abierta, corta)

**11.** En el monitor serial aparece el siguiente flujo, generado por la placa durante la demostración de hoy:

```
Distance: 12.4 cm
Distance: 12.1 cm
Sensor state: Touched!
Accel X: 0.02, Y: 0.01, Z: 9.79 m/s^2
```

Respondan en una o dos líneas:
a) ¿Qué sensor generó cada línea?
b) La tercera línea reporta una aceleración en Z cercana a 9.8 m/s². ¿Por qué ese número no es cero si la placa está quieta sobre la mesa? *(Respuesta esperada: la gravedad; el acelerómetro mide la suma de aceleración real y gravedad, no una por separado.)*

**12.** Nombren un sensor que no se haya visto en esta sesión y clasifiquen, solo por su principio de funcionamiento, si su señal cruda sería analógica, digital on/off, o bus digital. Justifiquen en una frase.

**Clave de corrección:** las opción múltiple y verdadero/falso se autocalifican en la plataforma elegida; las preguntas 11 y 12 se revisan cualitativamente, buscando el razonamiento (aplicación de la cadena fenómeno físico → transductor → señal), no una única redacción correcta.

---

## 3. Evaluación sumativa

**Cuándo:** Sesión 30, dentro del Progreso 2 (25% de la nota). **Formato:** evaluación práctica sobre los mismos cuatro sensores de esta sesión (giroscopio, acelerómetro, touch y distancia), según lo indicado en la Introducción de `Lecture.md`.

**Acceso:** disponible mediante el código QR que se entrega al final de esta sesión.

*(Pendiente: generar el QR apuntando al enunciado/plataforma de la evaluación práctica de la Sesión 30. Este documento solo referencia su existencia y su peso, tal como se comunica en clase; el contenido detallado de esa evaluación se define fuera del alcance de esta sesión.)*
