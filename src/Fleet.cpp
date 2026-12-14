#include "FileTrees.h"
#include "BinaryTree.h"
#include "DumpTruck.h"
#include "Bus.h"
#include "Trolleybus.h"

#include "FileTxt.h"
#include "FileTrees.h"
#include "InputError.h"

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
void read_tree(std::istream& stream, BinaryTree<T>& tree, FileFormat format)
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
void write_tree(std::ostream& stream, const BinaryTree<T>& tree, FileFormat format)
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


template void read_tree(std::istream&, BinaryTree<DumpTruck>&, FileFormat);
template void write_tree(std::ostream&, const BinaryTree<DumpTruck>&, FileFormat);

template void read_tree(std::istream&, BinaryTree<Bus>&, FileFormat);
template void write_tree(std::ostream&, const BinaryTree<Bus>&, FileFormat);

template void read_tree(std::istream&, BinaryTree<Trolleybus>&, FileFormat);
template void write_tree(std::ostream&, const BinaryTree<Trolleybus>&, FileFormat);
