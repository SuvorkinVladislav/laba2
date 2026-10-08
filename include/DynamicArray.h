#pragma once
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <new>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <cmath>
#include <typeinfo>
template <typename T>
class DynamicArray {
public:
    explicit DynamicArray(size_t size) {
        this->size_ = size;
        this->data_ = newArray(size);
    }

    ~DynamicArray() {
        delete[] data_;
    }

    DynamicArray(const DynamicArray& other) {
        this->size_ = other.size_;
        this->data_ = newArray(other.size_);
        try {
            for (size_t index = 0; index < other.size_; index++) {
                this->data_[index] = other.data_[index];
            }
        } catch (...) {
            delete[] data_;
            throw;
        }
    }

    size_t size() const{
        return size_;
    }
    void print() const {
        std::cout << "[";
        for (size_t index = 0; index < this->size(); index++) {
            if (index > 0) std::cout << ", ";
            std::cout << data_[index];
        }
        std::cout << "]" << std::endl;
    }

    void set(size_t index, const T& value) {
        if (index >= size_) {
            throw std::out_of_range("индекс " + std::to_string(index) + " вне границ массива");
        }
        checkValue(value);

        data_[index] = value;
    }
    T get(size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("индекс " + std::to_string(index) + " вне границ массива");
        }
        return data_[index];
    }

    void push_back(const T& value) {
        checkValue(value);

        T* new_data = newArray(this->size_+1);
        try {
            for (size_t index = 0; index < size_; index++) {
                new_data[index] = this->data_[index];
            }
            new_data[size_] = value;
        } catch (...) {
            delete[] new_data;
            throw;
        }
        delete[] data_;
        data_ = new_data;
        size_++;
    }

    void add(const DynamicArray& other) {
        size_t minSize = std::min(other.size_, this->size_);

        for (size_t index = 0; index < minSize; index++) {
            this->data_[index] += other.data_[index];
        }
    }
    void sub(const DynamicArray& other) {
        size_t minSize = std::min(other.size_, this->size_);

        for (size_t index = 0; index < minSize; index++) {
            this->data_[index] -= other.data_[index];
        }
    }

    friend std::ostream& operator<<(std::ostream& os, const DynamicArray& arr) {
        os << "[";
        for (size_t index = 0; index < arr.size_; index++) {
            if (index > 0) os << ", ";
            os << arr.data_[index];
        }
        os << "]";
        return os;
    }

    double distance(const DynamicArray& other) const {
        if constexpr (std::is_arithmetic_v<T>) {
            if (other.size_ != size_) {
                throw std::invalid_argument("размеры массивов различаются");
            }
            long double sum = 0;

            for (size_t index = 0; index < other.size_; index++) {
                long double dif = static_cast<long double>(other.data_[index])
                                - static_cast<long double>(data_[index]);
                sum += dif * dif;
            }

            return static_cast<double>(std::sqrt(sum));
        } else {
            throw std::bad_typeid();
        }
    }

private:
    T* data_;
    size_t size_;
    void checkValue(const T& value) const {
        if constexpr (std::is_integral_v<T>) {
            bool invalid;
            if constexpr (std::is_signed_v<T>) {
                const auto number = static_cast<long long>(value);
                invalid = number < -100 || number > 100;
            } else {
                invalid = static_cast<unsigned long long>(value) > 100;
            }
            if (invalid) {
                throw std::invalid_argument("значение " + std::to_string(value) + " вне диапазона [-100; 100]");
            }
        }
    }

    static T* newArray(size_t size) {
        return new T[size]();
    }
};
