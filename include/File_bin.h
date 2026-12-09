#pragma once
#include "File.h"

template<typename T>
class File_bin : public File
{
public:
    File_bin(const String& path, std::ios::openmode mode) : File(path, mode | std::ios::binary) {}

    void read(T& object);                                                                            // Чтение бинарной записи
    void write(const T& object);                                                                     // Запись бинарной записи
};

#include "File_bin.tpp"
