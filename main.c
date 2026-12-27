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
        free(compactfile->blokkok);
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
        free(compactfile->blokkok);
        free(compactfile);
        return 1;
    }
    else if (validity == 2) {
        printf("critical error: file got tempered with\n");
        free(filecontent);
        free(compactfile->blokkok);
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
        free(compactfile->blokkok);
        free(compactfile);
        return 1;
    }

    if (0 == strcmp(filecontent, uncompact)) {
        printf("original and compacted is the same\n");
    } 
    else {
        printf("original and compacted is not the same\n");
    }
    

    char *cf = beolvas(archivefilename(argv[1]));
    if (!cf) {
        printf("error: of is NULL");
        free(filecontent);
        free(compactfile->blokkok);
        free(compactfile);
        free(uncompact);
        return 1;
    }
    
    int original = 0;
    while (filecontent[original] != '\0') {
        original++;
    }
    original++;
    
    int compacted = 0;
    while (cf[compacted] != '\0') {
        compacted++;
    }
    compacted++;

    double tomrata = ((double)compacted / (double)original) * 100;
    printf("compating rate: %lf \n", tomrata);

    free(filecontent);
    free(compactfile->blokkok);
    free(compactfile);
    free(uncompact);
    free(cf);

    return 0;
}