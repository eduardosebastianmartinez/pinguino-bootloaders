# OpenGL ES red square for Raspberry Pi Zero W

This example draws a red square using OpenGL ES 2.0 + EGL on the Raspberry Pi Zero W (v1.1) by creating a DispmanX window and rendering a simple triangle strip.

## Build

```bash
gcc red_square.c -o red_square -lEGL -lGLESv2 -lbcm_host
```

## Run

```bash
./red_square
```

The program clears the screen to black, draws a red square in the center, and keeps it on-screen for five seconds before exiting.
