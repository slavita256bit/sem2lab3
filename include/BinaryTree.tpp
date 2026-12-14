#pragma once
#include "BinaryTree.h"
#include <format>
#include <ranges>
#include <utility>
#include "ContainerError.h"

// Добавление с передачей владения
template<typename T>
void BinaryTree<T>::add(T* object)
{
    if (!object)
        throw ContainerError(ErrorCode::NullObject, "Пустой указатель на объект", 0);

    insertion_node(*object)->value = object;
}

// Добавление копии объекта
template<typename T>
void BinaryTree<T>::add(const T& object)
{
    BinaryTree* node = insertion_node(object);
    node->value = new T(object);
}

// Выбор ветви по ключу
template<typename T>
BinaryTree<T>*& BinaryTree<T>::get_target_child(const T& object)
{
    return object < *value ? left : right;
}

// Поиск места для вставки
template<typename T>
BinaryTree<T>* BinaryTree<T>::insertion_node(const T& object)
{
    if (empty())
        return this;

    BinaryTree*& node = get_target_child(object);
    if (!node)
        node = new BinaryTree;

    return node->insertion_node(object);
}

// Проверка непустого потомка
template<typename T>
bool BinaryTree<T>::has_child(const BinaryTree* child)
{
    return child && !child->empty();
}

// Поиск наименьшего узла
template<typename T>
BinaryTree<T>* BinaryTree<T>::find_smallest()
{
    BinaryTree* node = this;
    while (has_child(node->left))
        node = node->left;

    return node;
}

// Извлечение объекта текущего узла
template<typename T>
T* BinaryTree<T>::extract()
{
    if (empty())
        return nullptr;

    T* object = std::exchange(value, nullptr);
    bool has_left = has_child(left);
    bool has_right = has_child(right);
    if (has_left && has_right)
    {
        BinaryTree* smallest_right = right->find_smallest();
        value = smallest_right->extract();
    }
    else
    {
        BinaryTree* replacement = has_left ? left : (has_right ? right : nullptr);
        BinaryTree next;
        if (replacement)
            next.swap(*replacement);

        swap(next);
    }

    return object;
}

// Удаление элемента текущего узла
template<typename T>
bool BinaryTree<T>::remove()
{
    if (empty())
        return false;

    delete extract();

    return true;
}

// Перемещающее присваивание
template<typename T>
BinaryTree<T>& BinaryTree<T>::operator=(BinaryTree&& other) noexcept
{
    if (this != &other)
    {
        clear();
        swap(other);
    }

    return *this;
}

// Поменять два дерева местами
template<typename T>
void BinaryTree<T>::swap(BinaryTree& other) noexcept
{
    std::swap(value, other.value);
    std::swap(left, other.left);
    std::swap(right, other.right);
}

// Копирование объекта по номеру строки
template<typename T>
T BinaryTree<T>::operator[](int number)
{
    if (number < 0 || number >= size())
        throw ContainerError(ErrorCode::InvalidIndex, "Неверный номер объекта", number);

    auto objects = iterate(*this);

    return *std::ranges::next(objects.begin(), number);
}

// Поиск объекта по всем полям
template<typename T>
BinaryTree<T>* BinaryTree<T>::find(const T& object)
{
    BinaryTree* node = this;
    while (node && !node->empty())
    {
        if (*node->value == object)
            return node;

        node = node->get_target_child(object);
    }

    // return nullptr;
    throw ContainerError(ErrorCode::ObjectNotFound, "Объект не найден", -1);
}

// Вывод шапки таблицы
template<typename T>
void BinaryTree<T>::print_header(std::ostream& stream) const
{
    if (empty())
        return;

    stream << std::format("{:<3}  ", "№");
    value->print_header(stream);
    stream << '\n';
}

// Вывод строк таблицы класса
template<typename T>
std::ostream& operator<<(std::ostream& stream, const BinaryTree<T>& tree)
{
    if (tree.empty())
    {
        stream << "Нет объектов для вывода.\n";
        return stream;
    }

    for (auto [index, object] : std::views::enumerate(iterate(tree)))
    {
        stream << std::format("{:<3}  ", index);
        object.print_row(stream);
        stream << '\n';
    }

    return stream;
}

// Проверка пустого дерева
template<typename T>
bool BinaryTree<T>::empty() const
{
    return value == nullptr;
}

// Получение количества объектов
template<typename T>
int BinaryTree<T>::size() const
{
    return static_cast<int>(std::ranges::distance(iterate(*this)));
}

// Удаление объектов и поддеревьев
template<typename T>
void BinaryTree<T>::clear()
{
    delete left;
    delete right;
    delete value;
    value = nullptr;
    left = nullptr;
    right = nullptr;
}
