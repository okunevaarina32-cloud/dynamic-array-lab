#include <iostream>
#include <stdexcept>
#include "DynamicArray.h"

using namespace std;

int main() {
    DynamicArray numbers(3);

    numbers.set(0, 10);
    numbers.set(1, 20);
    numbers.set(2, 30);

    cout << "Массив: ";
    numbers.print();

    DynamicArray copied(numbers);
    cout << "Копия массива: ";
    copied.print();

    numbers.pushBack(40);
    cout << "После добавления 40: ";
    numbers.print();

    DynamicArray other(2);
    other.set(0, 1);
    other.set(1, 2);
    DynamicArray sum(numbers);
    sum.add(other);
    DynamicArray difference(numbers);
    difference.subtract(other);

    cout << "Сумма массивов: ";
    sum.print();
    cout << "Разность массивов: ";
    difference.print();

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

    try {
        DynamicArray invalidSize(-1);
    } catch (const invalid_argument& error) {
        cout << "Ошибка размера: " << error.what() << endl;
    }

    return 0;
}
