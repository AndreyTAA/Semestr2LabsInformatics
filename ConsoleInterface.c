//
// Created by tereh on 10.04.2026.
//
#include "ConsoleInterface.h"
#include "String.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

static char toUpperEncoder(char c) { return (char)toupper((unsigned char)c); }
static char toLowerEncoder(char c) { return (char)tolower((unsigned char)c); }
static char caesarEncoder(char c) {
    if (c >= 'a' && c <= 'z') return 'a' + (c - 'a' + 1) % 26;
    if (c >= 'A' && c <= 'Z') return 'A' + (c - 'A' + 1) % 26;
    return c;
}

static void clearInput(void) {
    while (getchar() != '\n');
}

static void printMenu(void) {
    printf("\n=== МЕНЮ (вариант 16) ===\n");
    printf("1. Создать строку\n");
    printf("2. Конкатенация двух строк\n");
    printf("3. Получить подстроку\n");
    printf("4. Перекодировать строку\n");
    printf("5. Показать все строки\n");
    printf("0. Выход\n");
    printf("Выберите действие: ");
}

void runConsoleInterface(void) {
    String* strings[10] = {NULL};
    int count = 0;
    int choice;
    char buffer[256];

    while (1) {
        printMenu();
        scanf("%d", &choice);
        clearInput();

        if (choice == 0) break;

        switch (choice) {
            case 1: {
                if (count >= 10) {
                    printf("Достигнут максимум строк (10).\n");
                    break;
                }
                printf("Введите строку: ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = '\0';
                StringError err;
                strings[count] = createString(buffer, &err);
                if (err == STRING_OK) {
                    printf("Строка %d создана: ", count);
                    printString(strings[count]);
                    printf("\n");
                    count++;
                } else {
                    printf("Ошибка создания строки.\n");
                }
                break;
            }
            case 2: {
                if (count < 2) {
                    printf("Нужно минимум 2 строки.\n");
                    break;
                }
                int i1, i2;
                printf("Введите индексы двух строк для конкатенации (0..%d): ", count-1);
                scanf("%d %d", &i1, &i2);
                if (i1 < 0 || i1 >= count || i2 < 0 || i2 >= count) {
                    printf("Неверные индексы.\n");
                    break;
                }
                StringError err;
                String* result = createEmptyString(&err);
                if (!result) {
                    printf("Ошибка памяти.\n");
                    break;
                }
                err = concatStrings(strings[i1], strings[i2], result);
                if (err == STRING_OK) {
                    printf("Результат конкатенации: ");
                    printString(result);
                    printf("\n");
                } else {
                    printf("Ошибка конкатенации (код %d).\n", err);
                }
                freeString(result);
                break;
            }
            case 3: {
                if (count == 0) {
                    printf("Нет строк.\n");
                    break;
                }
                int idx;
                size_t from, to;
                printf("Введите индекс строки: ");
                scanf("%d", &idx);
                if (idx < 0 || idx >= count) {
                    printf("Неверный индекс.\n");
                    break;
                }
                printf("Введите начальную позицию from: ");
                scanf("%zu", &from);
                printf("Введите конечную позицию to: ");
                scanf("%zu", &to);
                StringError err;
                String* sub = createEmptyString(&err);
                if (!sub) {
                    printf("Ошибка памяти.\n");
                    break;
                }
                err = substring(strings[idx], from, to, sub);
                if (err == STRING_OK) {
                    printf("Подстрока: ");
                    printString(sub);
                    printf("\n");
                } else {
                    printf("Ошибка: неверные границы (код %d).\n", err);
                }
                freeString(sub);
                break;
            }
            case 4: {
                if (count == 0) {
                    printf("Нет строк.\n");
                    break;
                }
                int idx;
                printf("Введите индекс строки для перекодирования: ");
                scanf("%d", &idx);
                if (idx < 0 || idx >= count) {
                    printf("Неверный индекс.\n");
                    break;
                }
                printf("Выберите тип перекодирования:\n");
                printf("  1 -> в верхний регистр\n");
                printf("  2 -> в нижний регистр\n");
                printf("  3 -> сдвиг по Цезарю (+1)\n");
                int encType;
                scanf("%d", &encType);
                Encoder encoder = NULL;
                switch (encType) {
                    case 1: encoder = toUpperEncoder; break;
                    case 2: encoder = toLowerEncoder; break;
                    case 3: encoder = caesarEncoder; break;
                    default: printf("Неверный тип.\n"); continue;
                }
                StringError err;
                String* encoded = createEmptyString(&err);
                if (!encoded) {
                    printf("Ошибка памяти.\n");
                    break;
                }
                err = encodeString(strings[idx], encoder, encoded);
                if (err == STRING_OK) {
                    printf("Исходная строка: ");
                    printString(strings[idx]);
                    printf("\nПерекодированная: ");
                    printString(encoded);
                    printf("\n");
                } else {
                    printf("Ошибка перекодирования (код %d).\n", err);
                }
                freeString(encoded);
                break;
            }
            case 5: {
                printf("\nСписок строк:\n");
                for (int i = 0; i < count; i++) {
                    printf("%d: ", i);
                    printString(strings[i]);
                    printf("\n");
                }
                break;
            }
            default:
                printf("Неверный выбор.\n");
        }
    }
    for (int i = 0; i < count; i++) {
        freeString(strings[i]);
    }
}