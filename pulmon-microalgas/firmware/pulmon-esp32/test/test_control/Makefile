# Corre las pruebas de la lógica de control sin PlatformIO.
#
#   make -C test/test_control
#
# Existe porque control.cpp es C++ puro: no incluye Arduino.h, así que se
# compila con cualquier g++ y se puede verificar en la computadora antes de
# tocar el ESP32.

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
BIN      := test_control
FUENTES  := test_control.cpp ../../src/control.cpp

.PHONY: all test limpiar
all: test

$(BIN): $(FUENTES) ../../src/control.h
	$(CXX) $(CXXFLAGS) -o $(BIN) $(FUENTES)

test: $(BIN)
	./$(BIN)

limpiar:
	rm -f $(BIN)
