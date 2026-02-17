#include "statdata.h"
#include <stdio.h>

int main() {
    StatDataArray result = LoadDump("result.dat");
    
    printf("Result file contains %zu records:\n\n", result.length);
    printf("%-8s %-8s %-12s %-8s %-8s\n", "ID", "COUNT", "COST", "PRIMARY", "MODE");
    printf("------------------------------------------------------------\n");
    
    for (size_t i = 0; i < result.length; i++) {
        printf("%-8ld %-8d %-12.2f %-8u %-8u\n",
               result.data[i].id,
               result.data[i].count,
               result.data[i].cost,
               result.data[i].primary,
               result.data[i].mode);
    }
    
    FreeDumpArray(&result);
    return 0;
}
