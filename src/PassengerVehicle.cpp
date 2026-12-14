#include "PassengerVehicle.h"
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
    input::check_int(value, 1, MAX_SEATS, SEATS_FIELD_NAME);
    this->seats = value;
}

// Изменение выбранного поля
void PassengerVehicle::change_field(VehicleField field)
{
    if (field != VehicleField::Seats)
    {
        Vehicle::change_field(field);
        return;
    }

    std::cout << "Новое значение ";
    this->set_seats(input::read_int(std::cin, 1, MAX_SEATS, SEATS_FIELD_NAME));
}

// Вывод шапки таблицы
void PassengerVehicle::print_header(std::ostream& stream) const
{
    Vehicle::print_header(stream);
    stream << std::format(PASSENGER_VEHICLE_TABLE_FORMAT, "Мест");
}

// Ввод полей с подсказками
void PassengerVehicle::read_fields(std::istream& stream)
{
    Vehicle::read_fields(stream);
    std::cout << SEATS_FIELD_NAME << ' ';
    this->set_seats(input::read_int(stream, 1, MAX_SEATS, SEATS_FIELD_NAME));
}

// Чтение текстовой записи
std::fstream& operator>>(std::fstream& stream, PassengerVehicle& object)
{
    stream >> static_cast<Vehicle&>(object);
    int value = 0;
    stream.read(reinterpret_cast<char*>(&value), sizeof(value));
    if (!stream.fail())
        object.set_seats(value);

    return stream;
}

std::fstream& operator<<(std::fstream& stream, const PassengerVehicle& object)
{
    stream << static_cast<const Vehicle&>(object);
    int value = object.get_seats();
    stream.write(reinterpret_cast<const char*>(&value), sizeof(value));
    return stream;
}

std::istream& operator>>(std::istream& stream, PassengerVehicle& object)
{
    int value = 0;
    stream >> static_cast<Vehicle&>(object) >> value;
    if (!stream.fail())
        object.set_seats(value);

    return stream;
}

// Вывод полей таблицы
void PassengerVehicle::print_row(std::ostream& stream) const
{
    Vehicle::print_row(stream);
    stream << std::format(PASSENGER_VEHICLE_TABLE_FORMAT, this->get_seats());
}

// Запись полей в текстовом формате
std::ostream& operator<<(std::ostream& stream, const PassengerVehicle& object)
{
    return stream << static_cast<const Vehicle&>(object) << ' ' << object.get_seats();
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
