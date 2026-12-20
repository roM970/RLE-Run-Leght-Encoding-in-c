#ifndef STRUCT_H
#define STRUCT_H

typedef struct RleBlokk {
    char karakter;          // az ismétlődő karakter
    int darabszam;          // hányszor ismétlődik
} RleBlokk;

typedef struct TomoritettAdat {
    int blokkok_szama;      // a dinamikus tömb mérete
    unsigned int checksum;  // ellenőrző összeg
    RleBlokk* blokkok;      // dinamikusan foglalt tömb
} TomoritettAdat;

#endif   //STRUCT_H