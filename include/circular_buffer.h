#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <fstream>
#include <string>
#include <iomanip>
#include <type_traits>

template <typename T>
class CircularBuffer {
public:
    explicit CircularBuffer(std::size_t capacity) {
        if (capacity == 0) {
            throw std::invalid_argument("capacity must be greater than 0");
        }
        capacity_ = capacity;
        data_ = new T[capacity_]{};


    }
    ~CircularBuffer() {
        delete[] data_;
    }

    CircularBuffer(const CircularBuffer& other)
    : capacity_(other.capacity_),
      head_(other.head_),
      size_(other.size_) {
    data_ = new T[capacity_]{};

    for (std::size_t i = 0; i < size_; ++i) {
        const auto index = (head_ + i) % capacity_;
        data_[index] = other.data_[index];
    }

    }
    CircularBuffer& operator=(const CircularBuffer& other) {
        CircularBuffer temp(other);
        std::swap(capacity_, temp.capacity_);
        std::swap(data_, temp.data_);
        std::swap(head_, temp.head_);
        std::swap(size_, temp.size_);
        return *this;
    }

    void save(const std::string& path) const {
        std::ofstream file(path);
        if (!file) {
            throw std::runtime_error("cannot open file");
        }
        file << capacity_ << " " << size_ << '\n';
        for (std::size_t i = 0; i < size_; ++i) {
            if constexpr (std::is_same_v<T, std::string>) {
                file << std::quoted(at(i)) << '\n';
            } else {
                file << at(i) << '\n';
            }
        }
        file.close();

        if (!file) {
            throw std::runtime_error("Cannot write file");
        }
    }

    static CircularBuffer load(const std::string& path) {
        std::ifstream file(path);
        if (!file) {
            throw std::runtime_error("cannot open file");
        }
        long long capacity_value = 0;
        long long size_value = 0;

        if (!(file >> capacity_value >> size_value)) {
            throw std::runtime_error("invalid file header");
        }

        if (capacity_value <= 0 || size_value < 0 || size_value > capacity_value) {
            throw std::invalid_argument("invalid capacity or size");
        }

        const auto capacity = static_cast<std::size_t>(capacity_value);
        const auto size = static_cast<std::size_t>(size_value);

        CircularBuffer result(capacity);
        for (std::size_t i = 0; i < size; ++i) {
            T value{};
            if constexpr (std::is_same_v<T, std::string>) {
                if (!(file >> std::quoted(value))) {
                    throw std::runtime_error("cannot read string");
                }
            } else {
                if (!(file >> value)) {
                    throw std::runtime_error("cannot read element");
                }
            }
            result.push_back(value);
        }

        return result;
    }


    std::size_t size() const {
        return size_;
    }
    std::size_t capacity() const {
        return capacity_;
    }
    bool empty() const {
        return size_ == 0;
    }
    bool full() const {
        return size_ == capacity_;
    }

    void push_back(const T& value) {
        if (full()) {
            throw std::overflow_error("buffer is full");
        }
        data_[(head_ + size_) % capacity_] = value;
        size_++;
    }
    T pop_front() {
        if (empty()) {
            throw std::underflow_error("buffer is empty");
        }
        T value = data_[head_];
        head_ = (head_ + 1) % capacity_;
        size_--;
        return value;
    }
    const T& front() const {
        if (empty()) {
            throw std::underflow_error("buffer is empty");
        }
        return data_[head_];
    }
    const T& back() const {
        if (empty()) {
            throw std::underflow_error("buffer is empty");
        }
        return data_[(head_ + size_ - 1) % capacity_];
    }
    const T& at(std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("index out of range");
        }
        return data_[(head_ + index) % capacity_];
    }
    void clear() {
        size_ = 0;
        head_ = 0;
    }
private:
    T* data_ = nullptr;
    std::size_t capacity_;
    std::size_t head_ = 0;
    std::size_t size_ = 0;
};
