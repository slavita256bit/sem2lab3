#include "Input.h"
#include "Vehicle.h"
#include <charconv>
#include <cctype>
#include <cmath>
#include <iostream>
#include <limits>

namespace input
{
    static bool is_english(const String& text);

    // Сообщение об ошибке и приглашение к повторному вводу
    static void retry_input(const String& field, const char* message)
    {
        std::cerr << "Ошибка (" << field << "): " << message << ".\n";
        std::cout << "Повторите ввод ";
    }

    // Чтение одной строки с ограничением длины
    static bool read_line(std::istream& stream, String& line, const String& field)
    {
        String buffer(MAX_LENGTH);
        stream.getline(buffer.begin(), buffer.get_length() + 1);
        if (stream)
        {
            int length = static_cast<int>(stream.gcount()) - (stream.eof() ? 0 : 1);
            line = buffer(0, length);
            return true;
        }

        if (!stream.bad() && !stream.eof() && stream.gcount() == MAX_LENGTH)
        {
            stream.clear();
            stream.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (stream)
                retry_input(field, "Строка длиннее 80 символов");
        }

        return false;
    }

    // Преобразование всей строки в число
    template<typename T>
    static bool parse_number(const String& line, const String& field, T& value)
    {
        auto result = std::from_chars(line.begin(), line.end(), value);
        if (result.ec == std::errc::invalid_argument)
            retry_input(field, "Введите число");
        else if (result.ec == std::errc::result_out_of_range)
            retry_input(field, "Число слишком велико");
        else if (result.ptr != line.end())
            retry_input(field, "Лишние символы после числа");
        else
            return true;

        return false;
    }

    // Ввод марки с повтором
    String read_brand(std::istream& stream)
    {
        while (stream)
        {
            std::cout << "(1–" << MAX_LENGTH << " символов, латинские буквы, можно цифры и дефис): ";
            String brand;
            if (!read_line(stream, brand, BRAND_FIELD_NAME))
                continue;

            if (is_english(brand))
                return brand;
            retry_input(BRAND_FIELD_NAME, "Нужна марка с латинскими буквами");
        }

        return {};
    }

    // Ввод целого числа с повтором
    int read_int(std::istream& stream, int min, int max, const String& field)
    {
        while (stream)
        {
            std::cout << "(целое число, " << min << ".." << max << "): ";
            String line;
            int value = 0;
            if (!read_line(stream, line, field) || !parse_number(line, field, value))
                continue;

            if (value >= min && value <= max)
                return value;
            retry_input(field, "Значение вне диапазона");
        }

        return 0;
    }

    // Ввод положительного числа с повтором
    double read_positive(std::istream& stream, const String& field)
    {
        while (stream)
        {
            std::cout << "(конечное число больше 0, десятичная точка): ";
            String line;
            double value = 0;
            if (!read_line(stream, line, field) || !parse_number(line, field, value))
                continue;

            if (std::isfinite(value) && value > 0)
                return value;
            retry_input(field, "Нужно положительное конечное число");
        }

        return 0;
    }

    // Проверка марки с латинскими буквами
    static bool is_english(const String& text)
    {
        bool has_letter = false;
        for (char ch : text)
        {
            if (std::isdigit(static_cast<unsigned char>(ch)) || ch == '-')
                continue;

            if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')))
                return false;

            has_letter = true;
        }

        return has_letter;
    }
}
