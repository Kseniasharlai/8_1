#include <clang-c/Index.h>
#include <iostream>
#include <string>
#include <vector>
#include <fstream>

// Структура для зберігання інформації про функцію
struct FunctionInfo {
    std::string name;
    int intParamCount = 0;
    bool hasTryStatement = false;
};

// Рекурсивна функція для пошуку try-блоків у функції
CXChildVisitResult findTryStatements(CXCursor cursor, CXCursor parent, CXClientData client_data) {
    bool* hasTry = (bool*)client_data;

    if (clang_getCursorKind(cursor) == CXCursor_CXXTryStmt) {
        *hasTry = true;
        return CXChildVisit_Break;
    }

    return CXChildVisit_Recurse;
}

// Функція для підрахунку параметрів цілого типу
int countIntegerParameters(CXCursor functionCursor) {
    int count = 0;
    int numArgs = clang_Cursor_getNumArguments(functionCursor);

    for (int i = 0; i < numArgs; i++) {
        CXCursor arg = clang_Cursor_getArgument(functionCursor, i);
        CXType argType = clang_getCursorType(arg);

        // Перевіряємо, чи є тип цілим
        CXTypeKind kind = argType.kind;
        if (kind == CXType_Int || kind == CXType_Long || kind == CXType_Short ||
            kind == CXType_UInt || kind == CXType_ULong || kind == CXType_UShort ||
            kind == CXType_LongLong || kind == CXType_ULongLong ||
            kind == CXType_Char_S || kind == CXType_Char_U ||
            kind == CXType_SChar || kind == CXType_UChar) {
            count++;
        }
    }

    return count;
}

// Відвідувач AST для пошуку функцій
CXChildVisitResult visitor(CXCursor cursor, CXCursor parent, CXClientData client_data) {
    std::vector<FunctionInfo>* functions = (std::vector<FunctionInfo>*)client_data;

    CXCursorKind kind = clang_getCursorKind(cursor);

    // Перевіряємо, чи це функція або метод
    if (kind == CXCursor_FunctionDecl || kind == CXCursor_CXXMethod) {
        // Пропускаємо декларації без визначення
        if (!clang_isCursorDefinition(cursor)) {
            return CXChildVisit_Continue;
        }

        FunctionInfo info;

        // Отримуємо ім'я функції
        CXString funcName = clang_getCursorSpelling(cursor);
        info.name = clang_getCString(funcName);
        clang_disposeString(funcName);

        // Підраховуємо параметри цілого типу
        info.intParamCount = countIntegerParameters(cursor);

        // Шукаємо try-блоки
        info.hasTryStatement = false;
        clang_visitChildren(cursor, findTryStatements, &info.hasTryStatement);

        functions->push_back(info);
    }

    return CXChildVisit_Recurse;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Використання: " << argv[0] << " <файл.cpp>" << std::endl;
        return 1;
    }

    const char* filename = argv[1];

    // Створюємо індекс
    CXIndex index = clang_createIndex(0, 0);

    // Парсимо файл
    CXTranslationUnit unit = clang_parseTranslationUnit(
        index,
        filename,
        nullptr, 0,
        nullptr, 0,
        CXTranslationUnit_None
    );

    if (unit == nullptr) {
        std::cerr << "Не вдалося розібрати файл: " << filename << std::endl;
        clang_disposeIndex(index);
        return 1;
    }

    // Збираємо інформацію про функції
    std::vector<FunctionInfo> functions;
    CXCursor cursor = clang_getTranslationUnitCursor(unit);
    clang_visitChildren(cursor, visitor, &functions);

    // Підраховуємо функції, що відповідають критеріям
    int matchingCount = 0;

    std::cout << "\n=== Аналіз функцій ===" << std::endl;
    std::cout << "\nКритерії: >= 3 параметри цілого типу, без try-блоків\n" << std::endl;

    for (const auto& func : functions) {
        bool matches = (func.intParamCount >= 3) && (!func.hasTryStatement);

        std::cout << "Функція: " << func.name << std::endl;
        std::cout << "  - Параметрів цілого типу: " << func.intParamCount << std::endl;
        std::cout << "  - Містить try: " << (func.hasTryStatement ? "Так" : "Ні") << std::endl;
        std::cout << "  - Відповідає критеріям: " << (matches ? "✓ ТАК" : "✗ Ні") << std::endl;
        std::cout << std::endl;

        if (matches) {
            matchingCount++;
        }
    }

    std::cout << "========================================" << std::endl;
    std::cout << "Загальна кількість функцій: " << functions.size() << std::endl;
    std::cout << "Функцій, що відповідають критеріям: " << matchingCount << std::endl;
    std::cout << "========================================" << std::endl;

    // Очищення
    clang_disposeTranslationUnit(unit);
    clang_disposeIndex(index);

    return 0;
}