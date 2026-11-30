// Курсовой проект: Система автоматизированного мониторинга химического реактора. Вариант №28
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>
#include <stdbool.h>

#define X_MIN 0
#define X_MAX 100
#define Q_NOMINAL 50
#define Q_MAX_DEV 10
#define N 40
#define STATE_NORMAL 0
#define STATE_ALARM 1

void print_welcome(void);
bool read_x(int i, float* x);
float calc_q(float x);
int check_state(float q);
void print_state(int state, float q);
void run_tests(void);
float statistics(const float q[], int n, float interval_min, float interval_max);

int main(void)
{
    int i;
    float x, q;
    setlocale(LC_ALL, ".UTF8");
    print_welcome();
    run_tests();

    for (i = 1; i <= N; i++)
    {
        if (!read_x(i, &x))
            return EXIT_FAILURE;
        q = calc_q(x);
        print_state(check_state(q), q);
    }
    return EXIT_SUCCESS;
}

void print_welcome(void)
{
    puts("Мониторинг активности катализатора");
    puts("Диапазон X: 0-100%");
    puts("Номинальное Q: 50, допустимое отклонение: 10\n");
}

bool read_x(int i, float* x)
{
    char input[100], extra;
    float value;
    while (1)
    {
        printf("Измерение %d/%d. Введите X: ", i, N);
        if (fgets(input, sizeof(input), stdin) == NULL)
            return false;
        if (sscanf(input, "%f %c", &value, &extra) != 1 || !isfinite(value))
        {
            puts("Ошибка ввода! Введите число.");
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

float calc_q(float x)
{
    if (x < 65)
        return 6 * sqrtf(fabsf(x - 64)) + 5;
    else if (x <= 90)
        return 2 * (x - 77.5f) + 50;
    else
        return 0.25f * powf(x - 90, 2) + 55;
}

int check_state(float q)
{
    if (fabsf(q - Q_NOMINAL) > Q_MAX_DEV)
        return STATE_ALARM;
    return STATE_NORMAL;
}

void print_state(int state, float q)
{
    printf("Q = %.2f\n", q);
    if (state == STATE_ALARM)
        puts("Критическое отклонение!");
    else
        puts("Норма");
    puts("----------------------");
}

void run_tests(void)
{
    float x[] = { 77.5f, 72.4f, 72.5f };
    float expected_q[] = { 50.0f, 39.8f, 40.0f };
    int expected_state[] = { STATE_NORMAL, STATE_ALARM, STATE_NORMAL };
    int i, passed = 0, state;
    float q;

    puts("Проверка программы:");

    for (i = 0; i < 3; i++)
    {
        q = calc_q(x[i]);
        state = check_state(q);

        printf("Тест %d: X = %.2f, Q = %.2f, ", i + 1, x[i], q);

        if (state == STATE_NORMAL)
            printf("Состояние: Норма. ");
        else
            printf("Состояние: Критическое отклонение. ");

        if (fabsf(q - expected_q[i]) < 0.001f &&
            state == expected_state[i])
        {
            puts("Тест пройден.");
            passed++;
        }
        else
            puts("Тест не пройден.");
    }

    printf("Пройдено тестов: %d из 3\n\n", passed);
}

float statistics(const float q[], int n, float interval_min, float interval_max)
{
    (void)q;
    (void)n;
    (void)interval_min;
    (void)interval_max;
    return 0.0f;
}
