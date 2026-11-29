#include "CargoVehicle.h"
#include <iostream>
#include "Input.h"
#include <format>

// Получение грузоподъёмности
double CargoVehicle::get_payload() const
{
    return this->payload;
}

// Изменение грузоподъёмности
void CargoVehicle::set_payload(double value)
{
    this->payload = value;
}

// Изменение выбранного поля
bool CargoVehicle::change_field(VehicleField field)
{
    if (field != VehicleField::Payload)
        return Vehicle::change_field(field);

    std::cout << PAYLOAD_FIELD_NAME << ", т ";
    auto value = input::read_positive(std::cin, PAYLOAD_FIELD_NAME);
    if (std::cin)
        this->set_payload(value);

    return static_cast<bool>(std::cin);
}

// Вывод шапки таблицы
void CargoVehicle::print_header(std::ostream& stream) const
{
    Vehicle::print_header(stream);
    stream << std::format(CARGO_VEHICLE_TABLE_FORMAT, "Груз (т)");
}


std::istream& operator>>(std::istream& stream, CargoVehicle& object)
{
    stream >> static_cast<Vehicle&>(object);
    if (!stream)
        return stream;
    std::cout << PAYLOAD_FIELD_NAME << " (т) ";
    auto value = input::read_positive(stream, PAYLOAD_FIELD_NAME);
    if (stream)
        object.set_payload(value);

    return stream;
}


std::ostream& operator<<(std::ostream& stream, const CargoVehicle& object)
{
    stream << static_cast<const Vehicle&>(object);
    stream << std::format(CARGO_VEHICLE_TABLE_FORMAT, std::format("{:.1f}", object.get_payload()));

    return stream;
}

// Равенство всех полей
bool CargoVehicle::operator==(const CargoVehicle& other) const
{
    return Vehicle::operator==(other) && this->payload == other.payload;
}

// Неравенство полей
bool CargoVehicle::operator!=(const CargoVehicle& other) const
{
    return !(*this == other);
}
