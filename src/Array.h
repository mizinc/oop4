#pragma once
#include <memory>

template<class T>
class Array {
private:
    std::shared_ptr<T[]> data;
    size_t capacity_;
    size_t size_;

    void resize(size_t newCapacity) {
        std::shared_ptr<T[]> newData(new T[newCapacity]);
        
        for (size_t i = 0; i < size_; ++i) {
            newData[i] = std::move(data[i]);
        }
        
        data = std::move(newData);
        capacity_ = newCapacity;
    }

public:
    Array() : data(new T[10]), capacity_(10), size_(0) {}
    
    Array(size_t initialCapacity) : data(new T[initialCapacity]), 
                                   capacity_(initialCapacity), size_(0) {}
    
    void push_back(const T& value) {
        if (size_ >= capacity_) {
            resize(capacity_ * 2);
        }
        data[size_++] = value;
    }
    
    void erase(size_t index) {
        if (index >= size_) return;
        
        for (size_t i = index; i < size_ - 1; ++i) {
            data[i] = std::move(data[i + 1]);
        }
        --size_;
    }
    
    T& operator[](size_t index) {
        return data[index];
    }
    
    const T& operator[](size_t index) const {
        return data[index];
    }
    
    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    
    double totalArea() const {
        double total = 0;
        for (size_t i = 0; i < size_; ++i) {
            total += static_cast<double>(*data[i]);
        }
        return total;
    }
};