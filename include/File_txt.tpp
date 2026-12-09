#pragma once

// Чтение текстовой записи
template<typename T>
void File_txt<T>::read(T& object)
{
    this->stream >> object;
    if (this->stream.fail())
        throw ErrorFile(ErrorCode::FileRead, "Ошибка чтения текстовой записи");
}

// Запись текстовой строки
template<typename T>
void File_txt<T>::write(const T& object)
{
    this->stream << object << '\n';
    if (this->stream.fail())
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
