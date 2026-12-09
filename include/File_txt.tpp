#pragma once

// Чтение текстовой записи
template<typename T>
void File_txt<T>::read(T& object)
{
    if (!(this->stream >> object))
        throw ErrorFile(ErrorCode::FileRead, "Ошибка чтения текстовой записи");
}

// Запись текстовой строки
template<typename T>
void File_txt<T>::write(const T& object)
{
    if (!(this->stream << object << '\n'))
        throw ErrorFile(ErrorCode::FileWrite, "Ошибка записи текстовой строки");
}

// Проверка конца текстового файла
template<typename T>
void File_txt<T>::finish_read()
{
    if (!this->stream.eof())
        this->stream >> std::ws;
    File::finish_read();
}
