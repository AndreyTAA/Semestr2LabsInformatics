//
// Created by tereh on 10.04.2026.
//
#include "String.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 16

String *createEmptyString(StringError *error) {
    String *str = (String *) malloc(sizeof(String));
    if (!str) {
        if (error) {
            *error = STRING_MEMORY_ALLOCATION_ERROR;
        }
        return NULL;
    }
    str->length = 0;
    str->capacity = INITIAL_CAPACITY;
    str->data = (char *) malloc(str->capacity * sizeof(char));
    if (!str->data) {
        free(str);
        if (error) {
            *error = STRING_MEMORY_ALLOCATION_ERROR;
        }
        return NULL;
    }
    str->data[0] = '\0';
    if (error) {
        *error = STRING_OK;
    }
    return str;
}

String *createString(const char *initial, StringError *error) {
    if (!initial) {
        if (error) {
            *error = STRING_NULL_POINTER;
        }
        return NULL;
    }
    String *str = createEmptyString(error);
    if (!str) {
        return NULL;
    }
    size_t len = strlen(initial);
    if (len >= str->capacity) {
        while (len >= str->capacity) {
            str->capacity *= 2;
        }
        char *new_data = (char *) realloc(str->data, str->capacity * sizeof(char));
        if (!new_data) {
            free(str->data);
            free(str);
            if (error) {
                *error = STRING_MEMORY_ALLOCATION_ERROR;
            }
            return NULL;
        }
        str->data = new_data;
    }
    memcpy(str->data, initial, len + 1);
    str->length = len;
    if (error) {
        *error = STRING_OK;
    }
    return str;
}

void freeString(String *str) {
    if (str) {
        free(str->data);
        free(str);
    }
}

StringError concatStrings(const String *a, const String *b, String *result) {
    if (!a || !b || !result) {
        return STRING_NULL_POINTER;
    }
    size_t new_len = a->length + b->length;
    if (new_len >= result->capacity) {
        size_t new_capacity = result->capacity;
        while (new_len >= new_capacity) {
            new_capacity *= 2;
        }
        char *new_data = (char *) realloc(result->data, new_capacity * sizeof(char));
        if (!new_data) {
            return STRING_MEMORY_ALLOCATION_ERROR;
        }
        result->data = new_data;
        result->capacity = new_capacity;
    }
    memcpy(result->data, a->data, a->length);
    memcpy(result->data + a->length, b->data, b->length + 1);
    result->length = new_len;
    return STRING_OK;
}

StringError substring(const String *src, size_t from, size_t to, String *result) {
    if (!src || !result) {
        return STRING_NULL_POINTER;
    }
    if (from > to || from >= src->length || to >= src->length) {
        return STRING_SUBSTRING_OUT_OF_RANGE;
    }
    size_t sub_len = to - from + 1;
    if (sub_len + 1 > result->capacity) {
        size_t new_capacity = result->capacity;
        while (sub_len + 1 > new_capacity) {
            new_capacity *= 2;
        }
        char *new_data = (char *) realloc(result->data, new_capacity * sizeof(char));
        if (!new_data) {
            return STRING_MEMORY_ALLOCATION_ERROR;
        }
        result->data = new_data;
        result->capacity = new_capacity;
    }
    memcpy(result->data, src->data + from, sub_len);
    result->data[sub_len] = '\0';
    result->length = sub_len;
    return STRING_OK;
}

StringError encodeString(const String *src, Encoder encoder, String *result) {
    if (!src || !encoder || !result) {
        return STRING_NULL_POINTER;
    }
    if (src->length + 1 > result->capacity) {
        size_t new_capacity = result->capacity;
        while (src->length + 1 > new_capacity) {
            new_capacity *= 2;
        }
        char *new_data = (char *) realloc(result->data, new_capacity * sizeof(char));
        if (!new_data) {
            return STRING_MEMORY_ALLOCATION_ERROR;
        }
        result->data = new_data;
        result->capacity = new_capacity;
    }
    for (size_t i = 0; i < src->length; i++) {
        result->data[i] = encoder(src->data[i]);
    }
    result->data[src->length] = '\0';
    result->length = src->length;
    return STRING_OK;
}

void printString(const String *str) {
    if (str && str->data) {
        printf("%s", str->data);
    } else {
        printf("(NULL)\n");
    }
}
