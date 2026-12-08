
#include <windows.h>
#include <clocale>
#include <cstdlib>
#include <iostream>
#include <string>
#include <utility>
#include <stdexcept>
#include <new>
#include <typeinfo>

#include "DynamicArray.h"

using namespace std;

void showArray(DynamicArray<int> arr) {
    cout << "Массив внутри функции: " << arr << endl;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    setlocale(LC_ALL, ".UTF8");


    cout << "Часть 2. Добавление исключений" << endl;

    DynamicArray<int> a(3);

    a.set(0, 10);
    a.set(1, 20);
    a.set(2, 30);

    try {
        a.get(10);
    }
    catch (const out_of_range& e) {
        cout << "Ошибка: выход за границы массива. "
             << e.what() << endl;
    }

    try {
        a.set(0, 200);
    }
    catch (const invalid_argument& e) {
        cout << "Ошибка: недопустимое значение элемента. "
             << e.what() << endl;
    }

    try {
        throw bad_alloc();
    }
    catch (const bad_alloc& e) {
        cout << "Ошибка: не удалось выделить память. "
             << e.what() << endl;
    }


    cout << "\nЧасть 3. Добавление шаблонов" << endl;

    DynamicArray<double> numbers1(2);
    DynamicArray<double> numbers2(2);

    numbers1.set(0, 1.0);
    numbers1.set(1, 2.0);

    numbers2.set(0, 4.0);
    numbers2.set(1, 6.0);

    cout << "Первый массив чисел: " << numbers1 << endl;
    cout << "Второй массив чисел: " << numbers2 << endl;

    cout << "Расстояние между массивами: "
         << numbers1.distance(numbers2) << endl;

    DynamicArray<string> words(2);

    words.set(0, "Привет");
    words.set(1, "Мир");

    cout << "Массив строк: " << words << endl;

    try {
        words.distance(words);
    }
    catch (const bad_typeid& e) {
        cout << "Ошибка: вычисление расстояния для нечислового типа невозможно."
             << endl;
    }

    try {
        DynamicArray<double> differentSize(3);
        numbers1.distance(differentSize);
    }
    catch (const invalid_argument& e) {
        cout << "Ошибка: размеры массивов не совпадают. "
             << e.what() << endl;
    }


    cout << "\nЧасть 4. Операторы и перегрузки" << endl;

    DynamicArray<int> b(3);

    b.set(0, 1);
    b.set(1, 2);
    b.set(2, 3);

    cout << "Массив A: " << a << endl;
    cout << "Массив B: " << b << endl;

    a[0] = 15;

    cout << "После изменения первого элемента массива A: "
         << a << endl;

    cout << "Массивы A и B равны: " << (a == b) << endl;
    cout << "Массивы A и B не равны: " << (a != b) << endl;

    a += b;

    cout << "После сложения массивов A и B: " << a << endl;

    a -= b;

    cout << "После вычитания массива B из массива A: "
         << a << endl;

    a += 5;

    cout << "После прибавления числа 5: " << a << endl;

    a -= 5;

    cout << "После вычитания числа 5: " << a << endl;

    cout << "Элементы массива: ";

    for (const auto& x : a) {
        cout << x << " ";
    }

    cout << endl;

    for (auto& x : a) {
        x = static_cast<int>(x) + 1;
    }

    cout << "После увеличения каждого элемента на 1: "
         << a << endl;


    cout << "\nЧасть 5. Правило пяти" << endl;

    DynamicArray<int> c(3);

    c = a;

    cout << "Массив C после копирования массива A: "
         << c << endl;

    c = c;

    cout << "Массив C после самоприсваивания: "
         << c << endl;

    cout << "\nМассив A до передачи в функцию: "
         << a << endl;

    showArray(a);

    cout << "Массив A после передачи в функцию: "
         << a << endl;

    DynamicArray<int> moveSource(3);

    moveSource.set(0, 10);
    moveSource.set(1, 20);
    moveSource.set(2, 30);

    cout << "\nИсходный массив до перемещения: "
         << moveSource << endl;

    showArray(std::move(moveSource));

    cout << "Размер исходного массива после перемещения: "
         << moveSource.getSize() << endl;

    DynamicArray<int> moved(std::move(a));

    cout << "\nПосле конструктора перемещения" << endl;

    cout << "Массив, в который переместили данные: "
         << moved << endl;

    cout << "Размер исходного массива: "
         << a.getSize() << endl;

    DynamicArray<int> d(2);

    d = std::move(moved);

    cout << "\nПосле оператора перемещающего присваивания"
         << endl;

    cout << "Новый массив D: " << d << endl;

    cout << "Размер старого массива: "
         << moved.getSize() << endl;

    cout << "\nПрограмма завершила работу" << endl;

    return 0;
}
