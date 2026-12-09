#pragma once
#include <functional>
#include <utility>

class Vehicle;

class Filter
{
private:
    const char* name;                                                                               // Название фильтра
    std::function<bool(const Vehicle&)> predicate;                                                   // Условие отбора

public:
    Filter(const char* name, std::function<bool(const Vehicle&)> predicate)
        : name(name), predicate(std::move(predicate)) {}

    const char* get_name() const;                                                                   // Получение названия
    bool operator()(const Vehicle& object) const;                                                   // Проверка объекта
};
