#include "temperature.h"

#include <cassert>
#include <cmath>

Temperature::Temperature() : celsius_(0.0) {
}

Temperature::Temperature(double value, char unit) {
    assert(unit == 'C' || unit == 'F' || unit == 'K');
    assert(std::isfinite(value));

    if (unit == 'F') {
        celsius_ = (value - 32.0) * 5.0 / 9.0;
    } else if (unit == 'K') {
        celsius_ = value - 273.15;
    } else {
        celsius_ = value;
    }

    celsius_ = std::round(celsius_ * 1000000.0) / 1000000.0;
    assert(std::isfinite(celsius_));
    if (celsius_ == 0.0) {
        celsius_ = 0.0;
    }
}

bool Temperature::operator==(const Temperature& other) const {
    return celsius_ == other.celsius_;
}

std::ostream& operator<<(std::ostream& out, const Temperature& value) {
    std::streamsize old_precision = out.precision(15);
    out << value.celsius_ << " C";
    out.precision(old_precision);
    return out;
}
