# PetCare - proyecto integrado con ESP32

## Archivos web
- `index.html`: panel principal con lectura del sensor y contenedor visual.
- `dispensar.html`: botones de prueba de 50, 100 y 150 g.
- `estilos.css`, `cssdispensar.css`: estilos principales de esas páginas.
- `programar.html` + `cssprogramar.css`: pantalla de programación (interfaz actual).
- `registro.html` + `cssregistro.css`: pantalla de historial (datos demostrativos).
- `informacion.html` + `cssinformacion.css`: pantalla informativa.

## Firmware
`ESP32_PetCare.ino`:
- HC-SR04: TRIG GPIO 17, ECHO GPIO 16.
- DRV8825: STEP GPIO 18, DIR GPIO 5, EN GPIO 21.
- Distancia vacío: 17 cm.
- Distancia lleno: 2.6 cm.
- Rutas: `GET /status` y `POST /dispense?grams=50|100|150`.
- Pasos de prueba: 100, 200 y 300; no son gramos reales calibrados.

Antes de cargar el programa, sustituye `NOMBRE_DE_TU_WIFI` y `CONTRASENA_WIFI`.
La página usa `http://192.168.0.136`. Si el router cambia la IP, actualízala en los scripts de `index.html` y `dispensar.html`.

## Publicar
Sube todos los HTML y CSS a la raíz del mismo repositorio GitHub Pages. Conserva la carpeta `img/` de tu proyecto original si contiene `mascota.png`, `perro.png`, `gato.png` u otras imágenes referenciadas.
