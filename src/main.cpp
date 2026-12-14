#include <iostream>
#include "../include/DynamicArray.h"

using namespace std;

int main() {
    DynamicArray numbers(3);

    numbers.set(0, 10);
    numbers.set(1, 20);
    numbers.set(2, 30);

    cout << "Исходный массив: ";
    numbers.print();
    cout << "Элемент с индексом 1: " << numbers.get(1) << endl;
    cout << "Размер массива: " << numbers.getSize() << endl;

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
    difference.sub(other);

    cout << "Сумма массивов: ";
    sum.print();
    cout << "Разность массивов: ";
    difference.print();

    numbers.get(10);
    numbers.set(0, 200);

    return 0;
}
