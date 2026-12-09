#ifndef SEM2LAB3_INTERACTION_TPP
#define SEM2LAB3_INTERACTION_TPP
#include "Interaction.h"
#include "Filter.h"
#include "Input.h"
#include "Vehicle.h"
#include <iostream>
#include <iterator>

// Выполнение действия меню
template<typename T>
void Interaction<T>::run()
{
    std::cout << '\n';
    std::cout << "1 - выбрать таблицу класса\n";
    std::cout << "2 - добавить объект\n";
    std::cout << "3 - изменить объект\n";
    std::cout << "4 - удалить объект\n";
    std::cout << "5 - найти объекты\n";
    std::cout << "0 - вернуться к выбору класса\n";
    std::cout << "Действие: ";
    int action = 0;
    if (!input::read_choice(std::cin, action, 0, 5) || action == 0)
        return;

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

        std::cout << "Номер объекта: ";
        int number = 0;
        if (!input::read_choice(std::cin, number, 0, count - 1))
            return;
        if (action == 3)
            this->edit_object(number);
        else
            this->remove_object(number);
    }

    if (std::cin)
    {
        std::cout << '\n';
        this->print_table();
    }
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
    T object;
    if (std::cin >> object)
        this->tree.add(object);
}

// Изменение объекта
template<typename T>
void Interaction<T>::edit_object(int number)
{
    T object = this->tree[number];
    BinaryTree<T>* original = this->tree.find(object);
    if (!original || !edit_field(object))
        return;

    this->tree.add(object);
    original->remove();
}

// Удаление объекта
template<typename T>
void Interaction<T>::remove_object(int number)
{
    T object = this->tree[number];
    if (auto* original = this->tree.find(object))
        original->remove();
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
    std::cout << "Фильтр: ";
    int choice = 0;
    if (!input::read_choice(std::cin, choice, 0, count) || choice == 0)
        return;

    const Filter& filter = filters[choice - 1];
    std::cout << filter.get_name() << ": ";
    if (choice == 1)
        std::cin >> brand;
    else
        std::cin >> year;

    if (std::cin)
        this->tree.print_filtered(std::cout, filter);
}

#endif
