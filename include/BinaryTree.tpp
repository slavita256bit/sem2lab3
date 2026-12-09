#ifndef SEM2LAB3_BINARY_TREE_TPP
#define SEM2LAB3_BINARY_TREE_TPP
#include "BinaryTree.h"
#include <format>
#include <utility>

// Добавление с передачей владения
template<typename T>
void BinaryTree<T>::add(T* object)
{
    if (!object)
        return;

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

// Поменять два поддерева местами
template<typename T>
void BinaryTree<T>::swap(BinaryTree& other) noexcept
{
    std::swap(value, other.value);
    std::swap(left, other.left);
    std::swap(right, other.right);
}

// Поиск объекта по номеру строки
template<typename T>
const T* BinaryTree<T>::find_by_index(int& number) const
{
    if (empty())
        return nullptr;

    if (left)
        if (const T* object = left->find_by_index(number))
            return object;

    if (number-- == 0)
        return value;

    return right ? right->find_by_index(number) : nullptr;
}

// Копирование объекта по номеру строки
template<typename T>
T BinaryTree<T>::operator[](int number)
{
    return *find_by_index(number);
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

    return nullptr;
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

// Рекурсивный вывод строк по порядку ключа
template<typename T>
template<typename Predicate>
void BinaryTree<T>::print_rows(std::ostream& stream, int& number, const Predicate& matches, bool& header_printed) const
{
    if (empty())
        return;

    if (left)
        left->print_rows(stream, number, matches, header_printed);

    if (matches(static_cast<const T&>(*value)))
    {
        if (!header_printed)
        {
            print_header(stream);
            header_printed = true;
        }
        stream << std::format("{:<3}  ", number) << *value << '\n';
    }
    number++;

    if (right)
        right->print_rows(stream, number, matches, header_printed);
}

// Вывод результатов поиска
template<typename T>
template<typename Predicate>
void BinaryTree<T>::print_filtered(std::ostream& stream, const Predicate& matches) const
{
    int number = 0;
    bool header_printed = false;
    print_rows(stream, number, matches, header_printed);
    if (!header_printed)
        stream << "Совпадений нет.\n";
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

    int number = 0;
    bool header_printed = true;
    tree.print_rows(stream, number, [](const T&) { return true; }, header_printed);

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
    if (empty())
        return 0;

    return 1 + (left ? left->size() : 0) + (right ? right->size() : 0);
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

#endif
