#include "Interaction.h"
#include <sstream>
#include "Fleet.h"
#include "ErrorFile.h"

#define TEXT_FILE_PATH "transport.txt"
#define BINARY_FILE_PATH "transport.bin"

// Выбор источника данных
static void select_source(Fleet& fleet)
{
    while (true)
    {
        std::cout << "0 - ввод с клавиатуры\n";
        std::cout << "1 - загрузить текстовый файл\n";
        std::cout << "2 - загрузить бинарный файл\n";
        int source = input::read_int(std::cin, 0, 2, "источник");
        if (source == 0)
            return;

        auto format = static_cast<FileFormat>(source);
        try
        {
            String path = input::read_path(std::cin, format == FileFormat::Text ? TEXT_FILE_PATH : BINARY_FILE_PATH);
            fleet.load(format, path);
            return;
        }
        catch (const ErrorFile& error)
        {
            std::cout << "Ошибка " << error.get_code() << ": " << error.get_message() << ".\n";
        }
    }
}

// Выбор сохранения при выходе
static bool confirm_exit(const Fleet& fleet)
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

    auto format = static_cast<FileFormat>(target);
    try
    {
        String path = input::read_path(std::cin, format == FileFormat::Text ? TEXT_FILE_PATH : BINARY_FILE_PATH);
        fleet.save(format, path);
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
int run_menu(Fleet& fleet)
{
    try
    {
        select_source(fleet);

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
                case 0: if (confirm_exit(fleet)) return 0; break;
                case 1: Interaction(fleet.get_dump_trucks()).run(); break;
                case 2: Interaction(fleet.get_buses()).run(); break;
                case 3: Interaction(fleet.get_trolleybuses()).run(); break;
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

    return 0;
}
