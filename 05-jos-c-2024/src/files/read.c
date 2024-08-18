#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

static size_t get_file_size(FILE *file)
{
    size_t size;

    if (fseek(file, 0L, SEEK_END) < 0) {
        fprintf(stderr, "Error while moving the pointer position to find the end of the file: %s\n", strerror(errno));
        return 0;
    }
    size = ftell(file);
    if (fseek(file, 0L, SEEK_SET) < 0) {
        fprintf(stderr, "Error while moving the pointer position to find the start of the file: %s\n", strerror(errno));
        return 0;
    }
    return size;
}

static char *read_file_object(FILE *file)
{
    size_t size = get_file_size(file);
    char *buffer = malloc(sizeof(char) * (size + 1));

    buffer[size] = '\0';
    fread(buffer, 1, size, file);
    printf("size %ld, buffer: %s\n", size, buffer);
    return buffer;
}

char *read_file(const char *path)
{
    FILE *file = fopen(path, "r");

    if (!file) {
        fprintf(stderr, "Error while opening the file: %s\n", strerror(errno));
        return NULL;
    }
    return read_file_object(file);
}
