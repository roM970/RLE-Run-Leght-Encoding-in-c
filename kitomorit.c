#include <stdio.h>
#include <stdlib.h>
#include "struct.h"
#include "kitomorit.h"

char* kitomorit(const TomoritettAdat* adat) {
    int size = 0;
    char *uncompact = malloc(sizeof(char));
    if (!uncompact) {
        printf("error: unable to alloc uncompat\n");
        return NULL;
    }
    *uncompact = '\0';

    for (int i = 0; i < adat->blokkok_szama; i++) {
        RleBlokk *blok = adat->blokkok + i;

        char *new = realloc(uncompact, size + blok->darabszam +1);
        if (!new) {
            printf("error: can realloc new\n");
            free(uncompact);
            return NULL;
        }
        uncompact = new;

        for (int j = 0; j < blok->darabszam; j++) {
            *(uncompact + size + j) = blok->karakter;
        }

        size += blok->darabszam;

    }
    *(uncompact + size) = '\0';

    return uncompact;
}