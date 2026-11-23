#include <iostream> 
#include <cmath>    
#include <limits>   // Для отримання максимальних/мінімальних значень типів (numeric_limits)
#include <iomanip>  // Для форматування виведення чисел: setprecision (знаки після коми), fixed, scientific

using namespace std;

const double PI = 3.14159265358979323846; // Константа числа Пі для 2-го завдання


//=======Завдання 4 — «захист від дурня»========

// Функція для введення числа (int) у заданих межах [minVal; maxVal]
int getValidInt(const string& prompt, int minVal, int maxVal = numeric_limits<int>::max()) {
    int value;
    while (true) { // Нескінченний цикл, доки користувач не введе коректне число
        cout << prompt;
        
        // Перевір чи вдалося зчитати число + чи потрапляє воно в потрібний діапазон
        if (cin >> value && value >= minVal && value <= maxVal) {
            // Очищає буфер введення 
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value; // Повертаємо правильне число та виходимо з функції
        }
        
        // Якщо ввели літери або число поза діапазоном - помилка
        cout << "Помилка! Введіть ціле число в межах [" << minVal << "; " << maxVal << "].\n";
        cin.clear(); // Скидаємо прапорець помилки потоку cin (щоб він знову запрацював)
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Видаляємо все «сміття» з буфера до кінця рядка
    }
}

// Функція для введення числа (double) у межах [minVal; maxVal]
// strictMin = true означає строгу нерівність (value > minVal), false — нестрогу (value >= minVal)
double getValidDouble(const string& prompt, double minVal = -numeric_limits<double>::max(),
                      double maxVal = numeric_limits<double>::max(), bool strictMin = false) {
    double value;
    while (true) {
        cout << prompt;
        
        if (cin >> value) {
            // Перевіряємо нижню межу з урахуванням строга вона чи ні
            bool minOk = strictMin ? (value > minVal) : (value >= minVal);
            
            // Якщо число задовольняє обидві межі - ++
            if (minOk && value <= maxVal) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
        
        cout << "Помилка! Введіть коректне дійсне число.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}


// ЗАВДАННЯ 1 (Варіант 9 — потрапляння точок у салатову область)
void task1() {
    cout << "\n=== Завдання 1 (Варіант 9) ===\n";
    
    // Блок введення
    double a = getValidDouble("Введіть сторону квадрата a (a > 0): ", 0.0, numeric_limits<double>::max(), true);
    int n = getValidInt("Введіть кількість точок n (n >= 1): ", 1);

    int count = 0;      // Лічильник точок, які потрапили в область
    double r = a / 2.0; // Радіус вписаного кола (центр кола знаходиться в точці (0; -r))

    // Цикл на n ітерацій - по черзі перевіряємо кожну точку
    for (int i = 1; i <= n; ++i) {
        cout << "\nТочка " << i << " з " << n << ":\n";
        double x = getValidDouble("  x = ");
        double y = getValidDouble("  y = ");

        // Умова 1: точка всередині кола (x^2 + (y + r)^2 <= r^2) І вище діагоналі (y >= x - r)
        bool inCircleUpperLeft = (x * x + (y + r) * (y + r) <= r * r) && (y >= x - r);
        
        // Умова 2: точка в правому верхньому трикутнику квадрата (правіше Oy, нижче Ox, вище діагоналі)
        bool inTopRightTriangle = (x >= 0.0 && y <= 0.0 && y >= x - r);

        // Якщо виконалась 1 умова, точка потрапила в область
        if (inCircleUpperLeft || inTopRightTriangle) {
            cout << "  -> Належить області\n";
            count++; // Збільшуємо лічильник потраплянь на 1
        } else {
            cout << "  -> Не належить області\n";
        }
    }

    cout << "\nПідсумок: " << count << " з " << n << " точок належать області.\n";
}

// ЗАВДАННЯ 2 (Варіант 25 — обчислення суми та виведення кожного 4-го елемента)
void task2() {
    cout << "\n=== Завдання 2 (Варіант 25) ===\n";
    
    // x >= 0 (оскільки у формулі є корінь із x), n >= 1 (натуральне число)
    double x = getValidDouble("Введіть дійсне число x (x >= 0): ", 0.0);
    int n = getValidInt("Введіть натуральне число n (n >= 1): ", 1);

    double t = -PI / 2.0 + sqrt(x); 
    double term = 1.0;              
    double sum = term;              
    // Налаштовуємо виведення: звичайний формат (не науковий)
    cout << fixed << setprecision(6);
    cout << "Кожен 4-й елемент суми:\n";
    bool printedAny = false; // чи вивели ми хоча б один елемент

    // Обчислюємо решту елементів суми від k = 1 до n
    for (int k = 1; k <= n; ++k) {
        //  отримуємо новий елемент із попереднього 
        term *= (-t * t) / ((2 * k - 1) * (2 * k));
        sum += term; // Додаємо поточний елемент до загальної суми

        if ((k + 1) % 4 == 0) {
            cout << "  Елемент #" << (k + 1) << " (k = " << k << "): " << term << "\n";
            printedAny = true;
        }
    }

    // Якщо кор ввів n < 3, то 4-го елемента просто не існує
    if (!printedAny) {
        cout << "  (Недостатньо елементів для виведення 4-го елемента; потрібно n >= 3)\n";
    }

    // Перевірка на помилку
    if (sum < 0 && floor(x) != x) {
        cout << "Помилка обчислення: сума S = " << sum
             << " < 0, неможливо піднести до нецілого степеня x = " << x << ".\n";
    } else {
        // Фінальний розрахунок
        double result = -0.5 + pow(sum, x);
        cout << "Значення суми S = " << sum << "\n";
        cout << "Результат виразу = " << result << "\n";
    }
}

// ЗАВДАННЯ 3 (Варіант 13 — дослідження ряду на збіжність)
void task3() {
    cout << "\n=== Завдання 3 (Варіант 13) ===\n";
    
    // Вводимо нижню межу e (для збіжності) та верхню межу g (для розбіжності)
    double e = getValidDouble("Введіть точність e (1e-20 <= e <= 1e-5): ", 1e-20, 1e-5);
    double g = getValidDouble("Введіть межу розбіжності g (1e2 <= g <= 1e5): ", 1e2, 1e5);

    double un = 2.0; // Перший член ряду при n = 1: (2^1 * 1!) / sqrt(1!) = 2
    double sum = un; // Сума ряду
    int n = 1;       // Номер поточного члена ряду

    // Науковий формат виведення
    cout << scientific << setprecision(6);
    cout << "n = " << n << ", u_n = " << un << ", sum = " << sum << "\n";

    // Цикл працює, доки модуль члена ряду знаходиться МІЖ e та g
    while (fabs(un) >= e && fabs(un) <= g) {
        n++; // Переходимо до наступного члена ряду
        
        un = un * (2.0 * (2 * n - 2) * (2 * n - 1)) / sqrt(static_cast<double>(n));
        sum += un;
        
        cout << "n = " << n << ", u_n = " << un << ", sum = " << sum << "\n";
    }

    // Перевіряємо, з якої саме причини зупинився цикл
    if (fabs(un) < e) {
        // Якщо перетнули нижню межу e -> доданки прямують до 0, ряд збігається
        cout << "Ряд ЗБІГАЄТЬСЯ. Наближена сума = " << sum << " (за " << n << " ітерацій).\n";
    } else {
        // Якщо перетнули верхню межу g -> доданки прямують до нескінченності, ряд розбігається
        cout << "Ряд РОЗБІГАЄТЬСЯ (|u_n| > g на кроці n = " << n << ").\n";
    }
}

// МЕНЮ (Завдання 4)
int main() {
    system("chcp 65001 > nul"); // UTF-8 у консолі Windows для кирилиці

    int choice;
    do {
        cout << "\n========== МЕНЮ ==========\n";
        cout << "1. Завдання 1 (Варіант 9 — точки у фігурі)\n";
        cout << "2. Завдання 2 (Варіант 25 — обчислення виразу)\n";
        cout << "3. Завдання 3 (Варіант 13 — дослідження ряду)\n";
        cout << "0. Вихід\n";
        cout << "==========================\n";

        // Запитуємо пункт меню (дозволені лише цілі числа від 0 до 3)
        choice = getValidInt("Оберіть пункт меню (0-3): ", 0, 3);

        // Запускаємо потрібну функцію залежно від вибору користувача
        switch (choice) {
            case 1: task1(); break;
            case 2: task2(); break;
            case 3: task3(); break;
            case 0: cout << "Завершення роботи програми.\n"; break;
        }
    } while (choice != 0); // Доки не обрали 0 - повертається до меню

    return 0;
}
