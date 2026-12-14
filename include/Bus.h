#pragma once
#include <fstream>
#include "PassengerVehicle.h"

#define MAX_ROUTE 10000
#define BUS_TABLE_FORMAT "{:<7}  "

class Bus : virtual public PassengerVehicle
{
private:
    int route = 0;    // Номер маршрута

public:
    Bus() : Bus("NoBrand", 2020, 1, 1) {}
    Bus(const String& brand, int year, int seats, int route)
        : PassengerVehicle(brand, year, seats), route(route)
    {
        this->set_route(this->route);
        std::cout << "+ Bus [" << this->get_brand() << "]" << '\n';
    }

    Bus(const Bus& other) : Bus(other.get_brand(), other.get_year(), other.get_seats(), other.get_route()) {}

    ~Bus() override
    {
        std::cout << "- Bus [" << this->get_brand() << "]" << '\n';
    }

    int get_route() const;                                          // Получение номера маршрута
    void set_route(int value);                                      // Изменение номера маршрута

    void change_field(VehicleField field) override;                 // Изменение выбранного поля
    Bus& print_read_info(std::istream& stream) override;            // Ввод объекта с подсказкой
    void print_header(std::ostream& stream) const override;         // Вывод шапки таблицы
    void print_row(std::ostream& stream) const override;                                             // Вывод полей таблицы

    bool operator<(const Bus& other) const;
    bool operator>(const Bus& other) const;
    bool operator<=(const Bus& other) const;
    bool operator>=(const Bus& other) const;
    bool operator==(const Bus& other) const;
    bool operator!=(const Bus& other) const;

    friend std::fstream& operator>>(std::fstream& stream, Bus& object);
    friend std::fstream& operator<<(std::fstream& stream, const Bus& object);
    friend std::istream& operator>>(std::istream& stream, Bus& object);
    friend std::ostream& operator<<(std::ostream& stream, const Bus& object);
};
