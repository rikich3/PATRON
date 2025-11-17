#include <iostream>
#include <string>
#include <memory>

// ============================================================================
// PATRÓN CHAIN OF RESPONSIBILITY - Sistema de Soporte Técnico
// ============================================================================

// Enumeración para niveles de prioridad
enum class Priority {
    LOW,
    MEDIUM,
    HIGH,
    CRITICAL
};

// Clase que representa una solicitud de soporte
class SupportRequest {
private:
    std::string description;
    Priority priority;

public:
    SupportRequest(const std::string& desc, Priority prio) 
        : description(desc), priority(prio) {}

    Priority getPriority() const { return priority; }
    std::string getDescription() const { return description; }
    
    std::string getPriorityString() const {
        switch(priority) {
            case Priority::LOW: return "BAJA";
            case Priority::MEDIUM: return "MEDIA";
            case Priority::HIGH: return "ALTA";
            case Priority::CRITICAL: return "CRÍTICA";
            default: return "DESCONOCIDA";
        }
    }
};

// ============================================================================
// Handler abstracto (clase base)
// ============================================================================
class SupportHandler {
protected:
    std::string handlerName;
    std::shared_ptr<SupportHandler> nextHandler;

public:
    SupportHandler(const std::string& name) : handlerName(name), nextHandler(nullptr) {}
    
    virtual ~SupportHandler() = default;

    // Método para establecer el siguiente handler en la cadena
    void setNext(std::shared_ptr<SupportHandler> next) {
        nextHandler = next;
    }

    // Método template para encadenar handlers de forma fluida
    std::shared_ptr<SupportHandler> linkWith(std::shared_ptr<SupportHandler> next) {
        setNext(next);
        return next;
    }

    // Método virtual puro que cada handler concreto debe implementar
    virtual void handleRequest(const SupportRequest& request) = 0;

protected:
    // Método auxiliar para pasar al siguiente handler
    void passToNext(const SupportRequest& request) {
        if (nextHandler != nullptr) {
            nextHandler->handleRequest(request);
        } else {
            std::cout << "⚠️  Ningún handler pudo procesar la solicitud: " 
                      << request.getDescription() << std::endl;
        }
    }
};

// ============================================================================
// Handlers Concretos
// ============================================================================

// Level 1: Soporte Básico
class BasicSupportHandler : public SupportHandler {
public:
    BasicSupportHandler() : SupportHandler("Soporte Básico") {}

    void handleRequest(const SupportRequest& request) override {
        if (request.getPriority() == Priority::LOW) {
            std::cout << "✅ [" << handlerName << "] procesando solicitud: " 
                      << request.getDescription() 
                      << " (Prioridad: " << request.getPriorityString() << ")" 
                      << std::endl;
            std::cout << "   → Solución: Consultar FAQ o documentación básica\n" << std::endl;
        } else {
            std::cout << "↗️  [" << handlerName << "] escalando solicitud..." << std::endl;
            passToNext(request);
        }
    }
};

// Level 2: Soporte Técnico
class TechnicalSupportHandler : public SupportHandler {
public:
    TechnicalSupportHandler() : SupportHandler("Soporte Técnico") {}

    void handleRequest(const SupportRequest& request) override {
        if (request.getPriority() == Priority::MEDIUM) {
            std::cout << "✅ [" << handlerName << "] procesando solicitud: " 
                      << request.getDescription() 
                      << " (Prioridad: " << request.getPriorityString() << ")" 
                      << std::endl;
            std::cout << "   → Solución: Asignado a técnico especializado\n" << std::endl;
        } else {
            std::cout << "↗️  [" << handlerName << "] escalando solicitud..." << std::endl;
            passToNext(request);
        }
    }
};

// Level 3: Soporte Avanzado
class AdvancedSupportHandler : public SupportHandler {
public:
    AdvancedSupportHandler() : SupportHandler("Soporte Avanzado") {}

    void handleRequest(const SupportRequest& request) override {
        if (request.getPriority() == Priority::HIGH) {
            std::cout << "✅ [" << handlerName << "] procesando solicitud: " 
                      << request.getDescription() 
                      << " (Prioridad: " << request.getPriorityString() << ")" 
                      << std::endl;
            std::cout << "   → Solución: Equipo de ingeniería trabajando en ello\n" << std::endl;
        } else {
            std::cout << "↗️  [" << handlerName << "] escalando solicitud..." << std::endl;
            passToNext(request);
        }
    }
};

// Level 4: Gerencia/Crisis
class ManagementHandler : public SupportHandler {
public:
    ManagementHandler() : SupportHandler("Gerencia/Crisis") {}

    void handleRequest(const SupportRequest& request) override {
        if (request.getPriority() == Priority::CRITICAL) {
            std::cout << "🚨 [" << handlerName << "] procesando solicitud CRÍTICA: " 
                      << request.getDescription() 
                      << " (Prioridad: " << request.getPriorityString() << ")" 
                      << std::endl;
            std::cout << "   → Solución: Equipo completo movilizado, intervención directa\n" << std::endl;
        } else {
            passToNext(request);
        }
    }
};

// ============================================================================
// SEGUNDO EJEMPLO: Sistema de Logging
// ============================================================================

enum class LogLevel {
    DEBUG,
    INFO,
    WARNING,
    ERROR
};

class LogMessage {
private:
    std::string message;
    LogLevel level;

public:
    LogMessage(const std::string& msg, LogLevel lvl) 
        : message(msg), level(lvl) {}

    LogLevel getLevel() const { return level; }
    std::string getMessage() const { return message; }
};

class Logger {
protected:
    LogLevel logLevel;
    std::shared_ptr<Logger> nextLogger;

public:
    Logger(LogLevel level) : logLevel(level), nextLogger(nullptr) {}
    virtual ~Logger() = default;

    void setNext(std::shared_ptr<Logger> next) {
        nextLogger = next;
    }

    void logMessage(const LogMessage& msg) {
        if (msg.getLevel() >= logLevel) {
            write(msg);
        }
        if (nextLogger != nullptr) {
            nextLogger->logMessage(msg);
        }
    }

protected:
    virtual void write(const LogMessage& msg) = 0;
};

class ConsoleLogger : public Logger {
public:
    ConsoleLogger(LogLevel level) : Logger(level) {}

protected:
    void write(const LogMessage& msg) override {
        std::cout << "[CONSOLE] " << msg.getMessage() << std::endl;
    }
};

class FileLogger : public Logger {
public:
    FileLogger(LogLevel level) : Logger(level) {}

protected:
    void write(const LogMessage& msg) override {
        std::cout << "[FILE] Escribiendo en archivo: " << msg.getMessage() << std::endl;
    }
};

class EmailLogger : public Logger {
public:
    EmailLogger(LogLevel level) : Logger(level) {}

protected:
    void write(const LogMessage& msg) override {
        std::cout << "[EMAIL] ⚠️  Enviando alerta: " << msg.getMessage() << std::endl;
    }
};

// ============================================================================
// FUNCIÓN PRINCIPAL - DEMOSTRACIÓN
// ============================================================================

int main() {
    std::cout << "════════════════════════════════════════════════════════════" << std::endl;
    std::cout << "    PATRÓN CHAIN OF RESPONSIBILITY EN C++" << std::endl;
    std::cout << "════════════════════════════════════════════════════════════\n" << std::endl;

    // ========================================================================
    // EJEMPLO 1: Sistema de Soporte Técnico
    // ========================================================================
    std::cout << "📋 EJEMPLO 1: Sistema de Soporte Técnico\n" << std::endl;
    std::cout << "Creando cadena de handlers...\n" << std::endl;

    // Crear los handlers
    auto basicSupport = std::make_shared<BasicSupportHandler>();
    auto techSupport = std::make_shared<TechnicalSupportHandler>();
    auto advancedSupport = std::make_shared<AdvancedSupportHandler>();
    auto management = std::make_shared<ManagementHandler>();

    // Enlazar la cadena: Basic -> Technical -> Advanced -> Management
    basicSupport->linkWith(techSupport)
                ->linkWith(advancedSupport)
                ->linkWith(management);

    // Crear diferentes solicitudes
    SupportRequest req1("¿Cómo reseteo mi contraseña?", Priority::LOW);
    SupportRequest req2("El sistema está lento", Priority::MEDIUM);
    SupportRequest req3("Error en módulo de facturación", Priority::HIGH);
    SupportRequest req4("¡SERVIDOR CAÍDO! Pérdida de datos", Priority::CRITICAL);

    // Procesar solicitudes
    std::cout << "Procesando solicitudes...\n" << std::endl;
    basicSupport->handleRequest(req1);
    basicSupport->handleRequest(req2);
    basicSupport->handleRequest(req3);
    basicSupport->handleRequest(req4);

    // ========================================================================
    // EJEMPLO 2: Sistema de Logging
    // ========================================================================
    std::cout << "\n════════════════════════════════════════════════════════════\n" << std::endl;
    std::cout << "📋 EJEMPLO 2: Sistema de Logging Multinivel\n" << std::endl;

    // Crear loggers con diferentes niveles
    auto consoleLogger = std::make_shared<ConsoleLogger>(LogLevel::DEBUG);
    auto fileLogger = std::make_shared<FileLogger>(LogLevel::INFO);
    auto emailLogger = std::make_shared<EmailLogger>(LogLevel::ERROR);

    // Enlazar cadena de loggers
    consoleLogger->setNext(fileLogger);
    fileLogger->setNext(emailLogger);

    // Crear mensajes de diferentes niveles
    LogMessage debugMsg("Iniciando aplicación...", LogLevel::DEBUG);
    LogMessage infoMsg("Usuario 'admin' inició sesión", LogLevel::INFO);
    LogMessage warningMsg("Uso de memoria al 85%", LogLevel::WARNING);
    LogMessage errorMsg("Error crítico en base de datos", LogLevel::ERROR);

    // Procesar mensajes
    std::cout << "Procesando mensajes de log...\n" << std::endl;
    
    std::cout << "1. Mensaje DEBUG:" << std::endl;
    consoleLogger->logMessage(debugMsg);
    
    std::cout << "\n2. Mensaje INFO:" << std::endl;
    consoleLogger->logMessage(infoMsg);
    
    std::cout << "\n3. Mensaje WARNING:" << std::endl;
    consoleLogger->logMessage(warningMsg);
    
    std::cout << "\n4. Mensaje ERROR:" << std::endl;
    consoleLogger->logMessage(errorMsg);

    std::cout << "\n════════════════════════════════════════════════════════════" << std::endl;
    std::cout << "✨ Demostración completada" << std::endl;
    std::cout << "════════════════════════════════════════════════════════════" << std::endl;

    return 0;
}
