#include "Vehicle.h"
#include "Input.h"
#include "InputError.h"
#include <format>

#define TAB_WIDTH 4

// Получение марки
const String& Vehicle::get_brand() const
{
    return this->brand;
}

// Изменение марки
void Vehicle::set_brand(const String& value)
{
    input::check_brand(value);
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
    input::check_int(value, MIN_YEAR, CURRENT_YEAR, YEAR_FIELD_NAME);
    this->year = value;
}

// Изменение выбранного поля
void Vehicle::change_field(VehicleField field)
{
    if (field == VehicleField::Brand)
    {
        std::cout << "Новая " << BRAND_FIELD_NAME << ' ';
        this->set_brand(input::read_brand(std::cin));
    }
    else if (field == VehicleField::Year)
    {
        std::cout << "Новое значение ";
        this->set_year(input::read_int(std::cin, MIN_YEAR, CURRENT_YEAR, YEAR_FIELD_NAME));
    }
    else
        throw InputError(ErrorCode::InvalidField, "У транспорта нет такого параметра", "параметр");
}

// Вывод шапки таблицы
void Vehicle::print_header(std::ostream& stream) const
{
    stream << std::format(VEHICLE_TABLE_FORMAT, "Марка", "Год");
}

// Ввод полей с подсказками
void Vehicle::read_fields(std::istream& stream)
{
    std::cout << BRAND_FIELD_NAME << ' ';
    this->set_brand(input::read_brand(stream));
    std::cout << YEAR_FIELD_NAME << " выпуска ";
    this->set_year(input::read_int(stream, MIN_YEAR, CURRENT_YEAR, YEAR_FIELD_NAME));
}

// Чтение бинарной записи
std::fstream& operator>>(std::fstream& stream, Vehicle& object)
{
    String brand;
    int year = 0;
    stream >> brand;
    stream.read(reinterpret_cast<char*>(&year), sizeof(year));
    if (stream)
    {
        object.set_brand(brand);
        object.set_year(year);
    }

    return stream;
}

// Запись бинарной записи
std::fstream& operator<<(std::fstream& stream, const Vehicle& object)
{
    int year = object.get_year();
    stream << object.get_brand();
    stream.write(reinterpret_cast<const char*>(&year), sizeof(year));
    return stream;
}

// Чтение текстовой записи
std::istream& operator>>(std::istream& stream, Vehicle& object)
{
    char brand[MAX_LENGTH + 1]{};
    int year = 0;
    stream.getline(brand, MAX_LENGTH + 1, '\t');
    if (stream >> year)
    {
        object.set_brand(brand);
        object.set_year(year);
    }

    return stream;
}

// Вывод полей таблицы
void Vehicle::print_row(std::ostream& stream) const
{
    stream << std::format(VEHICLE_TABLE_FORMAT, this->get_brand(), this->get_year());
}

// Запись полей в текстовом формате
std::ostream& operator<<(std::ostream& stream, const Vehicle& object)
{
    const String& brand = object.get_brand();
    int padding = MAX_LENGTH + TAB_WIDTH - (brand.get_length() / TAB_WIDTH + 1) * TAB_WIDTH;
    return stream << brand << '\t' << std::format("{:>{}}{:<4}  ", "", padding, object.get_year());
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
    return !(other < *this);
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
