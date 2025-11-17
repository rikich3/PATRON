#include <iostream>
#include <string>
#include <memory>
#include <vector>

// ============================================================================
// EJEMPLO AVANZADO: Sistema de Procesamiento de Gastos Corporativos
// ============================================================================

// Clase que representa un gasto corporativo
class Expense {
private:
    std::string description;
    double amount;
    std::string category;

public:
    Expense(const std::string& desc, double amt, const std::string& cat)
        : description(desc), amount(amt), category(cat) {}

    double getAmount() const { return amount; }
    std::string getDescription() const { return description; }
    std::string getCategory() const { return category; }
};

// ============================================================================
// Handler Base con Capacidad de Aprobación Parcial
// ============================================================================
class ExpenseApprover {
protected:
    std::string position;
    double approvalLimit;
    std::shared_ptr<ExpenseApprover> nextApprover;

public:
    ExpenseApprover(const std::string& pos, double limit)
        : position(pos), approvalLimit(limit), nextApprover(nullptr) {}

    virtual ~ExpenseApprover() = default;

    void setNext(std::shared_ptr<ExpenseApprover> next) {
        nextApprover = next;
    }

    std::shared_ptr<ExpenseApprover> linkWith(std::shared_ptr<ExpenseApprover> next) {
        setNext(next);
        return next;
    }

    // Método principal de procesamiento
    virtual void processExpense(const Expense& expense) {
        if (canApprove(expense)) {
            approve(expense);
        } else if (nextApprover != nullptr) {
            std::cout << "   ↗️  [" << position << "] Escalando a siguiente nivel..." << std::endl;
            nextApprover->processExpense(expense);
        } else {
            reject(expense);
        }
    }

protected:
    // Métodos que las subclases pueden sobrescribir
    virtual bool canApprove(const Expense& expense) const {
        return expense.getAmount() <= approvalLimit;
    }

    virtual void approve(const Expense& expense) {
        std::cout << "   ✅ [" << position << "] Aprobado: $" << expense.getAmount()
                  << " - " << expense.getDescription() << std::endl;
    }

    virtual void reject(const Expense& expense) {
        std::cout << "   ❌ [" << position << "] RECHAZADO: $" << expense.getAmount()
                  << " - " << expense.getDescription() 
                  << " (Excede todos los límites de aprobación)" << std::endl;
    }
};

// ============================================================================
// Aprobadores Concretos con Lógica Específica
// ============================================================================

class TeamLeader : public ExpenseApprover {
public:
    TeamLeader() : ExpenseApprover("Team Leader", 500.0) {}

protected:
    bool canApprove(const Expense& expense) const override {
        // Team leaders solo pueden aprobar gastos de oficina pequeños
        return expense.getAmount() <= approvalLimit && 
               expense.getCategory() == "Oficina";
    }

    void approve(const Expense& expense) override {
        std::cout << "   ✅ [" << position << "] Aprobación rápida: $" 
                  << expense.getAmount() << " - " << expense.getDescription() 
                  << " (Categoría: " << expense.getCategory() << ")" << std::endl;
    }
};

class Manager : public ExpenseApprover {
public:
    Manager() : ExpenseApprover("Manager", 5000.0) {}

protected:
    void approve(const Expense& expense) override {
        std::cout << "   ✅ [" << position << "] Aprobado con revisión: $" 
                  << expense.getAmount() << " - " << expense.getDescription() << std::endl;
        std::cout << "      📋 Requiere justificación documentada" << std::endl;
    }
};

class Director : public ExpenseApprover {
public:
    Director() : ExpenseApprover("Director", 25000.0) {}

protected:
    void approve(const Expense& expense) override {
        std::cout << "   ✅ [" << position << "] Aprobado (Nivel Directivo): $" 
                  << expense.getAmount() << " - " << expense.getDescription() << std::endl;
        std::cout << "      📊 Requiere auditoría posterior" << std::endl;
    }
};

class CEO : public ExpenseApprover {
public:
    CEO() : ExpenseApprover("CEO", 100000.0) {}

protected:
    void approve(const Expense& expense) override {
        std::cout << "   ✅ [" << position << "] APROBACIÓN EJECUTIVA: $" 
                  << expense.getAmount() << " - " << expense.getDescription() << std::endl;
        std::cout << "      🏢 Requiere aprobación de junta directiva para ejecución" << std::endl;
    }
};

// ============================================================================
// EJEMPLO 2: Validación de Formularios con Múltiples Criterios
// ============================================================================

class FormData {
private:
    std::string username;
    std::string email;
    std::string password;
    int age;

public:
    FormData(const std::string& user, const std::string& mail, 
             const std::string& pass, int userAge)
        : username(user), email(mail), password(pass), age(userAge) {}

    std::string getUsername() const { return username; }
    std::string getEmail() const { return email; }
    std::string getPassword() const { return password; }
    int getAge() const { return age; }
};

// Clase base para validadores
class Validator {
protected:
    std::shared_ptr<Validator> nextValidator;
    std::string validatorName;

public:
    Validator(const std::string& name) 
        : nextValidator(nullptr), validatorName(name) {}

    virtual ~Validator() = default;

    void setNext(std::shared_ptr<Validator> next) {
        nextValidator = next;
    }

    std::shared_ptr<Validator> linkWith(std::shared_ptr<Validator> next) {
        setNext(next);
        return next;
    }

    // Retorna true si la validación pasa o si se debe continuar
    virtual bool validate(const FormData& data) {
        if (check(data)) {
            std::cout << "   ✓ [" << validatorName << "] Validación exitosa" << std::endl;
            if (nextValidator != nullptr) {
                return nextValidator->validate(data);
            }
            return true;
        } else {
            return false;
        }
    }

protected:
    virtual bool check(const FormData& data) = 0;
};

// Validadores específicos
class UsernameValidator : public Validator {
public:
    UsernameValidator() : Validator("Username Validator") {}

protected:
    bool check(const FormData& data) override {
        if (data.getUsername().length() < 3) {
            std::cout << "   ✗ [" << validatorName 
                      << "] Error: Username debe tener al menos 3 caracteres" << std::endl;
            return false;
        }
        return true;
    }
};

class EmailValidator : public Validator {
public:
    EmailValidator() : Validator("Email Validator") {}

protected:
    bool check(const FormData& data) override {
        if (data.getEmail().find('@') == std::string::npos) {
            std::cout << "   ✗ [" << validatorName 
                      << "] Error: Email inválido (falta @)" << std::endl;
            return false;
        }
        return true;
    }
};

class PasswordValidator : public Validator {
public:
    PasswordValidator() : Validator("Password Validator") {}

protected:
    bool check(const FormData& data) override {
        if (data.getPassword().length() < 8) {
            std::cout << "   ✗ [" << validatorName 
                      << "] Error: Password debe tener al menos 8 caracteres" << std::endl;
            return false;
        }
        return true;
    }
};

class AgeValidator : public Validator {
public:
    AgeValidator() : Validator("Age Validator") {}

protected:
    bool check(const FormData& data) override {
        if (data.getAge() < 18) {
            std::cout << "   ✗ [" << validatorName 
                      << "] Error: Debe ser mayor de 18 años" << std::endl;
            return false;
        }
        return true;
    }
};

// ============================================================================
// FUNCIÓN PRINCIPAL
// ============================================================================

int main() {
    std::cout << "════════════════════════════════════════════════════════════" << std::endl;
    std::cout << "    EJEMPLOS AVANZADOS - CHAIN OF RESPONSIBILITY" << std::endl;
    std::cout << "════════════════════════════════════════════════════════════\n" << std::endl;

    // ========================================================================
    // EJEMPLO 1: Sistema de Aprobación de Gastos
    // ========================================================================
    std::cout << "💰 EJEMPLO 1: Sistema de Aprobación de Gastos Corporativos\n" << std::endl;

    // Crear la cadena de aprobación
    auto teamLeader = std::make_shared<TeamLeader>();
    auto manager = std::make_shared<Manager>();
    auto director = std::make_shared<Director>();
    auto ceo = std::make_shared<CEO>();

    teamLeader->linkWith(manager)
              ->linkWith(director)
              ->linkWith(ceo);

    // Crear diferentes gastos
    std::vector<Expense> expenses = {
        Expense("Papel y suministros", 150.0, "Oficina"),
        Expense("Laptop para desarrollo", 1200.0, "Tecnología"),
        Expense("Software empresarial", 8500.0, "Tecnología"),
        Expense("Proyecto de infraestructura", 45000.0, "Infraestructura"),
        Expense("Adquisición de empresa", 150000.0, "Inversión")
    };

    for (size_t i = 0; i < expenses.size(); ++i) {
        std::cout << "\n" << (i + 1) << ". Procesando gasto:" << std::endl;
        teamLeader->processExpense(expenses[i]);
    }

    // ========================================================================
    // EJEMPLO 2: Validación de Formularios
    // ========================================================================
    std::cout << "\n\n════════════════════════════════════════════════════════════" << std::endl;
    std::cout << "📝 EJEMPLO 2: Validación en Cadena de Formularios\n" << std::endl;

    // Crear cadena de validadores
    auto usernameValidator = std::make_shared<UsernameValidator>();
    auto emailValidator = std::make_shared<EmailValidator>();
    auto passwordValidator = std::make_shared<PasswordValidator>();
    auto ageValidator = std::make_shared<AgeValidator>();

    usernameValidator->linkWith(emailValidator)
                     ->linkWith(passwordValidator)
                     ->linkWith(ageValidator);

    // Casos de prueba
    std::vector<FormData> forms = {
        FormData("john", "john@example.com", "password123", 25),
        FormData("ab", "invalid-email", "short", 15),
        FormData("alice", "alice@test.com", "securepass123", 30)
    };

    for (size_t i = 0; i < forms.size(); ++i) {
        std::cout << "\nValidando formulario " << (i + 1) << ":" << std::endl;
        std::cout << "   Usuario: " << forms[i].getUsername() 
                  << ", Email: " << forms[i].getEmail() << std::endl;
        
        bool isValid = usernameValidator->validate(forms[i]);
        
        if (isValid) {
            std::cout << "   ✅ Formulario válido - Registro completado\n" << std::endl;
        } else {
            std::cout << "   ❌ Formulario rechazado\n" << std::endl;
        }
    }

    std::cout << "════════════════════════════════════════════════════════════" << std::endl;
    std::cout << "✨ Demostración completada" << std::endl;
    std::cout << "════════════════════════════════════════════════════════════" << std::endl;

    return 0;
}
