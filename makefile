SRC_DIR = ./src
INC_DIR = ./inc
OBJ_DIR = ./build/obj
BIN_DIR = ./build/bin
DOC_DIR = ./build/doc

# Buscamos todos los .c en src/
SRC_FILES = $(wildcard $(SRC_DIR)/*.c)
# Reemplazamos ./src/archivo.c por ./build/obj/archivo.o
OBJ_FILES = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC_FILES))

# Nombre del ejecutable final
TARGET = $(BIN_DIR)/a.out

all: $(TARGET)

# Compilar el ejecutable final
$(TARGET): $(OBJ_FILES)
	@mkdir -p $(BIN_DIR)
	gcc -o $@ $^

# Compilar los .o a partir de los .c
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	gcc -c $< -o $@ -I $(INC_DIR) -Wall -Wextra -Wconversion -MMD
	
# Ejecutar el programa
run:
	./build/bin/a.out

doc:
	@mkdir -p $(DOC_DIR)
	doxygen doxyfile

# Limpiar
clean:
	rm -rf ./build