#pragma once

#include "temperature.h"
#include <cstddef>

class TemperatureSet {
public:
    TemperatureSet();
    TemperatureSet(const TemperatureSet& other);
    TemperatureSet(TemperatureSet&& other) noexcept;
    TemperatureSet& operator=(const TemperatureSet& other);
    TemperatureSet& operator=(TemperatureSet&& other) noexcept;
    ~TemperatureSet();

    bool add(const Temperature& value);
    bool remove(const Temperature& value);
    bool contains(const Temperature& value) const;
    bool operator()(const Temperature& value) const;

    std::size_t size() const;
    bool empty() const;

    TemperatureSet& operator+=(const Temperature& value);
    TemperatureSet& operator-=(const Temperature& value);

    TemperatureSet operator|(const TemperatureSet& other) const;
    TemperatureSet operator&(const TemperatureSet& other) const;
    TemperatureSet operator-(const TemperatureSet& other) const;

    bool operator==(const TemperatureSet& other) const;
    bool operator!=(const TemperatureSet& other) const;

    friend std::ostream& operator<<(std::ostream& out, const TemperatureSet& set);

private:
    void grow();
    void swap(TemperatureSet& other) noexcept;

    Temperature* data_;
    std::size_t size_;
    std::size_t capacity_;
};
