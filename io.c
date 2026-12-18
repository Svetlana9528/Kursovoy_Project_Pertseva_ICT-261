#include <stdio.h>
#include "io.h"

// Читает одну запись из входного потока.
// Параметры: fin — входной поток, x — адрес переменной для значения X.
// Возвращает: 1 — запись прочитана, 0 — конец потока, -1 — ошибка.
int read_record(FILE* fin, float* x)
{
    int result = fscanf(fin, "%f", x);

    if (result == 1)
        return 1;

    if (result == EOF && feof(fin))
        return 0;

    return -1;
}

// Последовательно выполняет контроль измерений.
// Параметры: fin — входной поток, settings — настройки программы.
// Возвращает: количество обработанных записей или -1 при ошибке.
int process_stream(FILE* fin, const Settings* settings)
{
    float x, q;
    int count = 0;
    int status;
    ProcessState state;

    while (settings->measurement_limit == 0 ||
        count < settings->measurement_limit)
    {
        status = read_record(fin, &x);

        if (status == 0)
            break;

        if (status == -1)
        {
            puts("Ошибка формата входных данных.");
            return -1;
        }

        if (x != x || x < settings->x_min || x > settings->x_max)
        {
            puts("Ошибка: некорректное значение X или выход за допустимый диапазон.");
            return -1;
        }

        q = calc_q(x);
        state = check_state(q, settings);

        print_state(state, x, q);

        count++;
    }

    if (ferror(fin))
    {
        puts("Ошибка чтения файла.");
        return -1;
    }

    if (count == 0)
    {
        puts("Входной поток пуст или не содержит записей.");
        return -1;
    }

    return count;
}

// Рассчитывает статистику по первым 15 значениям Q.
// Параметры: fin — входной поток, settings — настройки программы.
// Возвращает: количество обработанных записей или -1 при ошибке.
int process_statistics(FILE* fin, const Settings* settings)
{
    float x, q;
    int count = 0;
    int status;
    Statistics stats;

    init_statistics(&stats);

    while (count < 15 &&
        (settings->measurement_limit == 0 ||
            count < settings->measurement_limit))
    {
        status = read_record(fin, &x);

        if (status == 0)
            break;

        if (status == -1)
        {
            puts("Ошибка формата входных данных.");
            return -1;
        }

        if (x != x || x < settings->x_min || x > settings->x_max)
        {
            puts("Ошибка: некорректное значение X или выход за допустимый диапазон.");
            return -1;
        }

        q = calc_q(x);
        update_statistics(&stats, q);

        count++;
    }

    if (ferror(fin))
    {
        puts("Ошибка чтения файла.");
        return -1;
    }

    if (count < 15)
    {
        puts("Недостаточно данных: для статистики требуется 15 измерений.");
        return -1;
    }

    print_statistics(&stats);

    return count;
}