#include <iostream>
#include <stdexcept>
#include <string>
#include <typeinfo>
#include "DynamicArray.h"

using namespace std;

int main() {
    DynamicArray<int> first(3);
    first.set(0, 1);
    first.set(1, 2);
    first.set(2, 3);

    cout << "Массив first: " << first << endl;
    cout << "Элемент с индексом 1: " << first.get(1) << endl;

    DynamicArray<int> copied(first);
    copied.pushBack(4);
    cout << "Копия с добавленным элементом: " << copied << endl;

    DynamicArray<int> second(2);
    second.set(0, 3);
    second.set(1, 2);
    DynamicArray<int> sum(first);
    sum.add(second);
    DynamicArray<int> difference(first);
    difference.subtract(second);
    cout << "Сумма массивов: " << sum << endl;
    cout << "Разность массивов: " << difference << endl;

    first[0] = 10;
    cout << "После изменения через []: " << first << endl;
    cout << "Массивы равны: " << (first == second) << endl;
    cout << "Массивы не равны: " << (first != second) << endl;

    first += second;
    cout << "После first += second: " << first << endl;
    first -= second;
    cout << "После first -= second: " << first << endl;
    first += 5;
    cout << "После прибавления 5: " << first << endl;
    first -= 5;
    cout << "После вычитания 5: " << first << endl;

    cout << "Элементы массива: ";
    for (const auto& value : first) {
        cout << value << ' ';
    }
    cout << endl;

    for (auto& value : first) {
        value = static_cast<int>(value) + 1;
    }
    cout << "После изменения через итераторы: " << first << endl;

    try {
        first[10] = 7;
    } catch (const out_of_range& error) {
        cout << "Ошибка индекса: " << error.what() << endl;
    }

    try {
        first[0] = 200;
    } catch (const invalid_argument& error) {
        cout << "Ошибка значения: " << error.what() << endl;
    }

    DynamicArray<double> numericA(2);
    DynamicArray<double> numericB(2);
    numericA.set(0, 1.0);
    numericA.set(1, 2.0);
    numericB.set(0, 4.0);
    numericB.set(1, 6.0);
    cout << "Расстояние между double-массивами: "
         << numericA.distance(numericB) << endl;

    DynamicArray<string> words(1);
    words.set(0, "Текст");
    try {
        words.distance(words);
    } catch (const bad_typeid&) {
        cout << "Для строк расстояние не вычисляется" << endl;
    }

    return 0;
}
