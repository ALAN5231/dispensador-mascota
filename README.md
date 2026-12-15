# PetCare – Sistema de dispensación de alimento para mascotas

## 1. Descripción del proyecto

**PetCare** es un prototipo de dispensador automático de alimento para mascotas, desarrollado mediante un microcontrolador ESP32. El sistema permite monitorear el nivel de alimento almacenado en un recipiente mediante un sensor ultrasónico y controlar un motor a pasos para realizar la dispensación.

El proyecto integra una interfaz web que permite visualizar el nivel de alimento y enviar comandos al ESP32 para activar el motor.

## 2. Objetivo

Desarrollar un prototipo de dispensador automático de alimento para mascotas que permita monitorear la cantidad de alimento disponible y controlar su dispensación mediante una interfaz web, utilizando un ESP32, sensores y actuadores electrónicos.

## 3. Tecnologías utilizadas

| Tecnología | Función |
|---|---|
| ESP32-S3 | Control principal del sistema |
| Arduino IDE | Programación del microcontrolador |
| C++ | Desarrollo del firmware |
| HTML | Estructura de la interfaz web |
| CSS | Diseño y presentación de la interfaz |
| JavaScript | Comunicación entre la interfaz web y el ESP32 |
| GitHub Pages | Publicación de la interfaz web |

## 4. Componentes electrónicos

- ESP32-S3.
- Motor a pasos NEMA 17.
- Controlador DRV8825.
- Sensor ultrasónico HC-SR04.
- Fuente de alimentación externa de 12 V.
- Cables de conexión.
- Recipiente para almacenar el alimento.

## 5. Conexiones del hardware

### Motor NEMA 17 – Controlador DRV8825

| Cable del motor | Terminal DRV8825 |
|---|---|
| Verde | A1 |
| Negro | A2 |
| Rojo | B1 |
| Azul | B2 |

### DRV8825 – ESP32-S3

| Pin DRV8825 | Pin ESP32-S3 |
|---|---|
| STEP | GPIO 18 |
| DIR | GPIO 5 |
| EN | GPIO 21 |
| SLP | 3.3 V |
| RST | 3.3 V |
| M0 | GND |
| M1 | GND |
| M2 | GND |
| GND lógico | GND |

La alimentación del motor se realiza mediante una fuente externa de 12 V conectada a VMOT y GND del controlador.

### Sensor ultrasónico HC-SR04

| Pin del sensor | Pin ESP32-S3 |
|---|---|
| VCC | 3.3 V |
| TRIG | GPIO 17 |
| ECHO | GPIO 16 |
| GND | GND |

**Nota:** El ESP32 y el controlador deben compartir una referencia de GND. No se debe conectar ni desconectar el motor mientras el controlador esté energizado.

## 6. Estructura del repositorio

```text
dispensador-mascota/
│
├── index.html
├── dispensar.html
├── programar.html
├── registro.html
├── informacion.html
│
├── estilos.css
├── cssdispensar.css
├── cssprogramar.css
├── cssregistro.css
├── cssinformacion.css
│
├── ESP32_PetCare.ino
│
├── img/
│   └── Recursos gráficos de la interfaz
│
└── README.md
```

## 7. Funcionamiento del sistema

El funcionamiento general se divide en dos partes:

### 7.1 Monitoreo del nivel de alimento

1. El sensor ultrasónico mide la distancia entre su posición y la superficie del alimento.
2. El ESP32 procesa la distancia obtenida.
3. Se calcula un porcentaje aproximado del nivel de alimento.
4. La interfaz web consulta periódicamente el estado del ESP32.
5. Se muestran el porcentaje, la distancia y el estado del recipiente.

La estimación del nivel utiliza dos referencias de calibración:

- Recipiente vacío: 17.5 cm.
- Recipiente lleno: 2.6 cm.

### 7.2 Control del motor

Desde la sección de dispensación de la interfaz web se pueden seleccionar tres opciones de prueba:

- 50 g.
- 100 g.
- 150 g.

Al seleccionar una opción, la interfaz envía una solicitud HTTP al ESP32. El microcontrolador recibe el comando y activa el motor a pasos mediante el controlador DRV8825.

**Importante:** Las cantidades indicadas son etiquetas de prueba. El número de pasos del motor todavía no está calibrado para garantizar una dispensación real y precisa en gramos.

## 8. Comunicación entre la interfaz web y el ESP32

El ESP32 funciona como servidor HTTP y proporciona los siguientes endpoints:

| Método | Endpoint | Descripción |
|---|---|---|
| GET | `/status` | Consulta la distancia, el nivel de alimento y el estado del motor. |
| POST | `/dispense?grams=50` | Ejecuta la rutina de prueba correspondiente a 50 g. |
| POST | `/dispense?grams=100` | Ejecuta la rutina de prueba correspondiente a 100 g. |
| POST | `/dispense?grams=150` | Ejecuta la rutina de prueba correspondiente a 150 g. |

La dirección IP del ESP32 depende de la red Wi-Fi a la que se conecte.

Para establecer la comunicación, se debe configurar la dirección IP actual del ESP32 en los archivos JavaScript de `index.html` y `dispensar.html`.

## 9. Instalación y ejecución

### 9.1 Interfaz web

1. Descargar o clonar este repositorio:

```bash
git clone https://github.com/ALAN5231/dispensador-mascota.git
```

2. Abrir la carpeta del proyecto en Visual Studio Code.
3. Configurar la dirección IP del ESP32 en los archivos correspondientes.
4. Abrir `index.html` mediante un servidor local o utilizar la versión publicada mediante GitHub Pages.

### 9.2 Firmware del ESP32

1. Abrir Arduino IDE.
2. Abrir el archivo `ESP32_PetCare.ino`.
3. Seleccionar la tarjeta `ESP32S3 Dev Module`.
4. Configurar las credenciales de la red Wi-Fi.
5. Conectar el ESP32 mediante USB.
6. Seleccionar el puerto correspondiente.
7. Compilar y cargar el programa.

**Nota:** Para que la interfaz web pueda comunicarse directamente con el ESP32, ambos dispositivos deben tener conectividad dentro de la misma red y la red debe permitir la comunicación entre ellos.

## 10. Alcance actual del prototipo

Actualmente, el prototipo contempla:

- Lectura de distancia mediante el sensor ultrasónico.
- Estimación del nivel de alimento en el recipiente.
- Visualización del nivel mediante una interfaz web.
- Comunicación HTTP entre la interfaz y el ESP32.
- Activación del motor a pasos desde la interfaz.
- Tres opciones de dispensación para realizar pruebas.

Las secciones de registro, programación e información forman parte de la demostración de la interfaz y no representan funcionalidades completamente implementadas.

## 11. Mejoras futuras

- Calibrar el motor para determinar la cantidad real de alimento dispensado.
- Incorporar un sistema de medición de peso.
- Implementar programación automática de horarios.
- Mejorar el control de errores y la detección de fallos de conexión.
- Incorporar mecanismos de seguridad para evitar atascos.
- Mejorar la administración de usuarios y registros de dispensación.

## 12. Autoría

**Proyecto:** PetCare – Sistema de dispensación de alimento para mascotas.

**Repositorio:** [GitHub – dispensador-mascota](https://github.com/ALAN5231/dispensador-mascota)

**Desarrollo:** Proyecto académico de integración de hardware, firmware y desarrollo web.
