#include "Interaction.h"
#include "Fleet.h"

// #define DEMONSTRATE_ERRORS

int main()
{
#ifdef DEMONSTRATE_ERRORS
    demonstrate_errors();
    return 0;
#else
    Fleet fleet;
    return run_menu(fleet);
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
