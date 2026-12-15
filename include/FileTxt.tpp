#pragma once
#include <limits>

// Чтение дерева
template<typename T>
void FileTxt::read(BinaryTree<T>& tree)
{
    T object;
    while (static_cast<std::istream&>(this->stream) >> object)
    {
        tree.add(object);
        this->stream.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Запись дерева
template<typename T>
void FileTxt::write(const BinaryTree<T>& tree)
{
    for (const T& object : iterate(tree))
        static_cast<std::ostream&>(this->stream) << object << '\n';
}
