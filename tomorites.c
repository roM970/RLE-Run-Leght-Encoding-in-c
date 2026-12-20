#include <stdio.h>
#include <stdlib.h>
#include "struct.h"
#include "tomorites.h"

TomoritettAdat* tomorit(const char* nyers_szoveg) {
    
    TomoritettAdat *compactfile = malloc(sizeof(TomoritettAdat));
    if (!compactfile) {
        printf("error: during malloc\n");
        return NULL;
    }
    compactfile->blokkok_szama = 0;
    compactfile->blokkok=NULL;

    RleBlokk blok = {};
    blok.darabszam = 0;

    for (int i = 0; nyers_szoveg[i] != '\0'; i++) {

        if (blok.darabszam == 0) {
            blok.karakter = nyers_szoveg[i];
            blok.darabszam += 1;
        }
        else if ((blok.darabszam != 0) && (blok.karakter == nyers_szoveg[i])) {
            blok.darabszam += 1;
        }
        else if ((blok.karakter != nyers_szoveg[i])) {
            if (i == 0) {
                compactfile->blokkok = malloc(sizeof(RleBlokk));
                if (!(compactfile->blokkok)) {
                    printf("error: blokkok malloc\n");
                    free(compactfile);
                    return NULL;
                }
            }
            else {
                RleBlokk *newblokkok = realloc(compactfile->blokkok, sizeof(RleBlokk)*((compactfile->blokkok_szama)+1));
                if (!newblokkok) {
                    printf("error: realloc newblokkok\n");
                    free(compactfile->blokkok);
                    free(compactfile);
                    return NULL;
                }
                compactfile->blokkok = newblokkok;
            }
            
            compactfile->blokkok[compactfile->blokkok_szama] = blok;
            compactfile->blokkok_szama += 1;
            blok.karakter = nyers_szoveg[i];
            blok.darabszam = 1;           
            
        }
    }
    RleBlokk *newblokkok = realloc(compactfile->blokkok, sizeof(RleBlokk)*((compactfile->blokkok_szama)+1));
    if (!newblokkok) {
        printf("error: realloc newblokkok\n");
        free(compactfile->blokkok);
        free(compactfile);
        return NULL;
    }
    compactfile->blokkok = newblokkok;
    compactfile->blokkok[compactfile->blokkok_szama] = blok;
    compactfile->blokkok_szama += 1;
    return compactfile;
}