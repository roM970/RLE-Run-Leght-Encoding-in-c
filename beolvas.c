#include <stdio.h>
#include <stdlib.h>


char *beolvas(const char* filename) {
        
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("file not found\n");
        return NULL;
    }
    int size = 0;
    int capacity = 16;
    char *filecontent = malloc(capacity);
    if (!filecontent) {
        fclose(f);
        printf("error during malloc\n");
        return NULL;
    }

    int ch;
    while (EOF != (ch = getc(f))) {
        if (size + 1 >= capacity) {
            capacity *= 2;
            char *new = realloc(filecontent, capacity);
            if (!new) {
                printf("error: new not realloc\n");
                free(filecontent);
                fclose(f);
                return NULL;
            }
            filecontent = new;
        }

        filecontent[size] = (char)ch;
        size++;
    }
    fclose(f);

    if (size == 0) {
        printf("the file is empty\n");
        free(filecontent);
        return NULL;
    }

    if (size + 1 >= capacity) {
            capacity *= 2;
            char *new = realloc(filecontent, capacity);
            if (!new) {
                printf("error: new not realloc\n");
                free(filecontent);
                fclose(f);
                return NULL;
            }
            filecontent = new;
        }
    filecontent[size]='\0';
    
    char *filecontentTrueSize = realloc(filecontent, size + 1);
    if (!filecontentTrueSize) {
        printf("error: filecontent new not realloc\n");
        free(filecontent);
        return NULL;
    }
    
    filecontent = filecontentTrueSize;

    return filecontent;
}

int beolvas2(const char* filename) {
        
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("file not found\n");
        return 1;
    }
    int size = 0;
    int capacity = 16;
    char *filecontent = malloc(capacity);
    if (!filecontent) {
        fclose(f);
        printf("error during malloc\n");
        return 888;
    }

    int ch;
    while (EOF != (ch = getc(f))) {
        if (size + 1 >= capacity) {
            capacity *= 2;
            char *new = realloc(filecontent, capacity);
            if (!new) {
                printf("error: new not realloc\n");
                free(filecontent);
                fclose(f);
                return 888;
            }
            filecontent = new;
        }

        filecontent[size] = (char)ch;
        size++;
    }
    fclose(f);

    if (size == 0) {
        printf("the file is empty\n");
        free(filecontent);
        return 888;
    }

    if (size + 1 >= capacity) {
            capacity *= 2;
            char *new = realloc(filecontent, capacity);
            if (!new) {
                printf("error: new not realloc\n");
                free(filecontent);
                fclose(f);
                return 888;
            }
            filecontent = new;
        }
    filecontent[size]='\0';
    
    

    return size + 1;
}