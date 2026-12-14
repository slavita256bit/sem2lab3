#include "Bus.h"
#include "Input.h"
#include <format>

// Получение номера маршрута
int Bus::get_route() const
{
    return this->route;
}

// Изменение номера маршрута
void Bus::set_route(int value)
{
    input::check_int(value, 1, MAX_ROUTE, ROUTE_FIELD_NAME);
    this->route = value;
}

// Изменение выбранного поля
void Bus::change_field(VehicleField field)
{
    if (field != VehicleField::Route)
    {
        PassengerVehicle::change_field(field);
        return;
    }

    std::cout << "Новое значение ";
    this->set_route(input::read_int(std::cin, 1, MAX_ROUTE, ROUTE_FIELD_NAME));
}

// Ввод объекта с подсказкой
Bus& Bus::print_read_info(std::istream& stream)
{
    std::cout << "Автобус. Вводите по одному полю на строку.\n";
    PassengerVehicle::read_fields(stream);
    std::cout << ROUTE_FIELD_NAME << ' ';
    this->set_route(input::read_int(stream, 1, MAX_ROUTE, ROUTE_FIELD_NAME));

    return *this;
}

// Вывод шапки таблицы
void Bus::print_header(std::ostream& stream) const
{
    PassengerVehicle::print_header(stream);
    stream << std::format(BUS_TABLE_FORMAT, "Маршрут");
}

// Чтение текстовой записи
std::fstream& operator>>(std::fstream& stream, Bus& object)
{
    stream >> static_cast<PassengerVehicle&>(object);
    int value = 0;
    stream.read(reinterpret_cast<char*>(&value), sizeof(value));
    if (!stream.fail())
        object.set_route(value);

    return stream;
}

std::fstream& operator<<(std::fstream& stream, const Bus& object)
{
    stream << static_cast<const PassengerVehicle&>(object);
    int value = object.get_route();
    stream.write(reinterpret_cast<const char*>(&value), sizeof(value));
    return stream;
}

std::istream& operator>>(std::istream& stream, Bus& object)
{
    int value = 0;
    stream >> static_cast<PassengerVehicle&>(object) >> value;
    if (!stream.fail())
        object.set_route(value);

    return stream;
}

// Вывод полей таблицы
void Bus::print_row(std::ostream& stream) const
{
    PassengerVehicle::print_row(stream);
    stream << std::format(BUS_TABLE_FORMAT, this->get_route());
}

// Запись полей в текстовом формате
std::ostream& operator<<(std::ostream& stream, const Bus& object)
{
    return stream << static_cast<const PassengerVehicle&>(object) << ' ' << object.get_route();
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
    return !(other < *this);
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
