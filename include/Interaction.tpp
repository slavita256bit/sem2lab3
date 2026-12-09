#pragma once
#include "Vehicle.h"
#include "Filter.h"
#include "Input.h"
#include "InputError.h"
#include "ContainerError.h"
#include <iterator>

// Выполнение действия меню
template<typename T>
void Interaction<T>::run(int action)
{
    if (action == 1)
    {
        this->print_table();
        return;
    }

    if (action == 5)
    {
        this->filter_objects();
        return;
    }

    if (action == 2)
        this->add_object();
    else
    {
        this->print_table();
        int count = this->tree.size();
        if (count == 0)
            return;

        std::cout << "Номер объекта ";
        // int number = input::read_int(std::cin, 0, count - 1, "номер объекта");
        int number = input::read_index(std::cin, count, "номер объекта");
        if (action == 3)
            this->edit_object(number);
        else
            this->remove_object(number);
    }

    std::cout << '\n';
    this->print_table();
}

// Вывод таблицы
template<typename T>
void Interaction<T>::print_table() const
{
    this->tree.print_header(std::cout);
    std::cout << this->tree;
}

// Ввод и добавление объекта
template<typename T>
void Interaction<T>::add_object()
{
    T* object = new T;
    try
    {
        object->print_read_info(std::cin);
        this->tree.add(object);
    }
    catch (...)
    {
        delete object;
        throw;
    }
}

// Изменение объекта
template<typename T>
void Interaction<T>::edit_object(int number)
{
    T* object = new T(this->tree[number]);
    BinaryTree<T>* original = nullptr;
    try
    {
        original = this->tree.find(*object);
        edit_field(*object);
        this->tree.add(object);
    }
    catch (...)
    {
        delete object;
        throw;
    }

    original->remove();
}

// Удаление объекта
template<typename T>
void Interaction<T>::remove_object(int number)
{
    T object = this->tree[number];
    this->tree.find(object)->remove();
}

// Поиск по выбранному фильтру
template<typename T>
void Interaction<T>::filter_objects() const
{
    if (this->tree.empty())
    {
        std::cout << "Нет объектов для поиска.\n";
        return;
    }

    String brand;
    int year = 0;
    const Filter filters[] =
    {
        {BRAND_FIELD_NAME, [&brand](const Vehicle& object) { return object.get_brand() == brand; }},
        {YEAR_FIELD_NAME, [&year](const Vehicle& object) { return object.get_year() == year; }}
    };

    int count = static_cast<int>(std::size(filters));
    for (int i = 0; i < count; i++)
        std::cout << i + 1 << " - " << filters[i].get_name() << '\n';
    std::cout << "0 - отменить поиск\n";
    std::cout << "Фильтр ";
    int choice = input::read_int(std::cin, 0, count, "фильтр");
    if (choice == 0)
        return;

    const Filter& filter = filters[choice - 1];
    std::cout << filter.get_name() << ' ';
    if (choice == 1)
        brand = input::read_brand(std::cin);
    else
        year = input::read_int(std::cin, MIN_YEAR, CURRENT_YEAR, YEAR_FIELD_NAME);

    bool found = false;
    int number = 0;
    for (const T& object : iterate(this->tree))
    {
        if (filter(object))
        {
            if (!found)
                this->tree.print_header(std::cout);
            std::cout << std::format("{:<3}  ", number) << object << '\n';
            found = true;
        }
        number++;
    }
    if (!found)
        std::cout << "Совпадений нет.\n";
}

// Выбор и ввод поля
template<typename T>
void Interaction<T>::edit_field(T& object)
{
    std::cout << static_cast<int>(VehicleField::Brand) << " - " << BRAND_FIELD_NAME << '\n';
    std::cout << static_cast<int>(VehicleField::Year) << " - " << YEAR_FIELD_NAME << '\n';
    std::cout << static_cast<int>(VehicleField::Payload) << " - " << PAYLOAD_FIELD_NAME << '\n';
    std::cout << static_cast<int>(VehicleField::BodyVolume) << " - " << BODY_VOLUME_FIELD_NAME << '\n';
    std::cout << static_cast<int>(VehicleField::Seats) << " - " << SEATS_FIELD_NAME << '\n';
    std::cout << static_cast<int>(VehicleField::Route) << " - " << ROUTE_FIELD_NAME << '\n';
    std::cout << static_cast<int>(VehicleField::BatteryCapacity) << " - " << BATTERY_CAPACITY_FIELD_NAME << '\n';
    while (true)
    {
        std::cout << "Параметр ";
        int field = input::read_int(std::cin, static_cast<int>(VehicleField::Brand), static_cast<int>(VehicleField::BatteryCapacity), "параметр");
        try
        {
            object.change_field(static_cast<VehicleField>(field));
            return;
        }
        catch (const InputError& error)
        {
            if (error.get_code() != static_cast<int>(ErrorCode::InvalidField))
                throw;
            std::cout << "Ошибка " << error.get_code() << ": " << error.get_message() << ".\n";
        }
    }
}
