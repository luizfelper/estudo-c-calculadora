CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -O2
LDLIBS  = -lm
TARGET  = calculadora
SRC     = src/main.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $(SRC) $(LDLIBS)

test: $(TARGET)
	bash tests/test.sh

# Cross-compile para Windows 10 x64 (requer gcc-mingw-w64-x86-64).
# -static: executável único, sem dependência de DLLs do MinGW.
windows:
	x86_64-w64-mingw32-gcc -Wall -Wextra -std=c11 -O2 -static \
		-o calculadora-windows-x64.exe $(SRC) -lm

clean:
	rm -f $(TARGET) calculadora-windows-x64.exe

.PHONY: all test windows clean
