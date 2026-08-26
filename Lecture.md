# Captura de datos mediante los sensores: giroscopio, acelerómetro, touch y distancia

**Computación Ubicua (ISWZ2401), Unidad 2: Adquisición y visualización de datos y sensores**

## Material de la demostración de hoy

- **Controlador:** Arduino Nano 33 IoT.
- **Touch:** módulo TTP223.
- **Distancia (ultrasónico):** HC-SR04P.
- **Distancia (infrarrojo digital, 4-50 cm):** Sharp GP2Y0E03.
- **Acelerómetro y giroscopio:** MPU-6050 (un solo módulo IMU que combina ambos sensores).

## Introducción: base previa y alcance de la sesión

Hasta este punto del curso, ya se cuenta con las siguientes bases:

- Uso del Arduino IDE y la placa Nano 33 IoT, incluyendo su configuración básica (Sesión 16).
- Manejo de la placa IoT Micro Trainer y el software RealTerm para leer entradas analógicas y digitales (Sesión 17).
- Comunicación con Python, enviando y recibiendo datos de la placa por puerto serial (Sesiones 20-21).
- Una introducción conceptual al uso de sensores en IoT, incluyendo consideraciones de privacidad en la recolección de datos (Sesión 22).
- Conocimiento previo de los protocolos de comunicación digital I2C y SPI, que no son conceptos nuevos en esta sesión: aquí se aplican directamente a sensores concretos.

Esta base permite establecer comunicación entre una placa y una computadora; en esta sesión se agrega el concepto de sensores y cómo encaja en el esquema de adquisición de datos. En la Sesión 24 estas lecturas se llevarán a Python para graficarlas y almacenarlas, y en la Unidad 3 el acelerómetro y el giroscopio de hoy serán la base del laboratorio de fusión de sensores (AHRS) con Unity.

Este contenido tiene, además, una evaluación directa: la Sesión 30 retoma estos mismos cuatro sensores (giroscopio, acelerómetro, touch y distancia) como evaluación práctica, con un valor del 25% dentro del Progreso 2. El dominio conceptual desarrollado en esta sesión es, por lo tanto, la base directa de esa evaluación.

## Objetivos de aprendizaje

Al finalizar esta sesión, será posible:

1. Clasificar el tipo de señal cruda que entrega un sensor determinado (analógica, digital on/off, o bus digital) a partir de su principio físico de funcionamiento.
2. Explicar qué magnitud física mide cada uno de los cuatro sensores estudiados y nombrar al menos una aplicación real por sensor.
3. Leer e interpretar un flujo de datos de sensores capturado desde la placa IoT Micro Trainer.

## ¿Qué es un sensor?

Un sensor es un dispositivo que detecta un fenómeno físico del entorno (movimiento, presencia, distancia, temperatura, luz, entre otros) y lo convierte en una señal eléctrica que un sistema digital puede procesar. A este proceso de conversión se le llama transducción, y el dispositivo que la realiza es un transductor.

De forma general, la información sigue esta cadena:

**Fenómeno físico → Transductor → Señal eléctrica cruda → (acondicionamiento de señal, si aplica) → Microcontrolador → Interpretación**

En computación ubicua, los sensores son el punto de entrada entre el mundo físico y el sistema digital: sin ellos, un microcontrolador solo puede ejecutar lógica sobre datos que ya existen, sin ninguna forma de percibir su entorno. Esa es la idea central de la asignatura: incorporar capacidades computacionales en objetos cotidianos requiere, antes que nada, que esos objetos puedan sentir lo que ocurre a su alrededor.

Independientemente del fenómeno que midan, todos los sensores comparten un conjunto de características que conviene tener presentes al elegir uno para una aplicación:

- **Rango:** el intervalo de valores que el sensor puede medir de forma confiable.
- **Resolución:** el cambio más pequeño que el sensor es capaz de detectar.
- **Precisión:** qué tan cerca está la lectura del valor real.
- **Tiempo de respuesta:** qué tan rápido refleja el sensor un cambio en la magnitud medida.

Estas cuatro características son, en la práctica, las que determinan si un sensor es adecuado para una aplicación dada. Es el mismo criterio que reaparece en cada uno de los cuatro sensores de esta sesión, en su respectiva sección de Limitaciones.

## El hilo conductor: tipos de señal

Además de qué miden y qué tan bien lo miden, todo sensor, sin importar cuál sea el fenómeno físico que detecte, entrega su información de una de tres formas:

- **Señal analógica:** un voltaje continuo que varía proporcionalmente con la magnitud medida. Requiere un conversor analógico-digital (ADC) para ser interpretado por un microcontrolador.
- **Señal digital on/off:** un estado binario simple (HIGH/LOW) que indica presencia o ausencia de un evento.
- **Bus digital (I2C/SPI):** el sensor realiza su propia conversión interna y entrega los datos ya digitalizados a través de un protocolo de comunicación serial, generalmente con mayor precisión y menor carga de procesamiento para el microcontrolador.

Esta clasificación es el concepto que conecta a los cuatro sensores de esta sesión. Más que memorizar cuatro componentes por separado, el objetivo es reconocer este patrón en cualquier sensor nuevo que se encuentre en el futuro. Este panorama de sensores, widgets físicos y dispositivos ubicuos se desarrolla con mayor profundidad en Myers (2024, cap. 13), lectura de referencia de la Unidad 1 de este curso.

## Touch

**¿Qué mide?** La presencia de un objeto conductor (como un dedo) cerca de o sobre una superficie sensible, mediante un cambio de capacitancia.

**Principio físico:** el cuerpo humano es conductor y posee una capacitancia propia. Al acercar un dedo al electrodo del sensor, se forma un capacitor entre el dedo y el electrodo, lo que incrementa la capacitancia total que el circuito integrado mide de forma continua. Cuando ese incremento supera un umbral definido, el chip interpreta un toque y cambia el estado de su salida.

**Tipo de señal:** Digital on/off (HIGH/LOW) en módulos económicos como el TTP223; es el más simple de los cuatro sensores de esta sesión.

**Aplicación real:** Botones táctiles en electrodomésticos, pantallas capacitivas de teléfonos (una versión multitáctil del mismo principio), paneles de ascensores.

**Limitaciones:** un módulo simple como el TTP223 no distingue múltiples toques simultáneos, solo un umbral binario. Pierde sensibilidad con guantes o con agua sobre la superficie (ambos alteran la capacitancia esperada), y un umbral mal calibrado genera falsos positivos o negativos.

**Alternativas:** un interruptor mecánico (tact switch) es más simple e inmune a humedad, a costa de desgaste físico con el uso. Un sensor resistivo funciona con cualquier objeto que ejerza presión, no solo conductores, pero es más lento y menos preciso. Para detección sin contacto, un sensor infrarrojo de proximidad reemplaza el requisito de tocar la superficie.

> **Nota:** todo sensor digital que reacciona a un evento físico (un toque, una pulsación) enfrenta el problema del *rebote* (*debounce*): una sola pulsación física puede registrarse como varias transiciones eléctricas ruidosas si el firmware no las filtra. Es un problema real de firmware, no solo teórico, y el mismo principio aplica tanto a sensores táctiles capacitivos como a interruptores mecánicos, por ejemplo en un teclado.

## Distancia

**¿Qué mide?** La distancia al objeto más cercano dentro del rango del sensor.

**Principio físico:** esta sección agrupa tres tecnologías bajo dos principios físicos distintos, tiempo de vuelo y triangulación óptica, cada uno detallado en su propia subsección.

### Tiempo de vuelo (*time-of-flight*)

Se emite una onda (sonora o luminosa), se mide cuánto tarda en regresar tras rebotar en el objeto, y conociendo la velocidad de propagación de esa onda (del sonido o de la luz) el tiempo se convierte directamente en distancia.

- **Ultrasónico** (HC-SR04P, sensor usado en la demostración de esta sesión): digital; mide el tiempo entre el envío de un pulso ultrasónico de 40 kHz y la recepción de su eco. Distancia = (tiempo × velocidad del sonido) / 2. El texto de referencia de este curso desarrolla este mismo sensor a detalle, midiendo el ancho del pulso de eco mediante la Unidad de Captura del temporizador (Pozo, Rosero y Solórzano, 2022, sec. 6.3.6).
- **Láser** (p. ej. VL53L0X, no incluido en el kit de hoy): digital vía I2C, con mayor precisión que el ultrasónico. Este mismo principio, escalado a múltiples ángulos en lugar de un solo punto, es la base del **LiDAR** usado en vehículos autónomos y robots aspiradora para construir mapas 2D/3D del entorno: no es una tecnología distinta, sino el mismo tiempo de vuelo aplicado en muchas direcciones a la vez.

### Triangulación óptica

Un LED infrarrojo emite un haz en un ángulo fijo; el haz reflejado incide sobre un detector sensible a posición (PSD), y es el ángulo de incidencia (no un tiempo) lo que codifica la distancia.

- **Infrarrojo** (Sharp GP2Y0E03, 4-50 cm, usado en la demostración de esta sesión): a diferencia de los sensores de tiempo de vuelo, este módulo ofrece **ambos** tipos de salida al mismo tiempo: un voltaje analógico continuo y una interfaz digital I2C con el mismo dato ya digitalizado. Es el ejemplo más directo de todo el curso para mostrar la diferencia entre señal analógica y digital: el mismo sensor, midiendo el mismo fenómeno físico en el mismo instante, entregando el resultado de dos formas distintas: la elección entre una u otra no depende del sensor, sino de qué pin se conecta.

**Aplicación real:** Sensores de estacionamiento, evitación de obstáculos en robótica, medición de nivel de líquidos, grifos automáticos.

> **Caso real:** elegir la tecnología de sensor de distancia correcta es una decisión de ingeniería basada en precisión, costo y condiciones ambientales, no una elección arbitraria. En un proyecto de monitoreo de la caja de engranajes de un aerogenerador, se tomó una decisión equivalente al seleccionar entre dos modelos de ADC (AD7606 y AD7771) para distintos grupos de canales de sensores, según sus requerimientos de precisión y velocidad de muestreo.

## Acelerómetro

**¿Qué mide?** La aceleración lineal (incluyendo la gravedad) a lo largo de uno o más ejes, expresada en g o m/s². También es un sensor MEMS, generalmente de tipo capacitivo.

**Principio físico:** la mayoría de los acelerómetros MEMS modernos son capacitivos: dentro del chip hay una masa sísmica microscópica, suspendida por resortes flexibles. Cuando el sensor experimenta una aceleración (incluida la gravedad), la inercia de esa masa hace que se desplace ligeramente respecto al marco fijo del chip. Ese desplazamiento cambia la capacitancia entre un conjunto de placas fijas y placas móviles unidas a la masa, y el circuito integrado traduce ese cambio de capacitancia en un valor de aceleración.

**Tipo de señal:** Puede ser de los dos tipos. Módulos económicos (p. ej. ADXL335) entregan un voltaje analógico por eje; módulos más capaces (p. ej. LIS3DH) entregan datos digitales vía I2C o SPI. Este contraste es un buen ejemplo concreto de la distinción entre señal analógica y digital. El módulo usado en la demostración de esta sesión, el **MPU-6050**, pertenece a esta segunda categoría: entrega su lectura ya digitalizada vía I2C.

**Aplicación real:** Rotación de pantalla en teléfonos, conteo de pasos, detección de golpes (*tap*), monitoreo de vibración y condición de maquinaria.

**Limitaciones:** un acelerómetro no puede distinguir, por sí solo, entre estar en reposo sobre una superficie y estar en caída libre uniforme: en ambos casos la lectura neta puede ser similar, porque el sensor mide la suma de aceleración real y gravedad, no una u otra por separado. Tiene además un rango fijo (por ejemplo, ±2g o ±4g): un movimiento que lo exceda se satura y se pierde la lectura real. Es sensible a la temperatura, que desplaza el punto cero (offset) con el tiempo.

**Alternativas:** el giroscopio mide rotación, no aceleración lineal: es complementario, no un sustituto. Para vibración estructural de alta precisión, como en el caso del aerogenerador, una galga extensométrica (strain gauge) da una medición más directa de la deformación mecánica. Para sistemas mecánicos controlados donde se necesita posición o velocidad exacta, un encoder óptico o magnético es más preciso que inferir movimiento a partir de la aceleración.

> **Caso real:** en el mismo proyecto de monitoreo de la caja de engranajes de un aerogenerador, se utilizó un acelerómetro de 3 ejes (LIS3DH) sobre SPI/I2C para capturar vibración en un rango de 0.5 Hz a 20 kHz. Esto llevó a una decisión de ingeniería concreta: para cumplir el teorema de Nyquist (la frecuencia de muestreo debe ser al menos el doble de la frecuencia máxima de la señal), fue necesario elegir un ADC de 16 bits capaz de muestrear a aproximadamente 200 kSPS. Un ADC más lento habría producido *aliasing*, es decir, habría interpretado la vibración real como una señal de frecuencia falsa y mucho más baja. Este caso muestra que elegir un sensor no es solo "cuál está disponible", sino una decisión de procesamiento de señales. Para profundizar en el funcionamiento de los conversores analógico-digitales y su integración con microcontroladores, ver Pozo, Rosero y Solórzano (2022, cap. 7, "Conversión analógica digital"), texto de referencia de este curso.

## Giroscopio

**¿Qué mide?** La velocidad angular (tasa de rotación) alrededor de uno o más ejes, típicamente expresada en grados por segundo (°/s). Es un sensor MEMS (sistema micro-electromecánico) de estructura vibrante.

**Principio físico:** los giroscopios MEMS se basan en el efecto Coriolis. Una masa dentro del chip vibra continuamente a una frecuencia fija, en una dirección conocida; cuando el sensor rota, la fuerza de Coriolis actúa de forma perpendicular a esa vibración y produce un desplazamiento secundario proporcional a la velocidad angular de rotación. Ese desplazamiento, igual que en el acelerómetro, se detecta capacitivamente y se traduce en la lectura de °/s.

**Tipo de señal:** Bus digital (I2C o SPI) en prácticamente todos los módulos modernos; es poco común encontrarlo como salida analógica pura. El **MPU-6050** usado en la demostración de esta sesión es el mismo módulo del acelerómetro: un solo chip que combina ambos sensores y expone sus lecturas por el mismo bus I2C. Es una anticipación directa, en hardware, de la fusión de sensores que se explica a continuación.

**Aplicación real:** Estabilización de imagen en cámaras, control de actitud en drones y robots, mandos de videojuegos.

> **Nota:** el giroscopio, usado solo, acumula error de deriva (*drift*) con el tiempo, ya que su lectura debe integrarse para obtener una orientación. Este problema se resuelve fusionando su lectura con la del acelerómetro visto en la sección anterior. Este es exactamente el principio detrás de un AHRS (*Attitude and Heading Reference System*, Sistema de Referencia de Actitud y Rumbo), tema que se aborda más adelante en la Unidad 3 de este curso, usando Unity.

## Consideración: privacidad en la captura de datos

Los cuatro sensores de esta sesión capturan información sobre el cuerpo y el entorno de una persona: movimiento, presencia, cercanía. Como ya se discutió en la sesión anterior de esta unidad, todo sistema de computación ubicua que recolecta este tipo de datos debe considerar su tratamiento y almacenamiento responsable desde la etapa de diseño, no como un agregado posterior (Eslambolchilar, Komninos y Dunlop, 2021).

## Cierre y conclusiones

Tres ideas resumen el contenido de esta sesión:

1. Todo sensor entrega su dato de una de tres formas (analógica, digital on/off, o bus digital), y es ese tipo de señal, no el nombre del sensor, lo que determina cómo se lee.
2. Elegir un sensor es una decisión de ingeniería basada en precisión, costo y condiciones ambientales, no simplemente "cuál está disponible".
3. El acelerómetro y el giroscopio estudiados hoy son la base del laboratorio de fusión de sensores (AHRS) que se desarrolla en la Unidad 3.

Este contenido se retoma en la Sesión 24, donde estas lecturas se llevan a Python para su visualización, y se evalúa de forma práctica en la Sesión 30, dentro del Progreso 2 (ver Introducción).

## Tabla resumen

| Sensor       | Magnitud medida              | Tipo de señal típico         | Ejemplo real                                 |
| ------------ | ---------------------------- | ---------------------------- | -------------------------------------------- |
| Touch        | Presencia por capacitancia   | Digital on/off               | Botones táctiles, paneles capacitivos        |
| Distancia    | Rango al objeto más cercano  | Digital (tiempo) o analógica | Sensores de estacionamiento, robótica        |
| Acelerómetro | Aceleración lineal (g, m/s²) | Analógica o bus digital      | Monitoreo de vibración, rotación de pantalla |
| Giroscopio   | Velocidad angular (°/s)      | Bus digital (I2C/SPI)        | Estabilización de imagen, drones             |

## Glosario

- **MEMS (Micro-Electro-Mechanical System):** sistema miniaturizado que combina elementos mecánicos y eléctricos a escala micrométrica, base de la mayoría de los sensores de movimiento modernos.
- **Debounce (rebote):** técnica de firmware o hardware para filtrar transiciones eléctricas espurias generadas por un solo evento físico, como una pulsación o un toque.
- **PSD (Detector Sensible a Posición):** componente óptico usado en sensores de triangulación (como el Sharp GP2Y0E03) que detecta en qué punto incide un haz reflejado, codificando así una distancia.

## Anexo: temas fuera del alcance de esta sesión

Los siguientes conceptos aparecen mencionados en el cuerpo del documento y se profundizan a continuación.

### Conversión analógica-digital (ADC)

Un ADC es el circuito que traduce un voltaje analógico continuo en un valor digital discreto que un microcontrolador puede procesar. Su resolución (en bits) determina cuántos niveles discretos puede distinguir dentro de su rango de voltaje de referencia. Un ADC de 10 bits, por ejemplo, distingue 1024 niveles. Este tema se desarrolla en profundidad en el Cap. 7 del texto de referencia del curso (Pozo, Rosero y Solórzano, 2022).

### Teorema de Nyquist

Establece que, para reconstruir fielmente una señal a partir de sus muestras, la frecuencia de muestreo debe ser al menos el doble de la frecuencia máxima presente en la señal original. Muestrear por debajo de ese límite produce *aliasing*: la señal reconstruida aparenta tener una frecuencia distinta (usualmente menor) a la real. Este principio es el que motivó, en el caso real del acelerómetro, la elección de un ADC de 200 kSPS para capturar vibración de hasta 20 kHz.

### I2C / SPI

Protocolos de comunicación digital serial que permiten a un sensor transmitir datos ya digitalizados a un microcontrolador, generalmente con mayor precisión y menos pines que una conexión analógica. Se asumen como conocimiento previo en esta sesión (ver Introducción); este documento no reexplica su funcionamiento interno (direccionamiento, líneas de reloj/datos, maestro-esclavo, etc.).

## Referencias

- Myers, B. (2024). Cap. 13, "Ubiquitous computing, physical widgets, sensors, wearables, and internet of things (IoT)". En *Pick, Click, Flick!: The Story of Interaction Techniques*. ACM Books.
- Eslambolchilar, P., Komninos, A. y Dunlop, M. (Eds.) (2021). "The Internet of Everything—Introducing Privacy". En *Intelligent Computing for Interactive System Design: Statistics, Digital Signal Processing, and Machine Learning in Practice*. ACM Books.
- Pozo, D., Rosero, J. y Solórzano, S. (2022). Cap. 6.3.6, "Unidad de captura", y Cap. 7, "Conversión analógica digital". En *ATmega2560: Teoría y aplicaciones usando Atmel Studio*. UDLA Ediciones.
