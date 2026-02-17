#include "statdata.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

int StoreDump(const char *filepath, const StatData *data, size_t length) {
    int ret = -1;  
    int fd = -1;  
    
    if (!filepath || !data) {
        fprintf(stderr, "StoreDump: invalid arguments\n");
        goto cleanup;
    }

    fd = open(filepath, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        fprintf(stderr, "StoreDump: failed to open file '%s': %s\n", 
                filepath, strerror(errno));
        goto cleanup;
    }

    ssize_t written = write(fd, &length, sizeof(size_t));
    if (written != sizeof(size_t)) {
        fprintf(stderr, "StoreDump: failed to write length: %s\n", strerror(errno));
        goto cleanup;
    }


    if (length > 0) {
        size_t total_bytes = length * sizeof(StatData);
        written = write(fd, data, total_bytes);
        if (written != (ssize_t)total_bytes) {
            fprintf(stderr, "StoreDump: failed to write data: %s\n", strerror(errno));
            goto cleanup;
        }
    }

    ret = 0; 

cleanup:
    if (fd >= 0) {
        close(fd);
    }
    return ret;
}

StatDataArray LoadDump(const char *filepath) {
    StatDataArray result = {NULL, 0};
    int fd = -1;
    StatData *data = NULL;
    size_t length = 0;

    if (!filepath) {
        fprintf(stderr, "LoadDump: invalid filepath\n");
        goto cleanup;
    }

    fd = open(filepath, O_RDONLY);
    if (fd < 0) {
        fprintf(stderr, "LoadDump: failed to open file '%s': %s\n", 
                filepath, strerror(errno));
        goto cleanup;
    }


    ssize_t bytes_read = read(fd, &length, sizeof(size_t));
    if (bytes_read != sizeof(size_t)) {
        fprintf(stderr, "LoadDump: failed to read length: %s\n", 
                bytes_read < 0 ? strerror(errno) : "unexpected EOF");
        goto cleanup;
    }


    if (length > 100000) {
        fprintf(stderr, "LoadDump: array length %zu exceeds maximum\n", length);
        goto cleanup;
    }

    if (length == 0) {

        result.length = 0;
        goto cleanup;
    }


    data = malloc(length * sizeof(StatData));
    if (!data) {
        fprintf(stderr, "LoadDump: memory allocation failed\n");
        goto cleanup;
    }


    size_t total_bytes = length * sizeof(StatData);
    bytes_read = read(fd, data, total_bytes);
    if (bytes_read != (ssize_t)total_bytes) {
        fprintf(stderr, "LoadDump: failed to read data: %s\n", 
                bytes_read < 0 ? strerror(errno) : "unexpected EOF");
        goto cleanup;
    }

    result.data = data;
    result.length = length;
    data = NULL;  

cleanup:
    if (fd >= 0) {
        close(fd);
    }
    if (data) {
        free(data);  
    }
    return result;
}

void FreeDumpArray(StatDataArray *array) {
    if (array && array->data) {
        free(array->data);
        array->data = NULL;
        array->length = 0;
    }
}