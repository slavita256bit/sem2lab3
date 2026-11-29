#include "Vehicle.h"
#include <iostream>
#include "Input.h"
#include <format>

// Получение марки
const String& Vehicle::get_brand() const
{
    return this->brand;
}

// Изменение марки
void Vehicle::set_brand(const String& value)
{
    this->brand = value;
}

// Получение года выпуска
int Vehicle::get_year() const
{
    return this->year;
}

// Изменение года выпуска
void Vehicle::set_year(int value)
{
    this->year = value;
}

// Изменение выбранного поля
bool Vehicle::change_field(VehicleField field)
{
    if (field == VehicleField::Brand)
    {
        std::cout << "Новая " << BRAND_FIELD_NAME << ' ';
        auto value = input::read_brand(std::cin);
        if (std::cin)
            this->set_brand(value);
    }
    else if (field == VehicleField::Year)
    {
        std::cout << "Новое значение ";
        auto value = input::read_int(std::cin, MIN_YEAR, CURRENT_YEAR, YEAR_FIELD_NAME);
        if (std::cin)
            this->set_year(value);
    }
    else
        return false;

    return static_cast<bool>(std::cin);
}

// Вывод шапки таблицы
void Vehicle::print_header(std::ostream& stream) const
{
    stream << std::format(VEHICLE_TABLE_FORMAT, "Марка", "Год");
}

std::istream& operator>>(std::istream& stream, Vehicle& object)
{
    std::cout << BRAND_FIELD_NAME << ' ';
    String brand = input::read_brand(stream);
    if (!stream)
        return stream;
    object.set_brand(brand);
    std::cout << YEAR_FIELD_NAME << " выпуска ";
    auto value = input::read_int(stream, MIN_YEAR, CURRENT_YEAR, YEAR_FIELD_NAME);
    if (stream)
        object.set_year(value);

    return stream;
}

std::ostream& operator<<(std::ostream& stream, const Vehicle& object)
{
    stream << std::format(VEHICLE_TABLE_FORMAT, object.get_brand(), object.get_year());

    return stream;
}

// Сравнение года выпуска
bool Vehicle::operator<(const Vehicle& other) const
{
    return this->year < other.year;
}

// Сравнение года выпуска
bool Vehicle::operator>(const Vehicle& other) const
{
    return other < *this;
}

// Сравнение года выпуска
bool Vehicle::operator<=(const Vehicle& other) const
{
    return other >= *this;
}

// Сравнение года выпуска
bool Vehicle::operator>=(const Vehicle& other) const
{
    return !(*this < other);
}

// Равенство всех полей
bool Vehicle::operator==(const Vehicle& other) const
{
    return this->brand == other.brand && this->year == other.year;
}

// Неравенство полей
bool Vehicle::operator!=(const Vehicle& other) const
{
    return !(*this == other);
}
