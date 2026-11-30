// Курсовой проект: Система автоматизированного мониторинга химического реактора. Вариант №28
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>
#include <stdbool.h>

/* Основные параметры */
#define X_MIN 0.0f
#define X_MAX 100.0f
#define X_BREAK_1 65.0f
#define X_BREAK_2 90.0f
#define Q_NOMINAL 50.0f
#define Q_MAX_DEV 10.0f
#define TOTAL_MEASUREMENTS 40
#define STATE_NORMAL 0
#define STATE_ALARM 1

/* Прототипы функций */
void print_welcome(void);
void run_tests(void);
bool read_x(int index, float* x);
float calc_q(float x);
int check_state(float q);
void print_state(int state, float q);


int main(void)
{
    int i;
    float x, q;

    setlocale(LC_ALL, ".UTF8");

    print_welcome();
    run_tests();
    puts("Начало мониторинга.\n");

    for (i = 1; i <= TOTAL_MEASUREMENTS; i++)
    {
        if (!read_x(i, &x))
        {
            puts("Ввод завершён.");
            return EXIT_FAILURE;
        }

        q = calc_q(x);
        print_state(check_state(q), q);
    }

    puts("Мониторинг завершён.");
    return EXIT_SUCCESS;
}

/* Вывод приветствия */
void print_welcome(void)
{
    puts("==========================================");
    puts(" МОНИТОРИНГ АКТИВНОСТИ КАТАЛИЗАТОРА");
    puts("==========================================");
    puts("Диапазон X: от 0 до 100 %");
    puts("Номинальное значение Q: 50");
    puts("Допустимое отклонение: 10");
    puts("Количество измерений: 40");
    puts("");
}

/* Проверка правильности расчётов */
void run_tests(void)
{
    float test_x[3] = { 60.0f, 77.5f, 100.0f };
    float expected_q[3] = { 17.0f, 50.0f, 80.0f };

    int expected_state[3] = {
        STATE_ALARM,
        STATE_NORMAL,
        STATE_ALARM
    };

    int i;
    int passed = 0;

    puts("Проверка программы:");
    for (i = 0; i < 3; i++)
    {
        float q = calc_q(test_x[i]);
        int state = check_state(q);

        if (fabsf(q - expected_q[i]) < 0.001f &&
            state == expected_state[i])
        {
            printf("Тест %d пройден.\n", i + 1);
            passed++;
        }
        else
        {
            printf("Тест %d не пройден.\n", i + 1);
        }
    }
    printf("Пройдено тестов: %d из 3\n\n", passed);
}


/* Ввод и проверка значения X */
bool read_x(int index, float* x)
{
    char input[100];
    float value;
    char extra;

    while (1)
    {
        printf("Измерение %d из %d. Введите X: ",
            index, TOTAL_MEASUREMENTS);

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            return false;
        }

        if (sscanf(input, "%f %c", &value, &extra) != 1 ||
            !isfinite(value))
        {
            puts("Ошибка! Введите обычное число.");
            continue;
        }

        if (value < X_MIN || value > X_MAX)
        {
            puts("Ошибка! X должен быть от 0 до 100.");
            continue;
        }

        *x = value;
        return true;
    }
}

/* Расчёт показателя Q */
float calc_q(float x)
{
    if (x < X_BREAK_1)
    {
        return 6.0f * sqrtf(fabsf(x - 64.0f)) + 5.0f;
    }
    else if (x <= X_BREAK_2)
    {
        return 2.0f * (x - 77.5f) + 50.0f;
    }
    else
    {
        return 0.25f * powf(x - 90.0f, 2) + 55.0f;
    }
}

/* Проверка отклонения от нормы */
int check_state(float q)
{
    if (fabsf(q - Q_NOMINAL) > Q_MAX_DEV)
    {
        return STATE_ALARM;
    }
    return STATE_NORMAL;
}

/* Вывод результата */
void print_state(int state, float q)
{
    printf("Результат: Q = %.2f\n", q);
    if (state == STATE_ALARM)
    {
        puts("Статус: КРИТИЧЕСКОЕ ОТКЛОНЕНИЕ");
    }
    else
    {
        puts("Статус: НОРМА");
    }
    puts("------------------------------------------");
}
