#pragma once

// Чтение бинарной записи
template<typename T>
void File_bin<T>::read(T& object)
{
    if (read_binary(this->stream, object).fail())
        throw ErrorFile(ErrorCode::FileRead, "Ошибка чтения бинарной записи");
}

// Запись бинарной записи
template<typename T>
void File_bin<T>::write(const T& object)
{
    if (write_binary(this->stream, object).fail())
        throw ErrorFile(ErrorCode::FileWrite, "Ошибка записи бинарной записи");
}
