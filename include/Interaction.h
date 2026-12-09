#ifndef SEM2LAB3_INTERACTION_H
#define SEM2LAB3_INTERACTION_H
#include "BinaryTree.h"

class Vehicle;

bool edit_field(Vehicle& object);      // Выбор и ввод поля

template<typename T>
class Interaction
{
private:
    BinaryTree<T>& tree;

    void print_table() const;                                     // Вывод таблицы
    void add_object();                                            // Ввод и добавление объекта
    void edit_object(int number);                                 // Изменение объекта
    void remove_object(int number);                               // Удаление объекта
    void filter_objects() const;                                                                    // Поиск по выбранному фильтру

public:
    explicit Interaction(BinaryTree<T>& tree) : tree(tree) {}

    void run();                                                   // Выполнение действия меню
};

#include "Interaction.tpp"

#endif
