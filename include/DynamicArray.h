#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

#include <iostream>

using namespace std;

class DynamicArray {
private:
    int* data;
    int size;

    bool checkValue(const int& value) const {
        if (value < -100 || value > 100) {
            cerr << "Значение должно быть от -100 до 100" << endl;
            return false;
        }
        return true;
    }

public:

    DynamicArray(int n) {
        if (n < 0) {
            cerr << "Размер массива не может быть отрицательным" << endl;
            n = 0;
        }
        size = n;
        data = new int[size]{};
    }

    ~DynamicArray() {
        delete[] data;
    }

    void print() const {
        for (int i = 0; i < size; i++) {
            cout << data[i] << " ";
        }
        cout << endl;
    }

    void set(int index, const int& value) {
        if (index < 0 || index >= size) {
            cerr << "Индекс вне границ массива" << endl;
            return;
        }
        if (!checkValue(value)) return;
        data[index] = value;
    }

    int get(int index) const {
        if (index < 0 || index >= size) {
            cerr << "Индекс вне границ массива" << endl;
            return 0;
        }
        return data[index];
    }

    int getSize() const {
        return size;
    }

    DynamicArray(const DynamicArray& other) {
        size = other.size;
        data = new int[size];

        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    void pushBack(const int& value) {
        if (!checkValue(value)) return;
        int* newData = new int[size + 1];
        for (int i = 0; i < size; i++) newData[i] = data[i];
        newData[size] = value;
        delete[] data;
        data = newData;
        size++;
    }





    void add(const DynamicArray& other) {
        for (int i = 0; i < size && i < other.size; i++) {
            int result = data[i] + other.data[i];
            if (checkValue(result)) data[i] = result;
        }
    }

    void sub(const DynamicArray& other) {
        for (int i = 0; i < size && i < other.size; i++) {
            int result = data[i] - other.data[i];
            checkValue(result);
            data[i] = result;
        }
    }

};

#endif
