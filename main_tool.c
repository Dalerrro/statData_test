#include "statdata.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input_file1> <input_file2> <output_file>\n", argv[0]);
        return 1;
    }

    const char *input1 = argv[1];
    const char *input2 = argv[2];
    const char *output = argv[3];

    StatDataArray array1 = LoadDump(input1);
    if (!array1.data && array1.length != 0) {
        fprintf(stderr, "Failed to load file: %s\n", input1);
        return 1;
    }

    StatDataArray array2 = LoadDump(input2);
    if (!array2.data && array2.length != 0) {
        fprintf(stderr, "Failed to load file: %s\n", input2);
        FreeDumpArray(&array1);
        return 1;
    }

    StatDataArray joined = JoinDump(array1.data, array1.length, 
                                    array2.data, array2.length);
    FreeDumpArray(&array1);
    FreeDumpArray(&array2);

    if (!joined.data && joined.length != 0) {
        fprintf(stderr, "Failed to join arrays\n");
        return 1;
    }

    SortDump(joined.data, joined.length);

    printf("\nFirst 10 records after merge and sort:\n\n");
    PrintStatData(joined.data, joined.length);
    printf("\n");

    int ret = StoreDump(output, joined.data, joined.length);
    if (ret != 0) {
        fprintf(stderr, "Failed to save output file: %s\n", output);
        FreeDumpArray(&joined);
        return 1;
    }

    FreeDumpArray(&joined);
    return 0;
}
