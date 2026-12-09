#ifndef SEM2LAB3_INTERACTION_TPP
#define SEM2LAB3_INTERACTION_TPP
#include "Interaction.h"
#include "Input.h"
#include <iostream>

// Выполнение действия меню
template<typename T>
void Interaction<T>::run()
{
    std::cout << '\n';
    std::cout << "1 - выбрать таблицу класса\n";
    std::cout << "2 - добавить объект\n";
    std::cout << "3 - изменить объект\n";
    std::cout << "4 - удалить объект\n";
    std::cout << "0 - вернуться к выбору класса\n";
    std::cout << "Действие: ";
    int action = 0;
    if (!input::read_choice(std::cin, action, 0, 4) || action == 0)
        return;

    if (action == 1)
    {
        this->print_table();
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

    if (!std::cin.fail())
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
    std::cin >> object;
    if (!std::cin.fail())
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

#endif
