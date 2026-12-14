#pragma once

// Чтение числового значения
template<typename T>
void FileBin::read_number(T& value)
{
    this->stream.read(reinterpret_cast<char*>(&value), sizeof(value));
}

// Запись числового значения
template<typename T>
void FileBin::write_number(T value)
{
    this->stream.write(reinterpret_cast<const char*>(&value), sizeof(value));
}

// Чтение дерева
template<typename T>
void FileBin::read(BinaryTree<T>& tree)
{
    int count = 0;
    this->read_number(count);

    for (int i = 0; i < count && !this->stream.fail(); i++)
    {
        T object;
        this->stream >> object;
        if (!this->stream.fail())
            tree.add(object);
    }
}

// Запись дерева
template<typename T>
void FileBin::write(const BinaryTree<T>& tree)
{
    this->write_number(tree.size());
    for (const T& object : iterate(tree))
        this->stream << object;
}
