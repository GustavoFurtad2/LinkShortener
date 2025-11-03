#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>


#define ID_LENGTH 6

char* generateRandomID() {

    static const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";

    char* id = malloc(ID_LENGTH + 1);

    if (!id) {

        return NULL;
    }

    for (int i = 0; i < ID_LENGTH; i++) {

        id[i] = charset[rand() % (sizeof(charset) - 1)];
    }

    id[ID_LENGTH] = '\0';

    return id;
}