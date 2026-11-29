#pragma once
#include "String.h"
#include <iosfwd>

#define MIN_YEAR 1886
#define CURRENT_YEAR 2027

namespace input
{
    String read_brand(std::istream& stream);
    int read_int(std::istream& stream, int min, int max, const String& field);
    double read_positive(std::istream& stream, const String& field);
}
