#include "DumpTruck.h"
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
    input::check_positive(value, BODY_VOLUME_FIELD_NAME);
    this->body_volume = value;
}

// Изменение выбранного поля
void DumpTruck::change_field(VehicleField field)
{
    if (field != VehicleField::BodyVolume)
    {
        CargoVehicle::change_field(field);
        return;
    }

    std::cout << BODY_VOLUME_FIELD_NAME << ", м3 ";
    this->set_body_volume(input::read_positive(std::cin, BODY_VOLUME_FIELD_NAME));
}

// Ввод объекта с подсказкой
DumpTruck& DumpTruck::print_read_info(std::istream& stream)
{
    std::cout << "Самосвал. Вводите по одному полю на строку.\n";
    CargoVehicle::read_fields(stream);
    std::cout << BODY_VOLUME_FIELD_NAME << " (м3) ";
    this->set_body_volume(input::read_positive(stream, BODY_VOLUME_FIELD_NAME));

    return *this;
}

// Вывод шапки таблицы
void DumpTruck::print_header(std::ostream& stream) const
{
    CargoVehicle::print_header(stream);
    stream << std::format(DUMP_TRUCK_TABLE_FORMAT, "Кузов (м3)");
}

// Чтение текстовой записи
std::fstream& operator>>(std::fstream& stream, DumpTruck& object)
{
    stream >> static_cast<CargoVehicle&>(object);
    double value = 0;
    stream.read(reinterpret_cast<char*>(&value), sizeof(value));
    if (!stream.fail())
        object.set_body_volume(value);

    return stream;
}

std::fstream& operator<<(std::fstream& stream, const DumpTruck& object)
{
    stream << static_cast<const CargoVehicle&>(object);
    double value = object.get_body_volume();
    stream.write(reinterpret_cast<const char*>(&value), sizeof(value));
    return stream;
}

std::istream& operator>>(std::istream& stream, DumpTruck& object)
{
    double value = 0;
    stream >> static_cast<CargoVehicle&>(object) >> value;
    if (!stream.fail())
        object.set_body_volume(value);

    return stream;
}

// Вывод полей таблицы
void DumpTruck::print_row(std::ostream& stream) const
{
    CargoVehicle::print_row(stream);
    stream << std::format(DUMP_TRUCK_TABLE_FORMAT, std::format("{:.1f}", this->get_body_volume()));
}

// Запись полей в текстовом формате
std::ostream& operator<<(std::ostream& stream, const DumpTruck& object)
{
    return stream << static_cast<const CargoVehicle&>(object) << ' ' << std::format("{}", object.get_body_volume());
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
    return !(other < *this);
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
