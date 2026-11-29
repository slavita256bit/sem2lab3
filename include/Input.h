#pragma once
#include <iosfwd>

namespace input
{
    bool read_choice(std::istream& stream, int& number, int min, int max);
}
