#include "Interaction.h"
#include "DumpTruck.h"
#include "Bus.h"
#include "Trolleybus.h"

// #define DEMONSTRATE_ERRORS

int main()
{
#ifdef DEMONSTRATE_ERRORS
    demonstrate_errors();
    return 0;
#else
    BinaryTree<DumpTruck> dump_trucks;
    BinaryTree<Bus> buses;
    BinaryTree<Trolleybus> trolleybuses;
    return run_menu(dump_trucks, buses, trolleybuses);
#endif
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
