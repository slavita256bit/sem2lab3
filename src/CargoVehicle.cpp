#include "CargoVehicle.h"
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
    input::check_positive(value, PAYLOAD_FIELD_NAME);
    this->payload = value;
}

// Изменение выбранного поля
void CargoVehicle::change_field(VehicleField field)
{
    if (field != VehicleField::Payload)
    {
        Vehicle::change_field(field);
        return;
    }

    std::cout << PAYLOAD_FIELD_NAME << ", т ";
    this->set_payload(input::read_positive(std::cin, PAYLOAD_FIELD_NAME));
}

// Вывод шапки таблицы
void CargoVehicle::print_header(std::ostream& stream) const
{
    Vehicle::print_header(stream);
    stream << std::format(CARGO_VEHICLE_TABLE_FORMAT, "Груз (т)");
}


// Ввод полей с подсказками
void CargoVehicle::read_fields(std::istream& stream)
{
    Vehicle::read_fields(stream);
    std::cout << PAYLOAD_FIELD_NAME << " (т) ";
    this->set_payload(input::read_positive(stream, PAYLOAD_FIELD_NAME));
}

// Чтение текстовой записи
std::fstream& operator>>(std::fstream& stream, CargoVehicle& object)
{
    stream >> static_cast<Vehicle&>(object);
    double value = 0;
    stream.read(reinterpret_cast<char*>(&value), sizeof(value));
    if (!stream.fail())
        object.set_payload(value);

    return stream;
}

std::fstream& operator<<(std::fstream& stream, const CargoVehicle& object)
{
    stream << static_cast<const Vehicle&>(object);
    double value = object.get_payload();
    stream.write(reinterpret_cast<const char*>(&value), sizeof(value));
    return stream;
}

std::istream& operator>>(std::istream& stream, CargoVehicle& object)
{
    double value = 0;
    stream >> static_cast<Vehicle&>(object) >> value;
    if (!stream.fail())
        object.set_payload(value);

    return stream;
}


// Вывод полей таблицы
void CargoVehicle::print_row(std::ostream& stream) const
{
    Vehicle::print_row(stream);
    stream << std::format(CARGO_VEHICLE_TABLE_FORMAT, std::format("{:.1f}", this->get_payload()));
}

// Запись полей в текстовом формате
std::ostream& operator<<(std::ostream& stream, const CargoVehicle& object)
{
    return stream << static_cast<const Vehicle&>(object) << ' ' << std::format("{}", object.get_payload());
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
