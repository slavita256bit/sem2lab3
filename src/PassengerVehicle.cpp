#include "PassengerVehicle.h"
#include <iostream>
#include "Input.h"
#include <format>

// Получение числа мест
int PassengerVehicle::get_seats() const
{
    return this->seats;
}

// Изменение числа мест
void PassengerVehicle::set_seats(int value)
{
    this->seats = value;
}

// Изменение выбранного поля
bool PassengerVehicle::change_field(VehicleField field)
{
    if (field != VehicleField::Seats)
        return Vehicle::change_field(field);

    std::cout << "Новое значение ";
    auto value = input::read_int(std::cin, 1, MAX_SEATS, SEATS_FIELD_NAME);
    if (std::cin)
        this->set_seats(value);

    return static_cast<bool>(std::cin);
}

// Вывод шапки таблицы
void PassengerVehicle::print_header(std::ostream& stream) const
{
    Vehicle::print_header(stream);
    stream << std::format(PASSENGER_VEHICLE_TABLE_FORMAT, "Мест");
}

std::istream& operator>>(std::istream& stream, PassengerVehicle& object)
{
    stream >> static_cast<Vehicle&>(object);
    if (!stream)
        return stream;
    std::cout << SEATS_FIELD_NAME << ' ';
    auto value = input::read_int(stream, 1, MAX_SEATS, SEATS_FIELD_NAME);
    if (stream)
        object.set_seats(value);

    return stream;
}

std::ostream& operator<<(std::ostream& stream, const PassengerVehicle& object)
{
    stream << static_cast<const Vehicle&>(object);
    stream << std::format(PASSENGER_VEHICLE_TABLE_FORMAT, object.get_seats());

    return stream;
}

// Равенство всех полей
bool PassengerVehicle::operator==(const PassengerVehicle& other) const
{
    return Vehicle::operator==(other) && this->seats == other.seats;
}

// Неравенство полей
bool PassengerVehicle::operator!=(const PassengerVehicle& other) const
{
    return !(*this == other);
}
