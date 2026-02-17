#include "statdata.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct HashNode {
    long id;
    int count;
    float cost;
    unsigned int primary:1;
    unsigned int mode:3;
    struct HashNode *next;
} HashNode;

#define HASH_TABLE_SIZE 65536

static inline size_t hash_func(long id) {
    return (size_t)(id & (HASH_TABLE_SIZE - 1));
}

static void free_hash_table(HashNode **hash_table) {
    if (!hash_table) return;

    for (size_t i = 0; i < HASH_TABLE_SIZE; i++) {
        HashNode *node = hash_table[i];
        while (node) {
            HashNode *next = node->next;
            free(node);
            node = next;
        }
    }
    free(hash_table);
}

StatDataArray JoinDump(const StatData *array1, size_t len1,
                       const StatData *array2, size_t len2) {
    StatDataArray result = {NULL, 0};
    HashNode **hash_table = NULL;
    StatData *data = NULL;
    size_t unique_count = 0;

    if (!array1 && !array2) {
        goto cleanup;
    }


    hash_table = calloc(HASH_TABLE_SIZE, sizeof(HashNode*));
    if (!hash_table) {
        fprintf(stderr, "JoinDump: failed to allocate hash table\n");
        goto cleanup;
    }

    void process_record(const StatData *rec) {
        size_t idx = hash_func(rec->id);
        HashNode *node = hash_table[idx];


        while (node) {
            if (node->id == rec->id) {
                node->count += rec->count;
                node->cost += rec->cost;
                node->primary = node->primary & rec->primary; 
                if (rec->mode > node->mode) {
                    node->mode = rec->mode;
                }
                return;
            }
            node = node->next;
        }

        HashNode *new_node = malloc(sizeof(HashNode));
        if (!new_node) {
            fprintf(stderr, "JoinDump: failed to allocate node\n");
            return;
        }

        new_node->id = rec->id;
        new_node->count = rec->count;
        new_node->cost = rec->cost;
        new_node->primary = rec->primary;
        new_node->mode = rec->mode;
        new_node->next = hash_table[idx];
        hash_table[idx] = new_node;
        unique_count++;
    }

    for (size_t i = 0; i < len1; i++) {
        process_record(&array1[i]);
    }
    for (size_t i = 0; i < len2; i++) {
        process_record(&array2[i]);
    }

    if (unique_count == 0) {
        goto cleanup;
    }

    /* Собираем результат из хеш-таблицы в плоский массив */
    data = malloc(unique_count * sizeof(StatData));
    if (!data) {
        fprintf(stderr, "JoinDump: failed to allocate result array\n");
        goto cleanup;
    }

    size_t out_idx = 0;
    for (size_t i = 0; i < HASH_TABLE_SIZE; i++) {
        HashNode *node = hash_table[i];
        while (node) {
            data[out_idx].id      = node->id;
            data[out_idx].count   = node->count;
            data[out_idx].cost    = node->cost;
            data[out_idx].primary = node->primary;
            data[out_idx].mode    = node->mode;
            out_idx++;
            node = node->next;
        }
    }

    result.data   = data;
    result.length = unique_count;
    data = NULL;  

cleanup:
    free_hash_table(hash_table);
    if (data) free(data);
    return result;
}

static int compare_by_cost(const void *a, const void *b) {
    const StatData *sa = (const StatData *)a;
    const StatData *sb = (const StatData *)b;

    if (sa->cost < sb->cost) return -1;
    if (sa->cost > sb->cost) return 1;
    return 0;
}

void SortDump(StatData *data, size_t length) {
    if (!data || length == 0) {
        return;
    }

    qsort(data, length, sizeof(StatData), compare_by_cost);
}


void PrintStatData(const StatData *data, size_t count) {
    if (!data || count == 0) {
        return;
    }

    printf("%-16s %-12s %-15s %-8s %-8s\n",
           "ID (hex)", "COUNT", "COST", "PRIMARY", "MODE (bin)");
    printf("%-16s %-12s %-15s %-8s %-8s\n",
           "----------------", "------------", "---------------", "--------", "--------");

    for (size_t i = 0; i < count && i < 10; i++) {

        char id_hex[17];
        snprintf(id_hex, sizeof(id_hex), "%lx", data[i].id);


        char cost_str[16];
        snprintf(cost_str, sizeof(cost_str), "%.3e", data[i].cost);

        const char *primary_str = data[i].primary ? "y" : "n";

        char mode_bin[4];
        mode_bin[0] = (data[i].mode & 4) ? '1' : '0';
        mode_bin[1] = (data[i].mode & 2) ? '1' : '0';
        mode_bin[2] = (data[i].mode & 1) ? '1' : '0';
        mode_bin[3] = '\0';

        printf("%-16s %-12d %-15s %-8s %-8s\n",
               id_hex, data[i].count, cost_str, primary_str, mode_bin);
    }
}