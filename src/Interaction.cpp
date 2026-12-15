#include "Interaction.h"
// #include <sstream>
#include <utility>
#include "FileTxt.h"
#include "FileBin.h"
#include "DumpTruck.h"
#include "Bus.h"
#include "Trolleybus.h"
#include "ErrorFile.h"

#define DUMP_TRUCK_FILE_PATH "dump_trucks.txt"
#define BUS_FILE_PATH "buses.txt"
#define TROLLEYBUS_FILE_PATH "trolleybuses.txt"
#define BINARY_FILE_PATH "transport.bin"

// Выбор источника данных
void select_source(BinaryTree<DumpTruck>& dump_trucks, BinaryTree<Bus>& buses, BinaryTree<Trolleybus>& trolleybuses)
{
    while (true)
    {
        std::cout << "0 - ввод с клавиатуры\n";
        std::cout << "1 - загрузить текстовый файл\n";
        std::cout << "2 - загрузить бинарный файл\n";
        int source = input::read_int(std::cin, 0, 2, "источник");
        if (source == 0)
            return;

        bool text = source == 1;
        try
        {
            BinaryTree<DumpTruck> loaded_dump_trucks;
            BinaryTree<Bus> loaded_buses;
            BinaryTree<Trolleybus> loaded_trolleybuses;

            if (text)
            {
                std::cout << "Самосвалы. ";
                String dump_truck_path = input::read_path(std::cin, DUMP_TRUCK_FILE_PATH);
                std::cout << "Автобусы. ";
                String bus_path = input::read_path(std::cin, BUS_FILE_PATH);
                std::cout << "Троллейбусы. ";
                String trolleybus_path = input::read_path(std::cin, TROLLEYBUS_FILE_PATH);
                FileTxt dump_truck_file(dump_truck_path, std::ios::in);
                FileTxt bus_file(bus_path, std::ios::in);
                FileTxt trolleybus_file(trolleybus_path, std::ios::in);
                dump_truck_file.read(loaded_dump_trucks);
                bus_file.read(loaded_buses);
                trolleybus_file.read(loaded_trolleybuses);
            }
            else
            {
                String path = input::read_path(std::cin, BINARY_FILE_PATH);
                FileBin file(path, std::ios::in);
                file.read(loaded_dump_trucks);
                file.read(loaded_buses);
                file.read(loaded_trolleybuses);
            }
            dump_trucks = std::move(loaded_dump_trucks);
            buses = std::move(loaded_buses);
            trolleybuses = std::move(loaded_trolleybuses);
            return;
        }
        catch (const InputError&)
        {
            std::cout << "В файле недопустимое поле объекта.\n";
        }
        catch (const ErrorFile& error)
        {
            std::cout << "Ошибка " << error.get_code() << ": " << error.get_message() << ".\n";
        }
    }
}

// Выбор сохранения при выходе
bool confirm_exit(BinaryTree<DumpTruck>& dump_trucks, BinaryTree<Bus>& buses, BinaryTree<Trolleybus>& trolleybuses)
{
    std::cout << "0 - выйти без сохранения\n";
    std::cout << "1 - сохранить в текстовый файл\n";
    std::cout << "2 - сохранить в бинарный файл\n";
    std::cout << "3 - вернуться в меню\n";
    int target = input::read_int(std::cin, 0, 3, "сохранение");
    if (target == 0)
        return true;
    if (target == 3)
        return false;

    bool text = target == 1;
    try
    {
        if (text)
        {
            std::cout << "Самосвалы. ";
            String dump_truck_path = input::read_path(std::cin, DUMP_TRUCK_FILE_PATH);
            std::cout << "Автобусы. ";
            String bus_path = input::read_path(std::cin, BUS_FILE_PATH);
            std::cout << "Троллейбусы. ";
            String trolleybus_path = input::read_path(std::cin, TROLLEYBUS_FILE_PATH);
            FileTxt dump_truck_file(dump_truck_path, std::ios::out);
            FileTxt bus_file(bus_path, std::ios::out);
            FileTxt trolleybus_file(trolleybus_path, std::ios::out);
            dump_truck_file.write(dump_trucks);
            bus_file.write(buses);
            trolleybus_file.write(trolleybuses);
        }
        else
        {
            String path = input::read_path(std::cin, BINARY_FILE_PATH);
            FileBin file(path, std::ios::out);
            file.write(dump_trucks);
            file.write(buses);
            file.write(trolleybuses);
        }
        return true;
    }
    catch (const ErrorFile& error)
    {
        std::cout << "Ошибка " << error.get_code() << ": " << error.get_message() << ".\n";
        return false;
    }
}

// Демонстрация ошибок, которые нельзя вызвать через меню
/*
void demonstrate_errors()
{
    // Ошибка 8: сбой входного потока
    try
    {
        std::istringstream broken;
        broken.setstate(std::ios::badbit);
        input::read_int(broken, 1, 10, "число");
    }
    catch (const InputError& error)
    {
        std::cout << "Ошибка " << error.get_code() << ": " << error.get_message() << ".\n";
    }

    BinaryTree<Bus> tree;

    // Ошибка 202: добавление пустого указателя
    try
    {
        tree.add(nullptr);
    }
    catch (const ContainerError& error)
    {
        std::cout << "Ошибка " << error.get_code() << ": " << error.get_message() << ".\n";
    }

    // Ошибка 203: нужного для операции объекта нет в дереве
    try
    {
        Bus bus("Test", 2027, 25, 1);
        tree.find(bus);
    }
    catch (const ContainerError& error)
    {
        std::cout << "Ошибка " << error.get_code() << ": " << error.get_message() << ".\n";
    }
}
*/
