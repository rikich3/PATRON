# Makefile para Chain of Responsibility Pattern

# Compilador y flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -O2
TARGET = chain_of_responsibility
SOURCE = chain_of_responsibility.cpp

# Colores para output
GREEN = \033[0;32m
BLUE = \033[0;34m
RED = \033[0;31m
NC = \033[0m # No Color

# Regla por defecto
all: $(TARGET)
	@echo "$(GREEN)✓ Compilación exitosa$(NC)"

# Compilar el programa
$(TARGET): $(SOURCE)
	@echo "$(BLUE)Compilando $(SOURCE)...$(NC)"
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

# Ejecutar el programa
run: $(TARGET)
	@echo "$(BLUE)Ejecutando $(TARGET)...$(NC)"
	@echo ""
	./$(TARGET)

# Compilar con símbolos de debugging
debug: CXXFLAGS += -g -DDEBUG
debug: clean $(TARGET)
	@echo "$(GREEN)✓ Compilado en modo debug$(NC)"

# Limpiar archivos compilados
clean:
	@echo "$(RED)Limpiando archivos...$(NC)"
	rm -f $(TARGET)
	@echo "$(GREEN)✓ Limpieza completada$(NC)"

# Verificar el código (análisis estático)
check: $(SOURCE)
	@echo "$(BLUE)Verificando código con cppcheck...$(NC)"
	@which cppcheck > /dev/null || (echo "$(RED)cppcheck no instalado$(NC)" && exit 1)
	cppcheck --enable=all --suppress=missingIncludeSystem $(SOURCE)

# Mostrar ayuda
help:
	@echo "$(BLUE)Makefile para Chain of Responsibility Pattern$(NC)"
	@echo ""
	@echo "Uso:"
	@echo "  make          - Compilar el programa"
	@echo "  make run      - Compilar y ejecutar"
	@echo "  make debug    - Compilar con símbolos de debug"
	@echo "  make clean    - Limpiar archivos compilados"
	@echo "  make check    - Verificar código (requiere cppcheck)"
	@echo "  make help     - Mostrar esta ayuda"

.PHONY: all run debug clean check help
