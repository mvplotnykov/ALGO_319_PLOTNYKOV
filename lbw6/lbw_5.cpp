#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>
#include <limits>
using namespace std;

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

void task1(){
double R;
int N;
cout <<"\n Завдання 1 (Array 46)";
cout << "\n Введіть значення R ---> ";
cin >> R;
cout << "\n Введіть розмірніть масиву (N) ---> ";
cin >> N;
vector<double> array1(N, 0);

for(int i = 0; i < N; i++){
    cout  << "\n Введіть значення елемента масиву з індексом  [" << i + 1 << "] ---> ";
    cin >> array1[i];
}

cout << "\n Початковий масив: ";
for(int i = 0; i < N; i++){
    cout << array1[i] << "; ";
}
cout << "\n Масив зі значеннями за збільшенням: ";
sort(array1.begin(), array1.end());
for(int i = 0; i < N; i++){
    cout << array1[i] << "; ";
}

int index1 = 0;
int index2 = 1;
double mdifr = abs((array1[0] + array1[1]) - R);

for (int i = 0; i < N - 1; ++i){
    for (int a = i + 1; a < N; ++a){
        double difr = abs((array1[i] + array1[a]) - R);
        if (difr < mdifr){
            mdifr = difr;
            index1 = i;
            index2 = a;
        }
    }
}

cout << "\n Два елементи сума яких найближча до " << R << " (R): " << array1[index1] << " та " << array1[index2];  
}

void task2() {
    cout << "\n Завдання 2 (Array 75)";
    int N = getValidInt("\n Введіть розмірність масиву (N) ---> ", 1);
    vector<int> arr(N);

    for (int i = 0; i < N; i++) {
        cout << " Введіть елемент [" << i + 1 << "] ---> ";
        cin >> arr[i];
    }

    cout << "\n Початковий масив: ";
    for (int i = 0; i < N; i++) {
        cout << arr[i] << "; ";
    }

    if (N > 1) {
        int minIdx = 0;
        int maxIdx = 0;

        for (int i = 1; i < N; i++) {
            if (arr[i] < arr[minIdx]) minIdx = i;
            if (arr[i] > arr[maxIdx]) maxIdx = i;
        }

        int left = (minIdx < maxIdx) ? minIdx : maxIdx;
        int right = (minIdx < maxIdx) ? maxIdx : minIdx;

        while (left < right) {
            int temp = arr[left];
            arr[left] = arr[right];
            arr[right] = temp;
            left++;
            right--;
        }
    }

    cout << "\n Змінений масив:   ";
    for (int i = 0; i < N; i++) {
        cout << arr[i] << "; ";
    }
    cout << "\n";
}



int main() {
    system("chcp 65001 > nul"); // UTF-8 у консолі Windows для кирилиці

    int choice;
    do {
        cout << "\n========== МЕНЮ ==========\n";
        cout << "1. Завдання 1 (Варіант 46)\n";
        cout << "2. Завдання 2 (Варіант 75)\n";
        cout << "0. Вихід\n";
        cout << "==========================\n";

        // Запитуємо пункт меню (дозволені лише цілі числа від 0 до 3)
        choice = getValidInt("Оберіть пункт меню (0-3): ", 0, 3);

        // Запускаємо потрібну функцію залежно від вибору користувача
        switch (choice) {
            case 1: task1(); break;
            case 2: task2(); break;
            case 0: cout << "Завершення роботи програми.\n"; break;
        }
    } while (choice != 0); // Доки не обрали 0 - повертається до меню

    return 0;
}
