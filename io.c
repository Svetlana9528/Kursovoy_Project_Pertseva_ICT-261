#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "io.h"

// Читает одну запись из файла.
// Параметры: fin — источник данных, x — переменная для значения X.
// Возвращает: 1 — запись прочитана, 0 — конец файла, -1 — ошибка.
int read_record(FILE* fin, float* x)
{
    char line[100];
    char* end;
    float value;

    if (fgets(line, sizeof(line), fin) == NULL)
    {
        if (feof(fin))
            return 0;

        return -1;
    }

    value = strtof(line, &end);

    if (end == line || !isfinite(value))
        return -1;

    while (*end == ' ' || *end == '\t' ||
        *end == '\r' || *end == '\n')
        end++;

    if (*end != '\0')
        return -1;

    *x = value;

    return 1;
}

// Последовательно обрабатывает измерения из потока.
// Параметры: fin — источник данных, settings — настройки программы.
// Возвращает: количество обработанных записей или -1 при ошибке.
int process_stream(FILE* fin, const Settings* settings)
{
    float x, q;
    int count = 0;
    int status;
    ProcessState state;
    Statistics stats;

    init_statistics(&stats);

    while (1)
    {
        status = read_record(fin, &x);

        if (status == 0)
            break;

        if (status == -1)
        {
            puts("Ошибка формата входных данных.");
            return -1;
        }

        if (x < settings->x_min || x > settings->x_max)
        {
            printf("Ошибка: X вне допустимого диапазона: %.2f\n", x);
            return -1;
        }

        q = calc_q(x);
        state = check_state(q, settings);

        print_state(state, x, q);

        update_statistics(&stats, q);

        count++;
    }

    if (ferror(fin))
    {
        puts("Ошибка чтения файла.");
        return -1;
    }

    if (count == 0)
    {
        puts("Файл пуст или не содержит записей.");
        return -1;
    }

    print_statistics(&stats);

    return count;
}