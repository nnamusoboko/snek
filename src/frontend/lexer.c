#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>

char **tokenise(char *line);

char *read_tokenise(char *source_file) {
    FILE *fptr;
    char buffer[100];

    fptr = fopen(source_file, "r");

    if (fptr == NULL) {
        fprintf(stderr, "Could not open file\n");
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), fptr) != NULL) {
        tokenise(buffer);
    }
    fclose(fptr);

    return buffer;
}


char **tokenise(char *line) {
    //
}
