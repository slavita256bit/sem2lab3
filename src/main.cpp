#include "Interaction.h"
#include "DumpTruck.h"
#include "Bus.h"
#include "Trolleybus.h"

int main()
{
    // demonstrate_errors();

    BinaryTree<DumpTruck> dump_trucks;
    BinaryTree<Bus> buses;
    BinaryTree<Trolleybus> trolleybuses;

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
