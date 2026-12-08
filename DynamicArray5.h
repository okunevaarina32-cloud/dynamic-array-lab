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

    class Reference {
    private:
        DynamicArray* array;
        int index;

    public:
        Reference(DynamicArray* arr, int i)
            : array(arr), index(i) {}

        operator T() const {
            return array->data[index];
        }

        Reference& operator=(const T& value) {
            array->set(index, value);
            return *this;
        }

        Reference& operator=(const Reference& other) {
            return *this = static_cast<T>(other);
        }

        void updateIndex(int i) {
            index = i;
        }
    };

    Reference operator[](int index) {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of range");
        }

        return Reference(this, index);
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of range");
        }

        return data[index];
    }

    bool operator==(const DynamicArray& other) const {
        if (size != other.size) {
            return false;
        }

        for (int i = 0; i < size; i++) {
            if (!(data[i] == other.data[i])) {
                return false;
            }
        }

        return true;
    }

    bool operator!=(const DynamicArray& other) const {
        return !(*this == other);
    }

    DynamicArray& operator+=(const DynamicArray& other) {
        for (int i = 0; i < size; i++) {
            T value = data[i];

            if (i < other.size) {
                value += other.data[i];
            }

            checkValue(value);
            data[i] = value;
        }

        return *this;
    }

    DynamicArray& operator-=(const DynamicArray& other) {
        for (int i = 0; i < size; i++) {
            T value = data[i];

            if (i < other.size) {
                value -= other.data[i];
            }

            checkValue(value);
            data[i] = value;
        }

        return *this;
    }

    DynamicArray& operator+=(const T& value) {
        for (int i = 0; i < size; i++) {
            T result = data[i] + value;
            checkValue(result);
            data[i] = result;
        }

        return *this;
    }

    DynamicArray& operator-=(const T& value) {
        for (int i = 0; i < size; i++) {
            T result = data[i] - value;
            checkValue(result);
            data[i] = result;
        }

        return *this;
    }

    class iterator {
    private:
        DynamicArray* array;
        int index;
        Reference current;

    public:
        iterator(DynamicArray* arr, int i)
            : array(arr), index(i), current(arr, i) {}

        Reference& operator*() {
            return current;
        }

        iterator& operator++() {
            index++;
            current.updateIndex(index);
            return *this;
        }

        bool operator!=(const iterator& other) const {
            return index != other.index || array != other.array;
        }
    };

    class const_iterator {
    private:
        const DynamicArray* array;
        int index;

    public:
        const_iterator(const DynamicArray* arr, int i)
            : array(arr), index(i) {}

        const T& operator*() const {
            return array->data[index];
        }

        const_iterator& operator++() {
            index++;
            return *this;
        }

        bool operator!=(const const_iterator& other) const {
            return index != other.index || array != other.array;
        }
    };

    iterator begin() {
        return iterator(this, 0);
    }

    iterator end() {
        return iterator(this, size);
    }

    const_iterator begin() const {
        return const_iterator(this, 0);
    }

    const_iterator end() const {
        return const_iterator(this, size);
    }

    void swap(DynamicArray& other) noexcept {
        std::swap(data, other.data);
        std::swap(size, other.size);
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) {
            return *this;
        }

        DynamicArray temp(other);
        swap(temp);

        return *this;
    }

    DynamicArray(DynamicArray&& other) noexcept {
        data = other.data;
        size = other.size;

        other.data = nullptr;
        other.size = 0;
    }

    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this == &other) {
            return *this;
        }

        delete[] data;

        data = other.data;
        size = other.size;

        other.data = nullptr;
        other.size = 0;

        return *this;
    }
};

#endif
