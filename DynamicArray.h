#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

#include <iostream>
#include <stdexcept>
#include <new>
#include <type_traits>
#include <cmath>
#include <utility>
#include <typeinfo>

using namespace std;

template <typename int>
class DynamicArray {
private:
    int* data;
    int size;

    void checkValue(const int& value) const {
        if constexpr (is_integral_v<int>) {
            long double num = value;

            if (num < -100 || num > 100) {
                throw invalid_argument(
                    "Value must be from -100 to 100"
                );
            }
        }
    }

public:

    DynamicArray(int n) {
        if (n < 0) {
            throw invalid_argument("Negative array size");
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
            throw out_of_range("Index out of range");
        }

        checkValue(value);
        data[index] = value;
    }

    int get(int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of range");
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
        checkValue(value);

        int* newData = new int[size + 1];

        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }

        newData[size] = value;

        delete[] data;
        data = newData;
        size++;
    }

    DynamicArray operator+(const DynamicArray& other) const {
        DynamicArray result(size);

        for (int i = 0; i < size; i++) {
            result.data[i] = data[i];

            if (i < other.size) {
                result.data[i] += other.data[i];
            }
        }

        return result;
    }

    DynamicArray operator-(const DynamicArray& other) const {
        DynamicArray result(size);

        for (int i = 0; i < size; i++) {
            result.data[i] = data[i];

            if (i < other.size) {
                result.data[i] -= other.data[i];
            }
        }

        return result;
    }

};

#endif
