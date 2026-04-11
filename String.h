//
// Created by tereh on 10.04.2026.
//

#ifndef LABA1_STRING_H
#define LABA1_STRING_H
#include "StringErrors.h"
#include <stddef.h>

typedef char (*Encoder)(char);

typedef struct {
    char *data;
    size_t length;
    size_t capacity;
} String;

String *createString(const char *initial, StringError *error);

String *createEmptyString(StringError *error);

void freeString(String *str);

StringError concatStrings(const String *a, const String *b, String *result);

StringError substring(const String *src, size_t from, size_t to, String *result);

StringError encodeString(const String *src, Encoder encoder, String *result);

void printString(const String *str);
#endif //LABA1_STRING_H
