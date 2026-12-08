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

template <typename T>
class DynamicArray {
private:
    T* data;
    int size;

    void checkValue(const T& value) const {
        if constexpr (is_integral_v<T>) {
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
        data = new T[size]{};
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

    void set(int index, const T& value) {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of range");
        }

        checkValue(value);
        data[index] = value;
    }

    T get(int index) const {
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
        data = new T[size];

        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    void pushBack(const T& value) {
        checkValue(value);

        T* newData = new T[size + 1];

        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }

        newData[size] = value;

        delete[] data;
        data = newData;
        size++;
    }





    double distance(const DynamicArray& other) const {
        if constexpr (!is_arithmetic_v<T>) {
            throw bad_typeid();
        }
        else {
            if (size != other.size) {
                throw invalid_argument(
                    "Arrays must have equal sizes"
                );
            }

            long double sum = 0;

            for (int i = 0; i < size; i++) {
                long double difference =
                    static_cast<long double>(data[i]) -
                    static_cast<long double>(other.data[i]);

                sum += difference * difference;
            }

            return sqrt(sum);
        }
    }

    friend ostream& operator<<(ostream& out, const DynamicArray& arr) {
        for (int i = 0; i < arr.size; i++) {
            out << arr.data[i] << " ";
        }

        return out;
    }

    void add(const DynamicArray& other) {
        for (int i = 0; i < size && i < other.size; i++) {
            T result = data[i] + other.data[i];
            checkValue(result);
            data[i] = result;
        }
    }

    void subtract(const DynamicArray& other) {
        for (int i = 0; i < size && i < other.size; i++) {
            T result = data[i] - other.data[i];
            checkValue(result);
            data[i] = result;
        }
    }

};

#endif
