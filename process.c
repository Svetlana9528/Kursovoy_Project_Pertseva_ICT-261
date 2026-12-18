#include <stdio.h>
#include <math.h>
#include "process.h"

// Вычисляет показатель Q по значению X.
// Параметр: x — активность катализатора.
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

// Проверяет состояние технологического процесса.
// Параметры: q — показатель Q, settings — настройки.
// Возвращает: STATE_NORMAL или STATE_ALARM.
ProcessState check_state(float q, const Settings* settings)
{
    if (fabsf(q - settings->q_nominal) > settings->q_max_dev)
        return STATE_ALARM;

    return STATE_NORMAL;
}

// Выводит результат контроля.
// Параметры: state — состояние процесса, x — значение X, q — показатель Q.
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
    stats->previous_q = 0;
    stats->sum_increments = 0;
    stats->min_increment = 0;
    stats->max_increment = 0;
}

// Добавляет значение Q и рассчитывает абсолютный прирост.
// Параметры: stats — структура статистики, q — новое значение Q.
// Возвращает: ничего.
void update_statistics(Statistics* stats, float q)
{
    float increment;

    if (stats->count >= 15)
        return;

    if (stats->count > 0)
    {
        increment = fabsf(q - stats->previous_q);
        stats->sum_increments += increment;

        if (stats->count == 1)
        {
            stats->min_increment = increment;
            stats->max_increment = increment;
        }
        else
        {
            if (increment < stats->min_increment)
                stats->min_increment = increment;

            if (increment > stats->max_increment)
                stats->max_increment = increment;
        }
    }

    stats->previous_q = q;
    stats->count++;
}

// Выводит статистические показатели первых 15 значений Q.
// Параметр: stats — рассчитанные статистические показатели.
// Возвращает: ничего.
void print_statistics(const Statistics* stats)
{
    if (stats->count < 2)
    {
        puts("Недостаточно данных для расчета приростов.");
        return;
    }

    printf("\nСтатистика первых 15 значений Q:\n");
    printf("Количество значений Q: %d\n", stats->count);
    printf("Количество приростов: %d\n", stats->count - 1);
    printf("Средний абсолютный прирост: %.2f\n",
        stats->sum_increments / (stats->count - 1));
    printf("Максимальный абсолютный прирост: %.2f\n",
        stats->max_increment);
    printf("Минимальный абсолютный прирост: %.2f\n",
        stats->min_increment);
}