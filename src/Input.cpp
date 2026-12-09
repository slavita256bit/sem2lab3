#include "Input.h"
#include <iostream>

namespace input
{
    // Чтение номера из меню
    bool read_choice(std::istream& stream, int& number, int min, int max)
    {
        stream >> number;
        if (stream.fail())
            return false;

        if (number < min || number > max)
        {
            std::cout << "Номер вне диапазона " << min << ".." << max << ".\n";
            return false;
        }

        return true;
    }
}
