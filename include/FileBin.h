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


public:
    FileBin(const String& path, std::ios::openmode mode) : File(path, mode | std::ios::binary) {}

    template<typename T>
    void read(BinaryTree<T>& tree);

    template<typename T>
    void write(const BinaryTree<T>& tree);
};

#include "FileBin.tpp"
