#ifndef CHECKSUM_H
#define CHECKSUM_H

unsigned int checksum (const TomoritettAdat* compactfile);

char *archivefilename(const char* filename);

int savearchive(const TomoritettAdat *compactfile, const char* filename);

int valid(const char* filename);

#endif //CHECKSUM_H