#include "DumpTruck.h"
#include "Bus.h"
#include "Trolleybus.h"
#include "Interaction.h"
#include "Fleet.h"
#include "ErrorFile.h"
#include <sstream>

#define TEXT_FILE_PATH "transport.txt"
#define BINARY_FILE_PATH "transport.bin"
// #define DEMONSTRATE_ERRORS

int main()
{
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
#else
    Fleet fleet;

    try
    {
        while (true)
        {
            std::cout << "0 - ввод с клавиатуры\n";
            std::cout << "1 - загрузить текстовый файл\n";
            std::cout << "2 - загрузить бинарный файл\n";
            int source = input::read_int(std::cin, 0, 2, "источник");
            if (source == 0)
                break;

            auto format = static_cast<FileFormat>(source);
            try
            {
                String path = input::read_path(std::cin, format == FileFormat::Text ? TEXT_FILE_PATH : BINARY_FILE_PATH);
                fleet.load(format, path);
                break;
            }
            catch (const ErrorFile& error)
            {
                std::cout << "Ошибка " << error.get_code() << ": " << error.get_message() << ".\n";
            }
        }

        while (true)
        {
            std::cout << '\n';
            std::cout << "1 - выбрать таблицу класса\n";
            std::cout << "2 - добавить объект\n";
            std::cout << "3 - изменить объект\n";
            std::cout << "4 - удалить объект\n";
            std::cout << "0 - завершить программу\n";
            std::cout << "Действие ";
            int action = input::read_int(std::cin, 0, 4, "действие");
            if (action == 0)
            {
                std::cout << "0 - выйти без сохранения\n";
                std::cout << "1 - сохранить в текстовый файл\n";
                std::cout << "2 - сохранить в бинарный файл\n";
                std::cout << "3 - вернуться в меню\n";
                int target = input::read_int(std::cin, 0, 3, "сохранение");
                if (target == 0)
                    break;
                if (target == 3)
                    continue;

                auto format = static_cast<FileFormat>(target);
                try
                {
                    String path = input::read_path(std::cin, format == FileFormat::Text ? TEXT_FILE_PATH : BINARY_FILE_PATH);
                    fleet.save(format, path);
                    break;
                }
                catch (const ErrorFile& error)
                {
                    std::cout << "Ошибка " << error.get_code() << ": " << error.get_message() << ".\n";
                }
                continue;
            }

            std::cout << '\n';
            std::cout << "1 - самосвал (DumpTruck)\n";
            std::cout << "2 - автобус (Bus)\n";
            std::cout << "3 - троллейбус (Trolleybus)\n";
            std::cout << "Класс ";
            int type = input::read_int(std::cin, 1, 3, "класс");

            try
            {
                switch (type)
                {
                case 1: Interaction(fleet.get_dump_trucks()).run(action); break;
                case 2: Interaction(fleet.get_buses()).run(action); break;
                case 3: Interaction(fleet.get_trolleybuses()).run(action); break;
                default: throw InputError(ErrorCode::ValueOutOfRange, "Неизвестный класс транспорта", "класс");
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
    catch (const Error& error)
    {
        std::cout << "Ошибка " << error.get_code() << ": " << error.get_message() << ".\n";
        return 1;
    }
    catch (const std::bad_alloc&)
    {
        std::cout << "Недостаточно памяти.\n";
        return 1;
    }

#endif

    return 0;
}

/*
1
1
2
2
NewBus
2020
30
10
3
2
0
2
2019
4
2
0
1
1
1
2
1
3
0
*/
