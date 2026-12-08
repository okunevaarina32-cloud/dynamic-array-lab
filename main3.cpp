#include <iostream>
#include <stdexcept>
#include <string>
#include <typeinfo>
#include "DynamicArray.h"

using namespace std;

int main() {
    DynamicArray<int> numbers(3);
    numbers.set(0, 10);
    numbers.set(1, 20);
    numbers.set(2, 30);

    cout << "Массив int: " << numbers << endl;
    cout << "Элемент с индексом 1: " << numbers.get(1) << endl;

    DynamicArray<int> copied(numbers);
    copied.pushBack(40);
    cout << "Копия после добавления 40: " << copied << endl;

    DynamicArray<int> other(2);
    other.set(0, 1);
    other.set(1, 2);
    DynamicArray<int> sum(numbers);
    sum.add(other);
    DynamicArray<int> difference(numbers);
    difference.subtract(other);
    cout << "Сумма массивов: " << sum << endl;
    cout << "Разность массивов: " << difference << endl;

    try {
        numbers.get(10);
    } catch (const out_of_range& error) {
        cout << "Ошибка индекса: " << error.what() << endl;
    }

    try {
        numbers.set(0, 200);
    } catch (const invalid_argument& error) {
        cout << "Ошибка значения: " << error.what() << endl;
    }

    DynamicArray<double> first(2);
    DynamicArray<double> second(2);
    first.set(0, 1.0);
    first.set(1, 2.0);
    second.set(0, 4.0);
    second.set(1, 6.0);
    cout << "Первый массив double: " << first << endl;
    cout << "Второй массив double: " << second << endl;
    cout << "Расстояние: " << first.distance(second) << endl;

    DynamicArray<string> words(2);
    words.set(0, "Привет");
    words.set(1, "Мир");
    cout << "Массив строк: " << words << endl;

    try {
        words.distance(words);
    } catch (const bad_typeid&) {
        cout << "Для строк расстояние не вычисляется" << endl;
    }

    try {
        DynamicArray<double> differentSize(3);
        first.distance(differentSize);
    } catch (const invalid_argument& error) {
        cout << "Ошибка размера массивов: " << error.what() << endl;
    }

    return 0;
}
