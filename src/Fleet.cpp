#include "Fleet.h"
#include "File_txt.h"
#include "File_bin.h"
#include "InputError.h"
#include <algorithm>

static const char FILE_SIGNATURE[] = "SEM2LAB6";

// Чтение числового значения
template<typename T>
static std::istream& read_number(std::istream& stream, T& value)
{
    return stream.read(reinterpret_cast<char*>(&value), sizeof(value));
}

// Запись числового значения
template<typename T>
static std::ostream& write_number(std::ostream& stream, T value)
{
    return stream.write(reinterpret_cast<const char*>(&value), sizeof(value));
}

// Чтение марки и года
static std::istream& read_record(std::istream& stream, Vehicle& object)
{
    int length = 0;
    if (read_number(stream, length).fail())
        return stream;
    if (length < 1 || length > MAX_LENGTH)
    {
        stream.setstate(std::ios::failbit);
        return stream;
    }

    String brand(length);
    int year = 0;
    if (!stream.read(brand.begin(), length).fail() && !read_number(stream, year).fail())
    {
        object.set_brand(brand);
        object.set_year(year);
    }

    return stream;
}

// Запись марки и года
static std::ostream& write_record(std::ostream& stream, const Vehicle& object)
{
    const String& brand = object.get_brand();
    write_number(stream, brand.get_length()).write(brand.begin(), brand.get_length());
    return write_number(stream, object.get_year());
}

// Чтение базовых полей и грузоподъёмности
static std::istream& read_record(std::istream& stream, CargoVehicle& object)
{
    double value = 0;
    if (!read_record(stream, static_cast<Vehicle&>(object)).fail() && !read_number(stream, value).fail())
        object.set_payload(value);

    return stream;
}

// Запись базовых полей и грузоподъёмности
static std::ostream& write_record(std::ostream& stream, const CargoVehicle& object)
{
    write_record(stream, static_cast<const Vehicle&>(object));
    return write_number(stream, object.get_payload());
}

// Чтение базовых полей и числа мест
static std::istream& read_record(std::istream& stream, PassengerVehicle& object)
{
    int value = 0;
    if (!read_record(stream, static_cast<Vehicle&>(object)).fail() && !read_number(stream, value).fail())
        object.set_seats(value);

    return stream;
}

// Запись базовых полей и числа мест
static std::ostream& write_record(std::ostream& stream, const PassengerVehicle& object)
{
    write_record(stream, static_cast<const Vehicle&>(object));
    return write_number(stream, object.get_seats());
}

// Чтение базовых полей и объёма кузова
static std::istream& read_record(std::istream& stream, DumpTruck& object)
{
    double value = 0;
    if (!read_record(stream, static_cast<CargoVehicle&>(object)).fail() && !read_number(stream, value).fail())
        object.set_body_volume(value);

    return stream;
}

// Запись базовых полей и объёма кузова
static std::ostream& write_record(std::ostream& stream, const DumpTruck& object)
{
    write_record(stream, static_cast<const CargoVehicle&>(object));
    return write_number(stream, object.get_body_volume());
}

// Чтение базовых полей и номера маршрута
static std::istream& read_record(std::istream& stream, Bus& object)
{
    int value = 0;
    if (!read_record(stream, static_cast<PassengerVehicle&>(object)).fail() && !read_number(stream, value).fail())
        object.set_route(value);

    return stream;
}

// Запись базовых полей и номера маршрута
static std::ostream& write_record(std::ostream& stream, const Bus& object)
{
    write_record(stream, static_cast<const PassengerVehicle&>(object));
    return write_number(stream, object.get_route());
}

// Чтение базовых полей и ёмкости аккумулятора
static std::istream& read_record(std::istream& stream, Trolleybus& object)
{
    double value = 0;
    if (!read_record(stream, static_cast<PassengerVehicle&>(object)).fail() && !read_number(stream, value).fail())
        object.set_battery_capacity(value);

    return stream;
}

// Запись базовых полей и ёмкости аккумулятора
static std::ostream& write_record(std::ostream& stream, const Trolleybus& object)
{
    write_record(stream, static_cast<const PassengerVehicle&>(object));
    return write_number(stream, object.get_battery_capacity());
}

// Чтение количества записей и записей дерева
template<typename T>
static void read_tree(std::istream& stream, BinaryTree<T>& tree, FileFormat format)
{
    int count = 0;
    if (format == FileFormat::Text)
        stream >> count;
    else
        read_number(stream, count);

    if (stream.fail() || count < 0)
    {
        stream.setstate(std::ios::failbit);
        return;
    }

    for (int i = 0; i < count && !stream.fail(); i++)
    {
        T object;
        if (format == FileFormat::Text)
            stream >> object;
        else
            read_record(stream, object);

        if (!stream.fail())
            tree.add(object);
    }
}

// Запись количества записей и записей дерева
template<typename T>
static void write_tree(std::ostream& stream, const BinaryTree<T>& tree, FileFormat format)
{
    if (format == FileFormat::Text)
        stream << tree.size() << '\n';
    else
        write_number(stream, tree.size());

    for (const T& object : iterate(tree))
    {
        if (format == FileFormat::Text)
            stream << object << '\n';
        else
            write_record(stream, object);

        if (stream.fail())
            return;
    }
}

// Чтение текстового снимка
std::istream& operator>>(std::istream& stream, Fleet& fleet)
{
    String signature;
    stream >> signature;
    if (stream.fail() || signature != FILE_SIGNATURE)
    {
        stream.setstate(std::ios::failbit);
        return stream;
    }

    read_tree(stream, fleet.dump_trucks, FileFormat::Text);
    read_tree(stream, fleet.buses, FileFormat::Text);
    read_tree(stream, fleet.trolleybuses, FileFormat::Text);

    return stream;
}

// Запись текстового снимка
std::ostream& operator<<(std::ostream& stream, const Fleet& fleet)
{
    stream << FILE_SIGNATURE << '\n';
    write_tree(stream, fleet.dump_trucks, FileFormat::Text);
    write_tree(stream, fleet.buses, FileFormat::Text);
    write_tree(stream, fleet.trolleybuses, FileFormat::Text);

    return stream;
}

// Чтение бинарного снимка
std::istream& read_binary(std::istream& stream, Fleet& fleet)
{
    char signature[sizeof(FILE_SIGNATURE) - 1]{};
    if (stream.read(signature, sizeof(signature)).fail() || !std::equal(signature, signature + sizeof(signature), FILE_SIGNATURE))
    {
        stream.setstate(std::ios::failbit);
        return stream;
    }

    read_tree(stream, fleet.dump_trucks, FileFormat::Binary);
    read_tree(stream, fleet.buses, FileFormat::Binary);
    read_tree(stream, fleet.trolleybuses, FileFormat::Binary);

    return stream;
}

// Запись бинарного снимка
std::ostream& write_binary(std::ostream& stream, const Fleet& fleet)
{
    stream.write(FILE_SIGNATURE, sizeof(FILE_SIGNATURE) - 1);
    write_tree(stream, fleet.dump_trucks, FileFormat::Binary);
    write_tree(stream, fleet.buses, FileFormat::Binary);
    write_tree(stream, fleet.trolleybuses, FileFormat::Binary);

    return stream;
}

// Загрузка всех деревьев
void Fleet::load(FileFormat format, const String& path)
{
    Fleet loaded;
    try
    {
        if (format == FileFormat::Text)
        {
            File_txt<Fleet> file(path, std::ios::in);
            file.read(loaded);
            file.finish_read();
        }
        else
        {
            File_bin<Fleet> file(path, std::ios::in);
            file.read(loaded);
            file.finish_read();
        }
    }
    catch (const InputError&)
    {
        throw ErrorFile(ErrorCode::FileRead, "В файле недопустимое поле объекта");
    }

    this->dump_trucks.swap(loaded.dump_trucks);
    this->buses.swap(loaded.buses);
    this->trolleybuses.swap(loaded.trolleybuses);
}

// Сохранение всех деревьев
void Fleet::save(FileFormat format, const String& path) const
{
    if (format == FileFormat::Text)
    {
        File_txt<Fleet> file(path, std::ios::out);
        file.write(*this);
        file.finish_write();
    }
    else
    {
        File_bin<Fleet> file(path, std::ios::out);
        file.write(*this);
        file.finish_write();
    }
}

// Дерево самосвалов
BinaryTree<DumpTruck>& Fleet::get_dump_trucks()
{
    return this->dump_trucks;
}

// Дерево автобусов
BinaryTree<Bus>& Fleet::get_buses()
{
    return this->buses;
}

// Дерево троллейбусов
BinaryTree<Trolleybus>& Fleet::get_trolleybuses()
{
    return this->trolleybuses;
}
