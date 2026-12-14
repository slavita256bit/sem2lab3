#pragma once
#include <fstream>
#include "Vehicle.h"

#define MAX_SEATS 200
#define PASSENGER_VEHICLE_TABLE_FORMAT "{:<5}  "

class PassengerVehicle : public Vehicle
{
private:
    int seats = 0;  // Количество мест

protected:
    void read_fields(std::istream& stream);                                                          // Ввод полей с подсказками

public:
    PassengerVehicle() : PassengerVehicle("NoBrand", 2020, 1) {}
    PassengerVehicle(const String& brand, int year, int seats)
        : Vehicle(brand, year), seats(seats)
    {
        this->set_seats(this->seats);
        std::cout << "+ PassengerVehicle [" << this->get_brand() << "]" << '\n';
    }

    PassengerVehicle(const PassengerVehicle& other) : PassengerVehicle(other.get_brand(), other.get_year(), other.get_seats()) {}

    ~PassengerVehicle() override
    {
        std::cout << "- PassengerVehicle [" << this->get_brand() << "]" << '\n';
    }

    int get_seats() const;                                                      // Получение числа мест
    void set_seats(int value);                                                  // Изменение числа мест

    void change_field(VehicleField field) override;                             // Изменение выбранного поля
    PassengerVehicle& print_read_info(std::istream& stream) override = 0;       // Ввод объекта с подсказкой
    void print_header(std::ostream& stream) const override;                     // Вывод шапки таблицы
    void print_row(std::ostream& stream) const override;                                             // Вывод полей таблицы

    bool operator==(const PassengerVehicle& other) const;                       // Равенство всех полей
    bool operator!=(const PassengerVehicle& other) const;                       // Неравенство полей

    friend std::fstream& operator>>(std::fstream& stream, PassengerVehicle& object);
    friend std::fstream& operator<<(std::fstream& stream, const PassengerVehicle& object);
    friend std::istream& operator>>(std::istream& stream, PassengerVehicle& object);
    friend std::ostream& operator<<(std::ostream& stream, const PassengerVehicle& object);
};
