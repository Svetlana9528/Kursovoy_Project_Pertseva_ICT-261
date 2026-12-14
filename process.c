#include <stdio.h>
#include <math.h>
#include "process.h"

// Вычисляет показатель Q по значению X.
// Параметр: x — входное значение X.
// Возвращает: рассчитанное значение Q.
float calc_q(float x)
{
    if (x < 65)
        return 6 * sqrtf(fabsf(x - 64)) + 5;
    else if (x <= 90)
        return 2 * (x - 77.5f) + 50;
    else
        return 0.25f * powf(x - 90, 2) + 55;
}

// Проверяет состояние процесса.
// Параметр: q — рассчитанное значение Q.
// Параметр: settings — настройки программы.
// Возвращает: состояние нормы или тревоги.
ProcessState check_state(float q, const Settings* settings)
{
    if (fabsf(q - settings->q_nominal) > settings->q_max_dev)
        return STATE_ALARM;

    return STATE_NORMAL;
}

// Выводит результат контроля.
// Параметр: state — состояние процесса.
// Параметр: x — входное значение X.
// Параметр: q — рассчитанное значение Q.
// Возвращает: ничего.
void print_state(ProcessState state, float x, float q)
{
    printf("X = %.2f, Q = %.2f\n", x, q);

    if (state == STATE_ALARM)
        puts("Критическое отклонение!");
    else
        puts("Норма");

    puts("----------------------");
}

// Инициализирует статистические показатели.
// Параметр: stats — структура статистики.
// Возвращает: ничего.
void init_statistics(Statistics* stats)
{
    stats->count = 0;
    stats->sum = 0;
    stats->sum_squares = 0;
    stats->min = 0;
    stats->max = 0;
}

// Добавляет новое значение Q в статистику.
// Параметр: stats — структура статистики.
// Параметр: q — новое значение Q.
// Возвращает: ничего.
void update_statistics(Statistics* stats, float q)
{
    if (stats->count == 0)
    {
        stats->min = q;
        stats->max = q;
    }
    else
    {
        if (q < stats->min)
            stats->min = q;

        if (q > stats->max)
            stats->max = q;
    }

    stats->sum += q;
    stats->sum_squares += q * q;
    stats->count++;
}

// Выводит статистические показатели.
// Параметр: stats — структура статистики.
// Возвращает: ничего.
void print_statistics(const Statistics* stats)
{
    float mean;
    float variance;

    if (stats->count == 0)
    {
        puts("Нет данных для статистики.");
        return;
    }

    mean = stats->sum / stats->count;
    variance = stats->sum_squares / stats->count - mean * mean;

    printf("\nСтатистика:\n");
    printf("Количество измерений: %d\n", stats->count);
    printf("Минимальное Q: %.2f\n", stats->min);
    printf("Максимальное Q: %.2f\n", stats->max);
    printf("Среднее Q: %.2f\n", mean);
    printf("Дисперсия: %.2f\n", variance);
}