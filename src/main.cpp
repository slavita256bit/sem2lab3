#include "DumpTruck.h"
#include "Bus.h"
#include "Trolleybus.h"
#include "Interaction.h"
#include <iostream>

// #define ADD_DEFAULTS

int main()
{
    std::clog.rdbuf(nullptr);
    std::cerr.rdbuf(std::cout.rdbuf());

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

    while (!std::cin.fail())
    {
        std::cout << '\n';
        std::cout << "1 - самосвал (DumpTruck)\n";
        std::cout << "2 - автобус (Bus)\n";
        std::cout << "3 - троллейбус (Trolleybus)\n";
        std::cout << "0 - завершить программу\n";
        std::cout << "Класс: ";
        int type = 0;
        std::cin >> type;
        if (std::cin.fail())
            break;

        switch (type)
        {
        case 0: return 0;
        case 1: Interaction(dump_trucks).run(); break;
        case 2: Interaction(buses).run(); break;
        case 3: Interaction(trolleybuses).run(); break;
        default: std::cout << "Неверный класс\n"; break;
        }
    }

    return 0;
}
