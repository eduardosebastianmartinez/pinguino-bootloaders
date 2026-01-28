# Proyecto PDF de avión (Raspberry Pi Zero)

Este directorio contiene el esqueleto inicial del proyecto para el instrumento PDF de avión.
El objetivo es compilar en la Raspberry Pi Zero (V1 con WiFi) y desplegar en la estructura
`/opt/pdf`.

## Estructura esperada en la Raspberry

```
/opt/pdf/
├── fuentes/         # C++ (.cpp/.h) y recursos de lógica
│   └── img/        # Imágenes (fondo 1360x768, etc.)
└── comp/           # Binarios compilados
```

La imagen de fondo se espera en `/opt/pdf/fuentes/img/Back_PDF.bmp`.
En este repositorio, la carpeta de código fuente vive en `pdf/fuentes`, al igual que
en la Raspberry (`/opt/pdf/fuentes`).
El `CMakeLists.txt` vive en `/opt/pdf` para compilar desde la raíz del proyecto.

## Build con CMake (en la Raspberry)

```bash
cd /opt/pdf
cmake -S . -B build
cmake --build build
```

El binario se genera en `/opt/pdf/comp/pdf_avion`.

## Ejecutar (build + run)

```bash
cd /opt/pdf
./run.sh
```

## Próximos pasos
- Agregar la imagen de fondo de 1360x768 en `/opt/pdf/fuentes/img/`.
- Conectar el motor gráfico para dibujar instrumentos sobre el fondo.
