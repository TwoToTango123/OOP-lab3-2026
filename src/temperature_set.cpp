#include "temperature_set.h"

#include <utility>

TemperatureSet::TemperatureSet() : data_(nullptr), size_(0), capacity_(0) {
}

TemperatureSet::TemperatureSet(const TemperatureSet& other)
    : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {
    if (capacity_ > 0) {
        data_ = new Temperature[capacity_];
        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }
}

TemperatureSet::TemperatureSet(TemperatureSet&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

TemperatureSet& TemperatureSet::operator=(const TemperatureSet& other) {
    if (this != &other) {
        TemperatureSet temp(other);
        swap(temp);
    }
    return *this;
}

TemperatureSet& TemperatureSet::operator=(TemperatureSet&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

TemperatureSet::~TemperatureSet() {
    delete[] data_;
}

void TemperatureSet::swap(TemperatureSet& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

void TemperatureSet::grow() {
    std::size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
    Temperature* new_data = new Temperature[new_capacity];
    for (std::size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

bool TemperatureSet::contains(const Temperature& value) const {
    for (std::size_t i = 0; i < size_; ++i) {
        if (data_[i] == value) {
            return true;
        }
    }
    return false;
}

bool TemperatureSet::operator()(const Temperature& value) const {
    return contains(value);
}

bool TemperatureSet::add(const Temperature& value) {
    if (contains(value)) {
        return false;
    }
    if (size_ == capacity_) {
        grow();
    }
    data_[size_] = value;
    ++size_;
    return true;
}

bool TemperatureSet::remove(const Temperature& value) {
    for (std::size_t i = 0; i < size_; ++i) {
        if (data_[i] == value) {
            for (std::size_t j = i; j + 1 < size_; ++j) {
                data_[j] = data_[j + 1];
            }
            --size_;
            return true;
        }
    }
    return false;
}

std::size_t TemperatureSet::size() const {
    return size_;
}

bool TemperatureSet::empty() const {
    return size_ == 0;
}

TemperatureSet& TemperatureSet::operator+=(const Temperature& value) {
    add(value);
    return *this;
}

TemperatureSet& TemperatureSet::operator-=(const Temperature& value) {
    remove(value);
    return *this;
}

TemperatureSet TemperatureSet::operator|(const TemperatureSet& other) const {
    TemperatureSet result(*this);
    for (std::size_t i = 0; i < other.size_; ++i) {
        result.add(other.data_[i]);
    }
    return result;
}

TemperatureSet TemperatureSet::operator&(const TemperatureSet& other) const {
    TemperatureSet result;
    for (std::size_t i = 0; i < size_; ++i) {
        if (other.contains(data_[i])) {
            result.add(data_[i]);
        }
    }
    return result;
}

TemperatureSet TemperatureSet::operator-(const TemperatureSet& other) const {
    TemperatureSet result;
    for (std::size_t i = 0; i < size_; ++i) {
        if (!other.contains(data_[i])) {
            result.add(data_[i]);
        }
    }
    return result;
}

bool TemperatureSet::operator==(const TemperatureSet& other) const {
    if (size_ != other.size_) {
        return false;
    }
    for (std::size_t i = 0; i < size_; ++i) {
        if (!other.contains(data_[i])) {
            return false;
        }
    }
    return true;
}

bool TemperatureSet::operator!=(const TemperatureSet& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& out, const TemperatureSet& set) {
    out << "{ ";
    for (std::size_t i = 0; i < set.size_; ++i) {
        if (i > 0) {
            out << ", ";
        }
        out << set.data_[i];
    }
    return out << (set.size_ == 0 ? "}" : " }");
}
