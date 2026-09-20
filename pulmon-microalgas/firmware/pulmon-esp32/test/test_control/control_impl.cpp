// PlatformIO compila todos los .cpp de la carpeta de pruebas, pero no los de
// src/ cuando test_build_src = no (y no podría: src/ tiene código de Arduino).
// Este archivo arrastra la implementación pura de control.cpp a la compilación
// nativa. El Makefile de al lado no lo necesita, porque lista sus fuentes.
#include "../../src/control.cpp"
