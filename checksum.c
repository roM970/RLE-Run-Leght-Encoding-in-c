#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "beolvas.h"
#include "struct.h"

unsigned long long checksum (const TomoritettAdat* compactfile) {
    unsigned long long cs= 0;

    for (int i = 0; i < compactfile->blokkok_szama; i++) {
        cs = cs * 31;
        RleBlokk *p = (compactfile->blokkok)+i;
        cs = cs + (unsigned int)p->karakter + (unsigned int)p->darabszam;
        cs = cs % 1000000007;
    }

    return cs;

}

char *archivefilename(const char* filename) {
    char *archive = ".archive";
    char *name = malloc(strlen(filename)+strlen(archive)+1);
    if (!name) {
        printf("error: archivename alloc\n");
        return NULL;
    }
    name[0] ='\0';
    strcat(name, filename);
    strcat(name, archive);

    return name;
}

int savearchive(const TomoritettAdat *compactfile, const char* filename) {
    char *archivename = archivefilename(filename);
    if (!archivename) {
        printf("no archivename\n");
        return 1;
    }
    FILE *f = fopen(archivename,"w");
    if (!f) {
        printf("couldnt open archive file to write\n");
        free(archivename);
        return 1;
    }

    fprintf(f, "HEADER: %d;CS:%llu\n", compactfile->blokkok_szama, checksum(compactfile));
    
    for (int i = 0; i < compactfile->blokkok_szama; i++) {
        fprintf(f, "%d;%d\n", compactfile->blokkok[i].karakter, compactfile->blokkok[i].darabszam);

    }
    free(archivename);
    fclose(f);
    return 0;
}

int valid(const char* filename) {
    char *archivename = archivefilename(filename);
    if (!archivename) {
        printf("no archivename\n");
        return 1;
    }
    
    char *validfile = beolvas(archivename);
    if (!validfile) {
        printf("couldnt open archive file to read(failed beolvas archivename)\n");
        free(archivename);
        return 1;
    } 

    int size = 0;
    int capacity = 16;
    char *header = malloc(capacity);
    if (!header) {
        printf("error: header not alloc\n");
        
        free(validfile);
        return 1;
    }

    for (int i = 0; validfile[i] != '\n'; i++) { // for header
        if (size + 1 >= capacity) {
            capacity *= 2;
            char *new = realloc(header, capacity);
            if (!new) {
                printf("headersor failed\n");
                free(header);
                free(archivename);
                return 1;
            }
            header = new;
        }
        header[size] = validfile[i];
        size++;
    }

    if (size + 1 >= capacity) {
        capacity *= 2;
        char *new = realloc(header, capacity);
        if (!new) {
            printf("error: new not realloc\n");
            free(header);
            free(archivename);
            free(validfile);
            return 1;
        }
        header = new;
    }
    header[size]='\0';

    char *headerTrueSize = realloc(header, size + 1);
    if (!headerTrueSize) {
        printf("error: header new not realloc\n");
        free(header);
        free(archivename);
        free(validfile);
        return 1;
    }
    header = headerTrueSize;

    int blokkok_szama=0;
    unsigned long long cs=0;
    bool tul1 = false;
    bool tul2 = false;

    for (int i = 0; header[i]!='\0'; i++) {
        if (!tul1) {
            if (header[i]==' ') {
                tul1 = true;
            }
        }
        else if (tul1 && !tul2) {
            if (header[i] ==':') {
                tul2 = true;
            }
            else{   
                blokkok_szama = (10* blokkok_szama) + ((int)header[i] - (int)'0');
            }
            
        }
        else {
                cs = (10* cs) + ((int)header[i] - (int)'0');
        }
    }

    TomoritettAdat *tempcomp = malloc(sizeof(TomoritettAdat));
    if (!tempcomp) {
        printf("error: tempcomp not alloc\n");
        
        free(validfile);
        free(header);
        return 1;        
    }

    tempcomp->blokkok_szama=0;
    tempcomp->blokkok=NULL;

    RleBlokk blok = {};
    blok.darabszam = 0;

    bool sornotheader = false;
    int tempchar = 0;
    bool tul = false;

    for (int i = 0; validfile[i] != '\0'; i++) {
        if (validfile[i]=='\n') {
            if (!sornotheader) {
                sornotheader = true;
            }
            else {
                
                blok.karakter = (char)tempchar;
                if (!(tempcomp->blokkok)) {
                    tempcomp->blokkok = malloc(sizeof(RleBlokk));
                    if (!(tempcomp->blokkok)) {
                        printf("error: no malloc on tempcomp blokkok\n");
                        
                        free(validfile);
                        free(header);
                        free(tempcomp);
                        return 1;
                    }
                }
                else {
                    RleBlokk *newblokkok = realloc(tempcomp->blokkok, sizeof(RleBlokk)*((tempcomp->blokkok_szama)+1));
                    if (!newblokkok) {
                        printf("eror: realloc new (temp) blokkok\n");
                        
                        free(validfile);
                        free(header);
                        free(tempcomp->blokkok);
                        free(tempcomp);
                        return 1;
                    }
                    tempcomp->blokkok = newblokkok;
                }
                tempcomp->blokkok[tempcomp->blokkok_szama] = blok;
                tempcomp->blokkok_szama += 1;
            }

            blok.darabszam = 0;
            tempchar = 0;
            tul = false;
        }
        
       else if (sornotheader) {
            if (validfile[i]==';') {
                tul = true;
            }
            
            if (!tul) {
                tempchar = (10* tempchar) + ((int)validfile[i] - (int)'0');
            }
            else {
                if (validfile[i]!=';') {
                    blok.darabszam = (10* blok.darabszam) + ((int)validfile[i] - (int)'0');
                }
            }
        }
    }

    
    if (checksum(tempcomp) != cs) {
        printf("critical error: tempered file\n");
        
        free(validfile);
        free(header);
        free(tempcomp->blokkok);
        free(tempcomp);
        return 2;
    }

    /*
    checksum.c:226:10: warning: ISO C forbids passing argument 1 of 'free' between function pointer and 'void *' [-Wpedantic]
      226 |     free(archivefilename);
          |          ^~~~~~~~~~~~~~~
    C:/msys64/ucrt64/include/stdlib.h:453:27: note: expected 'void *' but argument is of type 'char * (*)(const char *)'
      453 |   void __cdecl free(void *_Memory);
          |                     ~~~~~~^~~~~~~
    */
    free(validfile);
    free(header);
    free(tempcomp->blokkok);
    free(tempcomp);

    return 0;
}