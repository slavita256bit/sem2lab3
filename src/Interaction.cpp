#include "Interaction.h"
#include <sstream>
#include "FileTxt.h"
#include "FileBin.h"
#include "DumpTruck.h"
#include "Bus.h"
#include "Trolleybus.h"
#include "ErrorFile.h"

#define TEXT_FILE_PATH "transport.txt"
#define BINARY_FILE_PATH "transport.bin"

// Выбор источника данных
static void select_source(BinaryTree<DumpTruck>& dump_trucks, BinaryTree<Bus>& buses, BinaryTree<Trolleybus>& trolleybuses)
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
        String path = input::read_path(std::cin, text ? TEXT_FILE_PATH : BINARY_FILE_PATH);
        try
        {
            BinaryTree<DumpTruck> loaded_dump_trucks;
            BinaryTree<Bus> loaded_buses;
            BinaryTree<Trolleybus> loaded_trolleybuses;

            if (text)
            {
                FileTxt file(path, std::ios::in);
                file.read(loaded_dump_trucks);
                file.read(loaded_buses);
                file.read(loaded_trolleybuses);
            }
            else
            {
                FileBin file(path, std::ios::in);
                file.read(loaded_dump_trucks, &CargoVehicle::set_payload, &DumpTruck::set_body_volume);
                file.read(loaded_buses, &PassengerVehicle::set_seats, &Bus::set_route);
                file.read(loaded_trolleybuses, &PassengerVehicle::set_seats, &Trolleybus::set_battery_capacity);
            }
            dump_trucks.swap(loaded_dump_trucks);
            buses.swap(loaded_buses);
            trolleybuses.swap(loaded_trolleybuses);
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
static bool confirm_exit(BinaryTree<DumpTruck>& dump_trucks, BinaryTree<Bus>& buses, BinaryTree<Trolleybus>& trolleybuses)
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
        String path = input::read_path(std::cin, text ? TEXT_FILE_PATH : BINARY_FILE_PATH);
        if (text)
        {
            FileTxt file(path, std::ios::out);
            file.write(dump_trucks);
            file.write(buses);
            file.write(trolleybuses);
        }
        else
        {
            FileBin file(path, std::ios::out);
            file.write(dump_trucks, &CargoVehicle::get_payload, &DumpTruck::get_body_volume);
            file.write(buses, &PassengerVehicle::get_seats, &Bus::get_route);
            file.write(trolleybuses, &PassengerVehicle::get_seats, &Trolleybus::get_battery_capacity);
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

// Выбор класса и запуск его меню
int run_menu(BinaryTree<DumpTruck>& dump_trucks, BinaryTree<Bus>& buses, BinaryTree<Trolleybus>& trolleybuses)
{
    try
    {
        select_source(dump_trucks, buses, trolleybuses);

        while (true)
        {
            std::cout << '\n';
            std::cout << "1 - самосвал (DumpTruck)\n";
            std::cout << "2 - автобус (Bus)\n";
            std::cout << "3 - троллейбус (Trolleybus)\n";
            std::cout << "0 - завершить программу\n";
            std::cout << "Класс ";
            int type = input::read_int(std::cin, 0, 3, "класс");

            try
            {
                switch (type)
                {
                case 0: if (confirm_exit(dump_trucks, buses, trolleybuses)) return 0; break;
                case 1: Interaction(dump_trucks).run(); break;
                case 2: Interaction(buses).run(); break;
                case 3: Interaction(trolleybuses).run(); break;
                default: break;
                }
            }
            catch (const ContainerError& error)
            {
                std::cout << "Ошибка " << error.get_code() << ": " << error.get_message();
                if (error.get_code() != static_cast<int>(ErrorCode::ObjectNotFound))
                    std::cout << " (" << error.get_number() << ")";
                std::cout << ".\n";
            }
        }
    }
    catch (const InputError& error)
    {
        std::cout << "Ошибка " << error.get_code() << " (" << error.get_field() << "): " << error.get_message() << ".\n";
        if (error.get_code() != static_cast<int>(ErrorCode::EndOfInput))
            return 1;
    }

    return 0;
}
