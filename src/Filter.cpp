#include "Filter.h"

// Получение названия
const char* Filter::get_name() const
{
    return this->name;
}

// Проверка объекта
bool Filter::operator()(const Vehicle& object) const
{
    return this->predicate(object);
}
