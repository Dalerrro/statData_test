#include "statdata.h"
#include <stdio.h>

int main() {

    StatData demo_a[] = {
        {.id = 1000, .count = 100, .cost = 150.5, .primary = 1, .mode = 5},
        {.id = 2000, .count = 50, .cost = 75.3, .primary = 0, .mode = 2},
        {.id = 3000, .count = 200, .cost = 20.1, .primary = 1, .mode = 7}
    };
    
    StatData demo_b[] = {
        {.id = 2000, .count = 25, .cost = 10.2, .primary = 1, .mode = 3},
        {.id = 4000, .count = 300, .cost = 5.5, .primary = 0, .mode = 1},
        {.id = 1000, .count = 50, .cost = 25.5, .primary = 0, .mode = 3}
    };
    
    StoreDump("demo_a.dat", demo_a, 3);
    StoreDump("demo_b.dat", demo_b, 3);
    
    printf("\n  ./statdata_tool demo_a.dat demo_b.dat result.dat\n");
    
    return 0;
}
