#include "DumpTruck.h"
#include <iostream>
#include "Input.h"
#include <format>

// Получение объёма кузова
double DumpTruck::get_body_volume() const
{
    return this->body_volume;
}

// Изменение объёма кузова
void DumpTruck::set_body_volume(double value)
{
    this->body_volume = value;
}

// Изменение выбранного поля
bool DumpTruck::change_field(VehicleField field)
{
    if (field != VehicleField::BodyVolume)
        return CargoVehicle::change_field(field);

    std::cout << BODY_VOLUME_FIELD_NAME << ", м3 ";
    auto value = input::read_positive(std::cin, BODY_VOLUME_FIELD_NAME);
    if (std::cin)
        this->set_body_volume(value);

    return static_cast<bool>(std::cin);
}

// Вывод шапки таблицы
void DumpTruck::print_header(std::ostream& stream) const
{
    CargoVehicle::print_header(stream);
    stream << std::format(DUMP_TRUCK_TABLE_FORMAT, "Кузов (м3)");
}

std::istream& operator>>(std::istream& stream, DumpTruck& object)
{
    std::cout << "Введите характеристики самосвала.\n";
    stream >> static_cast<CargoVehicle&>(object);
    if (!stream)
        return stream;
    std::cout << BODY_VOLUME_FIELD_NAME << " (м3) ";
    auto value = input::read_positive(stream, BODY_VOLUME_FIELD_NAME);
    if (stream)
        object.set_body_volume(value);

    return stream;
}

std::ostream& operator<<(std::ostream& stream, const DumpTruck& object)
{
    stream << static_cast<const CargoVehicle&>(object);
    stream << std::format(DUMP_TRUCK_TABLE_FORMAT, std::format("{:.1f}", object.get_body_volume()));

    return stream;
}

// Сравнение объёма кузова
bool DumpTruck::operator<(const DumpTruck& other) const
{
    return this->body_volume < other.body_volume;
}

// Сравнение объёма кузова
bool DumpTruck::operator>(const DumpTruck& other) const
{
    return other < *this;
}

// Сравнение объёма кузова
bool DumpTruck::operator<=(const DumpTruck& other) const
{
    return other >= *this;
}

// Сравнение объёма кузова
bool DumpTruck::operator>=(const DumpTruck& other) const
{
    return !(*this < other);
}

// Равенство всех полей
bool DumpTruck::operator==(const DumpTruck& other) const
{
    return CargoVehicle::operator==(other) && this->body_volume == other.body_volume;
}

// Неравенство полей
bool DumpTruck::operator!=(const DumpTruck& other) const
{
    return !(*this == other);
}
