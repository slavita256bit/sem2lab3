#include "Bus.h"
#include <iostream>
#include <format>

// Получение номера маршрута
int Bus::get_route() const
{
    return this->route;
}

// Изменение номера маршрута
void Bus::set_route(int value)
{
    this->route = value;
}

// Изменение выбранного поля
bool Bus::change_field(VehicleField field)
{
    if (field != VehicleField::Route)
        return PassengerVehicle::change_field(field);

    std::cout << "Новое значение: ";
    int value = 0;
    std::cin >> value;
    if (!std::cin.fail())
        this->set_route(value);

    return static_cast<bool>(std::cin);
}

// Вывод шапки таблицы
void Bus::print_header(std::ostream& stream) const
{
    PassengerVehicle::print_header(stream);
    stream << std::format(BUS_TABLE_FORMAT, "Маршрут");
}

std::istream& operator>>(std::istream& stream, Bus& object)
{
    std::cout << "Введите характеристики автобуса.\n";
    stream >> static_cast<PassengerVehicle&>(object);
    if (stream.fail())
        return stream;
    std::cout << ROUTE_FIELD_NAME << ": ";
    int value = 0;
    stream >> value;
    if (!stream.fail())
        object.set_route(value);

    return stream;
}

std::ostream& operator<<(std::ostream& stream, const Bus& object)
{
    stream << static_cast<const PassengerVehicle&>(object);
    stream << std::format(BUS_TABLE_FORMAT, object.get_route());

    return stream;
}

// Сравнение номера маршрута
bool Bus::operator<(const Bus& other) const
{
    return this->route < other.route;
}

// Сравнение номера маршрута
bool Bus::operator>(const Bus& other) const
{
    return other < *this;
}

// Сравнение номера маршрута
bool Bus::operator<=(const Bus& other) const
{
    return other >= *this;
}

// Сравнение номера маршрута
bool Bus::operator>=(const Bus& other) const
{
    return !(*this < other);
}

// Равенство всех полей
bool Bus::operator==(const Bus& other) const
{
    return PassengerVehicle::operator==(other) && this->route == other.route;
}

// Неравенство полей
bool Bus::operator!=(const Bus& other) const
{
    return !(*this == other);
}
