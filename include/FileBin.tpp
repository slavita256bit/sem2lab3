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

// Чтение поля через сеттер
template<typename T, typename Owner, typename Value>
void FileBin::read_field(T& object, void (Owner::*set)(Value))
{
    Value value{};
    this->read_number(value);
    if (!this->stream.fail())
        (object.*set)(value);
}

// Чтение дерева
template<typename T, typename FirstSetter, typename SecondSetter>
void FileBin::read(BinaryTree<T>& tree, FirstSetter first, SecondSetter second)
{
    int count = 0;
    this->read_number(count);
    if (count < 0)
        this->stream.setstate(std::ios::failbit);

    for (int i = 0; i < count && !this->stream.fail(); i++)
    {
        int length = 0;
        this->read_number(length);
        if (length < 1 || length > MAX_LENGTH)
        {
            this->stream.setstate(std::ios::failbit);
            return;
        }

        String brand(length);
        this->stream.read(brand.begin(), length);
        int year = 0;
        this->read_number(year);
        if (this->stream.fail())
            return;

        T object;
        object.set_brand(brand);
        object.set_year(year);
        this->read_field(object, first);
        this->read_field(object, second);
        if (!this->stream.fail())
            tree.add(object);
    }
}

// Запись дерева
template<typename T, typename FirstGetter, typename SecondGetter>
void FileBin::write(const BinaryTree<T>& tree, FirstGetter first, SecondGetter second)
{
    this->write_number(tree.size());
    for (const T& object : iterate(tree))
    {
        const String& brand = object.get_brand();
        this->write_number(brand.get_length());
        this->stream.write(brand.begin(), brand.get_length());
        this->write_number(object.get_year());
        this->write_number((object.*first)());
        this->write_number((object.*second)());

        if (this->stream.fail())
            return;
    }
}
