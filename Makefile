CC       = gcc
CFLAGS   = -Wall -O2
LDFLAGS  = -lwebsockets
BUILD_DIR = build
TARGET   = $(BUILD_DIR)/server_c

# Esto le dice a make que estos nombres no son archivos físicos
.PHONY: all clean run server prepare

all: server

prepare:
	@mkdir -p $(BUILD_DIR)

# Cambiamos la lógica: 'server' ahora es un alias que ejecuta la compilación
server: prepare
	$(CC) $(CFLAGS) server.c -o $(TARGET) $(LDFLAGS)

clean:
	rm -rf $(BUILD_DIR)

run: server
	./$(TARGET)