#pragma once
#include "File.h"
#include "BinaryTree.h"

class FileTxt : public File
{
public:
    FileTxt(const String& path, std::ios::openmode mode) : File(path, mode) {}

    template<typename T>
    void read(BinaryTree<T>& tree);                                                                            // Чтение текстовой записи
    template<typename T>
    void write(const BinaryTree<T>& tree);                                                                     // Запись текстовой строки
};

#include "FileTxt.tpp"
