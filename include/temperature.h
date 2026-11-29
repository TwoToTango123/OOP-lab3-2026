#pragma once

#include <iostream>

class Temperature {
public:
    Temperature();
    Temperature(double value, char unit);

    bool operator==(const Temperature& other) const;
    friend std::ostream& operator<<(std::ostream& out, const Temperature& value);

private:
    double celsius_;
};
