#ifndef STATDATA_H
#define STATDATA_H

#include <stddef.h>

typedef struct StatData {
    long id;
    int count;
    float cost;
    unsigned int primary:1;
    unsigned int mode:3;
} StatData;

typedef struct StatDataArray {
    StatData *data;
    size_t length;
} StatDataArray;

int StoreDump(const char *filepath, const StatData *data, size_t length);
StatDataArray LoadDump(const char *filepath);

StatDataArray JoinDump(const StatData *array1, size_t len1, 
                       const StatData *array2, size_t len2);
void SortDump(StatData *data, size_t length);

void FreeDumpArray(StatDataArray *array);
void PrintStatData(const StatData *data, size_t count);

#endif 
