//
// Created by tereh on 10.04.2026.
//

#include "Tests.h"
#include "String.h"
#include <stdio.h>
#include <ctype.h>

static char toUpperEncoder(char c) { return (char)toupper((unsigned char)c); }
static char caesarEncoder(char c) {
    if (c >= 'a' && c <= 'z') return 'a' + (c - 'a' + 1) % 26;
    if (c >= 'A' && c <= 'Z') return 'A' + (c - 'A' + 1) % 26;
    return c;
}

void runAllTests(void) {
    printf("\n=== АВТОМАТИЧЕСКИЕ ТЕСТЫ ===\n");
    StringError err;

    String* s1 = createString("Hello", &err);
    String* s2 = createString(" World", &err);
    String* s3 = createEmptyString(&err);
    concatStrings(s1, s2, s3);
    printf("Конкатенация: ");
    printString(s3);
    printf(" (ожидается: Hello World)\n");


    String* sub = createEmptyString(&err);
    substring(s3, 0, 4, sub);
    printf("Подстрока [0..4]: ");
    printString(sub);
    printf(" (ожидается: Hello)\n");

    String* upper = createEmptyString(&err);
    encodeString(s3, toUpperEncoder, upper);
    printf("Верхний регистр: ");
    printString(upper);
    printf(" (ожидается: HELLO WORLD)\n");


    String* caesar = createEmptyString(&err);
    encodeString(s1, caesarEncoder, caesar);
    printf("Caesar(+1) от 'Hello': ");
    printString(caesar);
    printf(" (ожидается: Ifmmp)\n");


    err = substring(s3, 20, 25, sub);
    printf("Попытка взять подстроку [20..25]: код ошибки = %d (не 0 => ошибка)\n", err);

    freeString(s1); freeString(s2); freeString(s3);
    freeString(sub); freeString(upper); freeString(caesar);
    printf("Тесты завершены.\n");
}