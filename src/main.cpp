#include "DumpTruck.h"
#include <iostream>
#include "Bus.h"
#include "Trolleybus.h"
#include "Interaction.h"
#include "InputError.h"
#include "ContainerError.h"
#include <sstream>

// #define ADD_DEFAULTS
// #define DEMONSTRATE_ERRORS

int main()
{
    std::clog.rdbuf(nullptr);
    std::cerr.rdbuf(std::cout.rdbuf());

#ifdef DEMONSTRATE_ERRORS
    // Ошибка 8: сбой входного потока
    try
    {
        std::istringstream broken;
        broken.setstate(std::ios::badbit);
        input::read_int(broken, 1, 10, "число");
    }
    catch (const InputError& error)
    {
        std::cerr << "Ошибка " << error.get_code() << ": " << error.get_message() << ".\n";
    }

    BinaryTree<Bus> tree;

    // Ошибка 202: добавление пустого указателя
    try
    {
        tree.add(nullptr);
    }
    catch (const ContainerError& error)
    {
        std::cerr << "Ошибка " << error.get_code() << ": " << error.get_message() << ".\n";
    }

    // Ошибка 203: нужного для операции объекта нет в дереве
    try
    {
        Bus bus("Test", 2027, 25, 1);
        tree.find(bus);
    }
    catch (const ContainerError& error)
    {
        std::cerr << "Ошибка " << error.get_code() << ": " << error.get_message() << ".\n";
    }
#else

    try
    {
        BinaryTree<Trolleybus> trolleybuses;
        BinaryTree<Bus> buses;
        BinaryTree<DumpTruck> dump_trucks;

#ifdef ADD_DEFAULTS
        dump_trucks.add(DumpTruck("BelAZ", 2022, 40.0, 25.0));
        dump_trucks.add(DumpTruck("Caterpillar", 2023, 50.0, 30.0));
        buses.add(Bus("FlixBus", 2024, 30, 15));
        buses.add(Bus("Neman", 2025, 45, 7));
        trolleybuses.add(Trolleybus("Gomselmash", 2025, 40, 80.0));
        trolleybuses.add(Trolleybus("Transformer", 2024, 35, 60.5));
#endif

        while (true)
        {
            std::cout << '\n';
            std::cout << "1 - самосвал (DumpTruck)\n";
            std::cout << "2 - автобус (Bus)\n";
            std::cout << "3 - троллейбус (Trolleybus)\n";
            std::cout << "0 - завершить программу\n";
            std::cout << "Класс ";
            int type = input::read_int(std::cin, 0, 3, "класс");
            if (type == 0)
                break;

            try
            {
                switch (type)
                {
                case 1: Interaction(dump_trucks).run(); break;
                case 2: Interaction(buses).run(); break;
                case 3: Interaction(trolleybuses).run(); break;
                default: throw InputError(ErrorCode::ValueOutOfRange, "Неизвестный класс транспорта", "класс");
                }
            }
            catch (const ContainerError& error)
            {
                std::cerr << "Ошибка " << error.get_code() << ": " << error.get_message();
                if (error.get_code() != static_cast<int>(ErrorCode::ObjectNotFound))
                    std::cerr << " (" << error.get_number() << ")";
                std::cerr << ".\n";
            }
        }
    }
    catch (const InputError& error)
    {
        std::cerr << "Ошибка " << error.get_code() << " (" << error.get_field() << "): " << error.get_message() << ".\n";
        if (error.get_code() != static_cast<int>(ErrorCode::EndOfInput))
            return 1;
    }
    catch (const Error& error)
    {
        std::cerr << "Ошибка " << error.get_code() << ": " << error.get_message() << ".\n";
        return 1;
    }
    catch (const std::bad_alloc&)
    {
        std::cerr << "Недостаточно памяти.\n";
        return 1;
    }

#endif

    return 0;
}

/*

*/
