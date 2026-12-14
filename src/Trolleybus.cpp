#include "Trolleybus.h"
#include "Input.h"
#include <format>

// Получение ёмкости аккумулятора
double Trolleybus::get_battery_capacity() const
{
    return this->battery_capacity;
}

// Изменение ёмкости аккумулятора
void Trolleybus::set_battery_capacity(double value)
{
    input::check_positive(value, BATTERY_CAPACITY_FIELD_NAME);
    this->battery_capacity = value;
}

// Ввод ёмкости аккумулятора
void Trolleybus::read_battery_capacity(std::istream& stream)
{
    this->set_battery_capacity(input::read_positive(stream, BATTERY_CAPACITY_FIELD_NAME));
}

// Изменение выбранного поля
void Trolleybus::change_field(VehicleField field)
{
    if (field != VehicleField::BatteryCapacity)
    {
        PassengerVehicle::change_field(field);
        return;
    }

    std::cout << "Новое значение ";
    this->read_battery_capacity(std::cin);
}

// Ввод объекта с подсказкой
Trolleybus& Trolleybus::print_read_info(std::istream& stream)
{
    std::cout << "Троллейбус. Вводите по одному полю на строку.\n";
    PassengerVehicle::read_fields(stream);
    std::cout << BATTERY_CAPACITY_FIELD_NAME << " (кВт·ч) ";
    this->read_battery_capacity(stream);

    return *this;
}

// Вывод шапки таблицы
void Trolleybus::print_header(std::ostream& stream) const
{
    PassengerVehicle::print_header(stream);
    stream << std::format(TROLLEYBUS_TABLE_FORMAT, "АКБ (кВт·ч)");
}

// Чтение текстовой записи
std::fstream& operator>>(std::fstream& stream, Trolleybus& object)
{
    stream >> static_cast<PassengerVehicle&>(object);
    double value = 0;
    stream.read(reinterpret_cast<char*>(&value), sizeof(value));
    if (!stream.fail())
        object.set_battery_capacity(value);

    return stream;
}

std::fstream& operator<<(std::fstream& stream, const Trolleybus& object)
{
    stream << static_cast<const PassengerVehicle&>(object);
    double value = object.get_battery_capacity();
    stream.write(reinterpret_cast<const char*>(&value), sizeof(value));
    return stream;
}

std::istream& operator>>(std::istream& stream, Trolleybus& object)
{
    double value = 0;
    stream >> static_cast<PassengerVehicle&>(object) >> value;
    if (!stream.fail())
        object.set_battery_capacity(value);

    return stream;
}

// Вывод полей таблицы
void Trolleybus::print_row(std::ostream& stream) const
{
    PassengerVehicle::print_row(stream);
    stream << std::format(TROLLEYBUS_TABLE_FORMAT, std::format("{:.1f}", this->get_battery_capacity()));
}

// Запись полей в текстовом формате
std::ostream& operator<<(std::ostream& stream, const Trolleybus& object)
{
    return stream << static_cast<const PassengerVehicle&>(object) << ' ' << std::format("{}", object.get_battery_capacity());
}

// Сравнение ёмкости аккумулятора
bool Trolleybus::operator<(const Trolleybus& other) const
{
    return this->battery_capacity < other.battery_capacity;
}

// Сравнение ёмкости аккумулятора
bool Trolleybus::operator>(const Trolleybus& other) const
{
    return other < *this;
}

// Сравнение ёмкости аккумулятора
bool Trolleybus::operator<=(const Trolleybus& other) const
{
    return !(other < *this);
}

// Сравнение ёмкости аккумулятора
bool Trolleybus::operator>=(const Trolleybus& other) const
{
    return !(*this < other);
}

// Равенство всех полей
bool Trolleybus::operator==(const Trolleybus& other) const
{
    return PassengerVehicle::operator==(other) && this->battery_capacity == other.battery_capacity;
}

// Неравенство полей
bool Trolleybus::operator!=(const Trolleybus& other) const
{
    return !(*this == other);
}
