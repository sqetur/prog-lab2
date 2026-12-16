// Лабораторная работа: типы данных и их представление в памяти.
// Индивидуальное задание: инверсия битов (инвертировать все биты числа).
// Сборка: g++ -std=c++17 lab1.cpp -o lab1

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
using namespace std;

enum BitAction { SET_BIT, CLEAR_BIT, TOGGLE_BIT };

static void printRow(const char* name, size_t size, const char* comment) {
    cout << name << "\t" << size << " байт\t" << comment << endl;
}

void printTypeSizes() {
    cout << "Тип\t\tРазмер\t\tКомментарий" << endl;
    printRow("bool", sizeof(bool), "хранит 0/1, но занимает целый байт");
    printRow("char", sizeof(char), "всегда 1 байт");
    printRow("short", sizeof(short), "обычно 2 байта");
    printRow("int", sizeof(int), "обычно 4 байта");
    printRow("long", sizeof(long), "8 (Linux/macOS), 4 (Windows)");
    printRow("long long", sizeof(long long), "8 байт");
    printRow("float", sizeof(float), "4 байта, IEEE 754 binary32");
    printRow("double", sizeof(double), "8 байт, IEEE 754 binary64");
    printRow("long double", sizeof(long double), "обычно 16 байт (зависит от компилятора)");
}

void printIntBits(int value, int width = 32) {
    unsigned u = static_cast<unsigned>(value);  // битовый паттерн не меняется
    for (int i = width - 1; i >= 0; --i) {
        if (i == width - 1) cout << "[sign] ";
        putchar((u >> i) & 1 ? '1' : '0');
        if (i == width - 1) cout << ' ';                       // отступ после знака
        else if (i != 0 && i % 4 == 0) cout << ' ';            // тетрады
    }
    cout << endl;
}

// Печатает биты, взятые из беззнакового числа u (в width разрядах).
static void printBitsOf(uint32_t u, int width) {
    for (int i = width - 1; i >= 0; --i) {
        putchar((u >> i) & 1u ? '1' : '0');
        if (i != 0 && i % 4 == 0) putchar(' ');
    }
}

void printThreeCodes(int value, int width = 16) {
    uint32_t mask = (width == 32) ? 0xFFFFFFFFu : ((1u << width) - 1u);
    uint32_t signBit = 1u << (width - 1);

    // Прямой код
    uint32_t module = static_cast<uint32_t>(value < 0 ? -value : value);
    uint32_t direct = module;
    if (value < 0) direct |= signBit;

    // Обратный код
    uint32_t inverse = (value < 0) ? (direct ^ (mask >> 1)) : direct;

    // Дополнительный код
    uint32_t twos = (value < 0) ? ((inverse + 1u) & mask) : direct;

    cout << value << " в " << width << " битах:" << endl;
    cout << "  прямой код:         "; printBitsOf(direct, width);  cout << endl;
    cout << "  обратный код:       "; printBitsOf(inverse, width); cout << endl;
    cout << "  дополнительный код: "; printBitsOf(twos, width);    cout << endl;
}

uint32_t floatToBits(float f) {
    uint32_t bits;
    memcpy(&bits, &f, sizeof(bits));  // копируем байты
    return bits;
}

uint64_t doubleToBits(double d) {
    uint64_t bits;
    memcpy(&bits, &d, sizeof(bits));
    return bits;
}

// биты с позиции high до позиции low включительно.
static void printRange(uint64_t bits, int high, int low) {
    for (int i = high; i >= low; --i) putchar((bits >> i) & 1u ? '1' : '0');
}

// вид числа по полям порядка и мантиссы.
static const char* kind(uint64_t exponent, uint64_t mantissa, uint64_t maxExponent) {
    if (exponent == maxExponent) return mantissa == 0 ? "бесконечность (inf)" : "NaN";
    if (exponent == 0)           return mantissa == 0 ? "ноль" : "денормализованное число";
    return "нормализованное число";
}

void printFloatBits(float f) {
    uint32_t bits = floatToBits(f);
    uint32_t sign = (bits >> 31) & 1u;
    uint32_t exponent = (bits >> 23) & 0xFFu;
    uint32_t mantissa = bits & 0x7FFFFFu;

    cout << "float " << setprecision(9) << f << endl;
    cout << "  [знак] [порядок] [мантисса]" << endl << "  ";
    printRange(bits, 31, 31); cout << "  ";
    printRange(bits, 30, 23); cout << "  ";
    printRange(bits, 22, 0);  cout << endl;
    cout << "  знак=" << sign << ", порядок=" << exponent;
    if (exponent != 0 && exponent != 0xFF) cout << " (реальный " << (int)exponent - 127 << ")";
    cout << ", мантисса=0x" << hex << mantissa << dec << endl;
    cout << "  это " << kind(exponent, mantissa, 0xFF) << endl;
}

void printDoubleBits(double d) {
    uint64_t bits = doubleToBits(d);
    uint64_t sign = (bits >> 63) & 1u;
    uint64_t exponent = (bits >> 52) & 0x7FFu;
    uint64_t mantissa = bits & 0xFFFFFFFFFFFFFull;

    cout << "double " << setprecision(17) << d << endl;
    cout << "  [знак] [порядок] [мантисса]" << endl << "  ";
    printRange(bits, 63, 63); cout << "  ";
    printRange(bits, 62, 52); cout << "  ";
    printRange(bits, 51, 0);  cout << endl;
    cout << "  знак=" << sign << ", порядок=" << exponent;
    if (exponent != 0 && exponent != 0x7FF) cout << " (реальный " << (long long)exponent - 1023 << ")";
    cout << ", мантисса=0x" << hex << mantissa << dec << endl;
    cout << "  это " << kind(exponent, mantissa, 0x7FF) << endl;
}

uint32_t changeBit(uint32_t x, int k, BitAction action) {
    if (k < 0 || k > 31) throw out_of_range("бит должен быть от 0 до 31");
    if (action == SET_BIT)   x |= (1u << k);     // установить: |=
    if (action == CLEAR_BIT) x &= ~(1u << k);    // сбросить:   &= ~
    if (action == TOGGLE_BIT) x ^= (1u << k);    // инвертировать: ^=
    return x;
}

uint64_t changeBit(uint64_t x, int k, BitAction action) {
    if (k < 0 || k > 63) throw out_of_range("бит должен быть от 0 до 63");
    if (action == SET_BIT)   x |= (1ull << k);
    if (action == CLEAR_BIT) x &= ~(1ull << k);
    if (action == TOGGLE_BIT) x ^= (1ull << k);
    return x;
}

int changeIntBit(int x, int k, BitAction action) {
    uint32_t u;
    memcpy(&u, &x, sizeof(u));
    u = changeBit(u, k, action);
    memcpy(&x, &u, sizeof(x));
    return x;
}

float changeFloatBit(float f, int k, BitAction action) {
    uint32_t u;
    memcpy(&u, &f, sizeof(u));
    u = changeBit(u, k, action);
    memcpy(&f, &u, sizeof(f));
    return f;
}

double changeDoubleBit(double d, int k, BitAction action) {
    uint64_t u;
    memcpy(&u, &d, sizeof(u));
    u = changeBit(u, k, action);
    memcpy(&d, &u, sizeof(d));
    return d;
}

// Целое: переходим к беззнаковому, применяем ~ (побитовое НЕ), возвращаем обратно.
int invertAllBits(int x) {
    uint32_t u;
    memcpy(&u, &x, sizeof(u));
    u = ~u;
    memcpy(&x, &u, sizeof(x));
    return x;
}

float invertAllBits(float f) {
    uint32_t u = floatToBits(f);
    u = ~u;
    memcpy(&f, &u, sizeof(f));
    return f;
}

double invertAllBits(double d) {
    uint64_t u = doubleToBits(d);
    u = ~u;
    memcpy(&d, &u, sizeof(d));
    return d;
}

static void demoInt(int x) {
    int y = invertAllBits(x);
    cout << "до:    "; printIntBits(x);
    cout << "после: "; printIntBits(y);
    cout << x << " -> " << y << ", проверка ~x == -x - 1: "
        << (y == -x - 1 ? "верно" : "ОШИБКА") << endl << endl;
}

void runIndividualTask() {
    cout << "Инверсия битов: каждый бит 0 становится 1, а 1 становится 0." << endl << endl;

    cout << "--- int, положительное ---" << endl;  demoInt(5);
    cout << "--- int, отрицательное ---" << endl;  demoInt(-5);
    cout << "--- int, ноль ---" << endl;           demoInt(0);

    cout << "--- float ---" << endl;
    float f = 3.14f;
    cout << "до:" << endl;    printFloatBits(f);
    cout << "после:" << endl; printFloatBits(invertAllBits(f));
    cout << endl;

    cout << "--- double ---" << endl;
    double d = -2.5;
    cout << "до:" << endl;    printDoubleBits(d);
    cout << "после:" << endl; printDoubleBits(invertAllBits(d));
    cout << endl;

    cout << "Двойная инверсия возвращает исходное число: "
        << ((invertAllBits(invertAllBits(f)) == f && invertAllBits(invertAllBits(d)) == d)
            ? "верно" : "ОШИБКА")
        << endl;
}

static void title(const char* text) {
    cout << endl << "---------- " << text << " ----------" << endl;
}

int main() {
    setlocale(0, "");
    title("1. Размеры типов");
    printTypeSizes();

    title("2. Целые числа");
    cout << "int 42:" << endl;          printIntBits(42);
    cout << "int -42:" << endl;         printIntBits(-42);
    cout << "int 0:" << endl;           printIntBits(0);
    cout << "short -3 (16 бит):" << endl; printIntBits(-3, 16);
    cout << "char 'A' (8 бит):" << endl;  printIntBits('A', 8);
    cout << "unsigned 4000000000 (все 32 бита значащие):" << endl;
    printIntBits(static_cast<int>(4000000000u));
    cout << endl;
    printThreeCodes(-3, 16);
    printThreeCodes(-3, 32);
    printThreeCodes(3, 16);

    title("3. float");
    printFloatBits(3.14f);
    printFloatBits(-2.5f);
    printFloatBits(0.0f);
    printFloatBits(numeric_limits<float>::denorm_min());   // денормализованное
    printFloatBits(numeric_limits<float>::infinity());

    title("4. double");
    printDoubleBits(3.14);
    printDoubleBits(-2.5);
    printDoubleBits(0.0);
    printDoubleBits(numeric_limits<double>::denorm_min()); // денормализованное
    printDoubleBits(numeric_limits<double>::infinity());

    title("5. Изменение бита");
    int a = 8;
    cout << "a = 8:             "; printIntBits(a);
    a = changeIntBit(a, 0, SET_BIT);
    cout << "SET бит 0    -> " << a << ": "; printIntBits(a);
    a = changeIntBit(a, 3, CLEAR_BIT);
    cout << "CLEAR бит 3  -> " << a << ": "; printIntBits(a);
    a = changeIntBit(a, 31, TOGGLE_BIT);
    cout << "TOGGLE бит 31 -> " << a << ": "; printIntBits(a);

    float f = 1.0f;
    cout << "f = 1.0:" << endl; printFloatBits(f);
    f = changeFloatBit(f, 31, TOGGLE_BIT);
    cout << "TOGGLE бит 31 (знак) -> " << f << endl;
    f = changeFloatBit(f, 30, TOGGLE_BIT);
    cout << "TOGGLE бит 30 (порядок) -> " << f << endl;

    double d = 1.0;
    d = changeDoubleBit(d, 51, SET_BIT);
    cout << "double 1.0, SET бит 51 (старший бит мантиссы) -> " << d << endl;

    try {
        changeIntBit(a, 32, SET_BIT);
    }
    catch (const out_of_range& e) {
        cout << "бит 32 для int: ошибка (" << e.what() << ")" << endl;
    }

    title("6. Индивидуальное задание");
    runIndividualTask();
    return 0;
}