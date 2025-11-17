# Patrón Chain of Responsibility en C++

## 📖 ¿Qué es?

El **Chain of Responsibility** es un patrón de diseño de comportamiento que permite pasar solicitudes a lo largo de una cadena de manejadores (handlers). Al recibir una solicitud, cada manejador decide si la procesa o la pasa al siguiente manejador de la cadena.

## 🎯 Propósito

- **Desacoplar** el emisor de una solicitud de su receptor
- Permitir que **múltiples objetos** tengan la oportunidad de manejar la solicitud
- Evitar acoplar el emisor al receptor específico
- **Simplificar** el código al evitar declaraciones `if-else` o `switch` complejas

## 🏗️ Estructura del Patrón

```
Cliente → Handler1 → Handler2 → Handler3 → Handler4
          ↓          ↓          ↓          ↓
        Procesa    Procesa    Procesa    Procesa
          o          o          o          o
        Pasa       Pasa       Pasa       Pasa
```

### Componentes Principales:

1. **Handler (Manejador)**: Interfaz para manejar solicitudes y acceso al sucesor
2. **ConcreteHandler**: Implementa el comportamiento para manejar solicitudes específicas
3. **Client**: Inicia la solicitud a un objeto ConcreteHandler en la cadena

## 💡 Casos de Uso Comunes

### 1. **Sistemas de Logging**
```
DEBUG → Console
INFO  → Console + File
ERROR → Console + File + Email
```

### 2. **Validación de Formularios**
```
Validador de formato → Validador de longitud → Validador de negocio
```

### 3. **Middleware HTTP**
```
Autenticación → Autorización → Compresión → Cache → Handler final
```

### 4. **Procesamiento de Eventos GUI**
```
Botón → Panel → Ventana → Aplicación
```

### 5. **Soporte Técnico**
```
Nivel 1 → Nivel 2 → Nivel 3 → Gerencia
```

### 6. **Aprobaciones en Workflows**
```
Supervisor → Manager → Director → CEO
```

## 🔧 Implementación en C++

### Características de la Implementación

La implementación incluye dos ejemplos completos:

#### **Ejemplo 1: Sistema de Soporte Técnico**
- Cuatro niveles de soporte (Básico, Técnico, Avanzado, Gerencia)
- Escalamiento automático según prioridad
- Uso de smart pointers (`std::shared_ptr`)
- Método fluido para enlazar handlers (`linkWith`)

#### **Ejemplo 2: Sistema de Logging Multinivel**
- Tres tipos de loggers (Console, File, Email)
- Filtrado por nivel de log
- Los mensajes pueden pasar por múltiples loggers

### Ventajas de Esta Implementación

✅ **Smart Pointers**: Gestión automática de memoria  
✅ **Enums de clase**: Type-safe enumerations  
✅ **Encapsulación**: Uso apropiado de modificadores de acceso  
✅ **Polimorfismo**: Uso de métodos virtuales puros  
✅ **RAII**: Manejo automático de recursos  
✅ **Interfaz fluida**: Método `linkWith` para configuración elegante  

## 📦 Compilación y Ejecución

### Opción 1: Usando Make
```bash
make          # Compilar
make run      # Compilar y ejecutar
make clean    # Limpiar archivos compilados
```

### Opción 2: Manual
```bash
g++ -std=c++17 -Wall -Wextra -o chain_of_responsibility chain_of_responsibility.cpp
./chain_of_responsibility
```

## 📊 Salida Esperada

El programa mostrará dos demostraciones:

1. **Sistema de Soporte**: Diferentes solicitudes siendo manejadas o escaladas
2. **Sistema de Logging**: Mensajes siendo procesados por múltiples loggers

## ⚖️ Ventajas y Desventajas

### ✅ Ventajas

- **Principio de Responsabilidad Única**: Cada clase tiene una responsabilidad específica
- **Principio Abierto/Cerrado**: Puedes añadir nuevos handlers sin modificar los existentes
- **Flexibilidad**: El orden de los handlers puede cambiarse dinámicamente
- **Desacoplamiento**: El cliente no necesita conocer la cadena completa

### ⚠️ Desventajas

- No hay garantía de que una solicitud sea manejada
- Puede ser difícil de depurar (debugging)
- El rendimiento puede verse afectado con cadenas muy largas
- La configuración incorrecta de la cadena puede llevar a comportamientos inesperados

## 🔄 Relación con Otros Patrones

- **Command**: Chain of Responsibility puede usar Command para representar solicitudes
- **Composite**: Se usa frecuentemente junto con Composite
- **Decorator**: Similar en estructura, pero Decorator añade responsabilidades
- **Strategy**: Chain selecciona UNA estrategia, Strategy permite intercambiarlas

## 📝 Cuándo Usar Este Patrón

**SÍ usar cuando:**
- Más de un objeto puede manejar una solicitud
- No se conoce a priori qué objeto manejará la solicitud
- El conjunto de objetos que pueden manejar la solicitud debe especificarse dinámicamente
- Quieres emitir una solicitud sin especificar explícitamente el receptor

**NO usar cuando:**
- Todas las solicitudes deben ser manejadas de forma garantizada
- El rendimiento es crítico y la cadena puede ser muy larga
- La lógica es simple y un `if-else` es suficiente

## 🎓 Conceptos C++ Utilizados

- **Smart Pointers** (`std::shared_ptr`): Gestión automática de memoria
- **Virtual Methods**: Polimorfismo
- **Enums de Clase**: Type safety
- **Herencia**: Reutilización de código
- **Templates implícitos**: Interfaz fluida
- **RAII**: Resource Acquisition Is Initialization

## 🔗 Referencias

- "Design Patterns: Elements of Reusable Object-Oriented Software" - Gang of Four
- "Head First Design Patterns" - Freeman & Freeman
- C++ Core Guidelines

---

**Autor**: Ejemplo educativo  
**Lenguaje**: C++17  
**Licencia**: Uso libre para fines educativos
