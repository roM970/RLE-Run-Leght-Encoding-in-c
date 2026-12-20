#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "struct.h"
#include "beolvas.h"
#include "tomorites.h"
#include "checksum.h"
#include "kitomorit.h"

int main (int argc, char **argv) { printf(argv[1]);
    if (argc != 2) {
        printf("Please provide filename!\n");
        return 1;
    }
    
    char *filecontent = beolvas(argv[1]);
    if (!filecontent) {
        printf("filecontent is null error\n");
        return 1;
    }

    TomoritettAdat *compactfile = tomorit(filecontent);
    if (!filecontent) {
        printf("compactfile is null error\n");
        free(filecontent);
        return 1;
    }
    compactfile->checksum = checksum(compactfile);

    int save = savearchive(compactfile, argv[1]);
    if (save == 1) {
        printf("error: savearchive\n");
        free(filecontent);
        free(compactfile);
        return 1;
    }
    else if (save==0) {
        printf("successfully archived\n");
    }

    int validity = valid(argv[1]);
    if (validity == 1) {
        printf("error during validity\n");
        free(filecontent);
        free(compactfile);
        return 1;
    }
    else if (validity == 2) {
        printf("critical error: file got tempered with\n");
        free(filecontent);
        free(compactfile);
        return 1;
    }
    else if (validity == 0) {
        printf("file is valid\n");
    }

    char *uncompact = kitomorit(compactfile);
    if (!uncompact) {
        printf("error: couldnt uncompact\n");
        free(filecontent);
        free(compactfile);
        return 1;
    }

    if (0 == strcmp(filecontent, uncompact)) {
        printf("original and compacted is the same\n");
    } 
    else {
        printf("original and compacted is not the same\n");
    }
    
    int original =beolvas2(argv[1]);
    
    int compacted=beolvas2(archivefilename(argv[1]));

    if (original == 888 || compacted == 888) {
        printf("beware: maybe one of the var is not correct due to errors");
    }

    double tomrata = ((double)compacted / (double)original) * 100;
    printf("compating rate: %lf \n", tomrata);

    free(filecontent);
    free(compactfile);
    free(uncompact);

    return 0;
}