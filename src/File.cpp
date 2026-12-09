#include "File.h"

// Проверка конца файла
void File::finish_read()
{
    if (this->stream.peek() != std::char_traits<char>::eof() || this->stream.bad())
        throw ErrorFile(ErrorCode::FileRead, "Лишние данные или ошибка чтения");
}

// Завершение записи
void File::finish_write()
{
    this->stream.close();
    if (this->stream.fail())
        throw ErrorFile(ErrorCode::FileWrite, "Не удалось записать файл");
}
