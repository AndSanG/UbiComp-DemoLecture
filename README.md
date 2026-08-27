# UbiComp Demo Lecture — Captura de datos mediante sensores

Material de clase para "Captura de datos mediante los sensores: giroscopio, acelerómetro, touch y distancia", parte del curso de Computación Ubicua (ISWZ2401), Unidad 2, UDLA.

Cubre cuatro sensores sobre un Arduino Nano 33 IoT: un módulo touch capacitivo (TTP223), un sensor de distancia ultrasónico (HC-SR04P), un sensor de distancia por triangulación óptica infrarroja (Sharp GP2Y0E03, leído en su salida analógica), y un IMU acelerómetro + giroscopio (MPU-6050).

## Contenido

- [`Lecture.md`](Lecture.md) / [`Lecture.pdf`](Lecture.pdf): el material de la clase en sí (principios físicos, tipos de señal, aplicaciones reales, limitaciones).
- [`Practice/Practice.md`](Practice/Practice.md) / [`Practice/Practice.pdf`](Practice/Practice.pdf): instructivo de la práctica de laboratorio, con cableado, código y verificación de comprensión por sensor.
- `Practice/Practice_Touch/`, `Practice/Practice_Distancia/`, `Practice/Practice_IMU/`: los sketches de Arduino, cada uno en su propia carpeta (uno por sensor).
- [`Test.md`](Test.md) / [`Test.pdf`](Test.pdf): plan de evaluación en tres niveles (diagnóstica, formativa, sumativa).
- [`Slides/`](Slides/): el mazo de diapositivas de la clase, en HTML/CSS/JS.
  - [`Slides/storytelling-sensores-live.html`](Slides/storytelling-sensores-live.html): el mazo completo (27 diapositivas) usado en vivo, con navegación y animaciones integradas.
  - `Slides/Slide01_Cover.html` … `Slides/Slide26_Table.html`: las mismas diapositivas como documentos HTML independientes, sincronizados con el mazo en vivo.
  - `Slides/img/`, `Slides/LogoUDLA.png`, `Slides/LogoUDLA_White.png`: recursos visuales usados por las diapositivas.

## Requisitos de hardware

- Arduino Nano 33 IoT
- Módulo touch TTP223
- Sensor de distancia ultrasónico HC-SR04P
- Sensor de distancia infrarrojo Sharp GP2Y0E03 (4-50 cm)
- Módulo IMU MPU-6050

Ver `Practice/Practice.md` para el cableado detallado de cada uno.
