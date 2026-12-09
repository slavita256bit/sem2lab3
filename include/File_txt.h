#pragma once
#include "File.h"

template<typename T>
class File_txt : public File
{
public:
    File_txt(const String& path, std::ios::openmode mode) : File(path, mode) {}

    void read(T& object);                                                                            // Чтение текстовой записи
    void write(const T& object);                                                                     // Запись текстовой строки
    void finish_read();                                                                              // Проверка конца текстового файла
};

#include "File_txt.tpp"
