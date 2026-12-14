#pragma once

// Чтение дерева
template<typename T>
void FileTxt::read(BinaryTree<T>& tree)
{
    int count = 0;
    this->stream >> count;
    if (count < 0)
        this->stream.setstate(std::ios::failbit);

    for (int i = 0; i < count && !this->stream.fail(); i++)
    {
        T object;
        static_cast<std::istream&>(this->stream) >> object;
        if (!this->stream.fail())
            tree.add(object);
    }
}

// Запись дерева
template<typename T>
void FileTxt::write(const BinaryTree<T>& tree)
{
    this->stream << tree.size() << '\n';
    for (const T& object : iterate(tree))
    {
        static_cast<std::ostream&>(this->stream) << object << '\n';
        if (this->stream.fail())
            return;
    }
}
