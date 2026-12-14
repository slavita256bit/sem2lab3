#pragma once
#include "File.h"
#include "BinaryTree.h"
#include "String.h"

class FileBin : public File
{
private:
    template<typename T>
    void read_number(T& value);

    template<typename T>
    void write_number(T value);

    template<typename T, typename Owner, typename Value>
    void read_field(T& object, void (Owner::*set)(Value));

public:
    FileBin(const String& path, std::ios::openmode mode) : File(path, mode | std::ios::binary) {}

    template<typename T, typename FirstSetter, typename SecondSetter>
    void read(BinaryTree<T>& tree, FirstSetter first, SecondSetter second);

    template<typename T, typename FirstGetter, typename SecondGetter>
    void write(const BinaryTree<T>& tree, FirstGetter first, SecondGetter second);
};

#include "FileBin.tpp"
