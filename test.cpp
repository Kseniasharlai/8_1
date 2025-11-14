// Приклад файлу для аналізу

// Функція 1: Відповідає критеріям (3 int, без try)
void processData(int x, int y, int z) {
    int result = x + y + z;
}

// Функція 2: Не відповідає (має try)
void handleError(int code, int line, int col) {
    try {
        // якийсь код
    } catch (...) {
        // обробка
    }
}

// Функція 3: Відповідає критеріям (4 цілих типи, без try)
int calculate(int a, long b, short c, int d) {
    return a + b + c + d;
}

// Функція 4: Не відповідає (тільки 2 int)
void display(int width, double height) {
    // код
}

// Функція 5: Відповідає критеріям (3 unsigned int, без try)
unsigned int hash(unsigned int key1, unsigned int key2, unsigned int key3) {
    return key1 ^ key2 ^ key3;
}

// Функція 6: Не відповідає (має try, хоч і 3 int)
void validateInput(int min, int max, int value) {
    try {
        if (value < min || value > max) {
            throw "Invalid value";
        }
    } catch (const char* msg) {
        // обробка
    }
}

// Функція 7: Відповідає (char теж цілий тип)
void processChars(char c1, char c2, char c3, int extra) {
    // код
}

// Функція 8: Відповідає (5 цілих параметрів, без try)
long long computeSum(int a, int b, long c, short d, char e) {
    return a + b + c + d + e;
}