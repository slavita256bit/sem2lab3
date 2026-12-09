#pragma once
#include "ErrorFile.h"
#include "String.h"
#include <fstream>

class File
{
protected:
    std::fstream stream;                                                                            // Файловый поток

    File(const String& path, std::ios::openmode mode) : stream(path.begin(), mode)
    {
        if (this->stream.fail())
            throw ErrorFile(ErrorCode::FileOpen, "Не удалось открыть файл");
    }

public:
    void finish_read();                                                                             // Проверка конца файла
    void finish_write();                                                                            // Завершение записи
};
