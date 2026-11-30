// Курсовой проект: Система автоматизированного мониторинга химического реактора. Вариант №28
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>
#include <stdbool.h>
#include <errno.h>
#include <ctype.h>

#define X_MIN 0
#define X_MAX 100
#define Q_NOMINAL 50
#define Q_MAX_DEV 10
#define STATE_NORMAL 0
#define STATE_ALARM 1

void print_welcome(void);
void print_menu(void);
float calc_q(float x);
int check_state(float q);
void print_state(int state, float x, float q);
void run_tests(void);
float statistics(const float q[], int n, float interval_min, float interval_max);
bool read_file(void);

int main(void)
{
    char input[100], extra;
    int choice;

    setlocale(LC_ALL, ".UTF8");
    setlocale(LC_NUMERIC, "C");

    print_welcome();
    run_tests();

    while (1)
    {
        print_menu();

        if (fgets(input, sizeof(input), stdin) == NULL)
            break;

        if (sscanf(input, "%d %c", &choice, &extra) != 1)
        {
            puts("Ошибка! Введите номер пункта меню.\n");
            continue;
        }

        switch (choice)
        {
        case 1:
            read_file();
            break;

        case 0:
            puts("Выход из программы.");
            return EXIT_SUCCESS;

        default:
            puts("Такого пункта нет. Повторите выбор.\n");
        }
    }

    return EXIT_SUCCESS;
}

void print_welcome(void)
{
    puts("Мониторинг активности катализатора");
    puts("Источник измерений: input.txt");
    puts("Диапазон X: 0-100%");
    puts("Номинальное Q: 50, допустимое отклонение: 10\n");
}

void print_menu(void)
{
    puts("\n========== МЕНЮ ==========");
    puts("1. Загрузить и обработать данные из файла");
    puts("0. Выход");
    printf("Выберите пункт: ");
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

void print_state(int state, float x, float q)
{
    printf("X = %.2f, Q = %.2f\n", x, q);

    if (state == STATE_ALARM)
        puts("Критическое отклонение!");
    else
        puts("Норма");

    puts("----------------------");
}

void run_tests(void)
{
    float x[] = { 60, 77.5f, 100 };
    float expected[] = { 17, 50, 80 };
    int i, passed = 0;

    puts("Проверка программы:");

    for (i = 0; i < 3; i++)
    {
        if (fabsf(calc_q(x[i]) - expected[i]) < 0.001f)
        {
            printf("Тест %d пройден\n", i + 1);
            passed++;
        }
        else
            printf("Тест %d не пройден\n", i + 1);
    }

    printf("Пройдено тестов: %d из 3\n\n", passed);
}

bool read_file(void)
{
    FILE* file;
    char line[100];
    char* end;
    float x, q;
    int line_number = 0;
    int processed = 0;
    int errors = 0;

    file = fopen("input.txt", "r");

    if (file == NULL)
    {
        puts("Ошибка: не удалось открыть input.txt.");
        return false;
    }

    puts("\nЧтение измерений из файла:\n");

    while (fgets(line, sizeof(line), file) != NULL)
    {
        line_number++;
        errno = 0;
        x = strtof(line, &end);

        if (end == line)
        {
            printf("Строка %d: некорректная запись.\n", line_number);
            errors++;
            continue;
        }

        while (isspace((unsigned char)*end))
            end++;

        if (*end != '\0' || errno == ERANGE || !isfinite(x))
        {
            printf("Строка %d: некорректная запись.\n", line_number);
            errors++;
            continue;
        }

        if (x < X_MIN || x > X_MAX)
        {
            printf("Строка %d: X вне диапазона 0-100.\n", line_number);
            errors++;
            continue;
        }

        q = calc_q(x);
        print_state(check_state(q), x, q);
        processed++;
    }

    if (ferror(file))
    {
        puts("Ошибка при чтении файла.");
        fclose(file);
        return false;
    }

    fclose(file);

    if (processed == 0 && errors == 0)
    {
        puts("Файл пуст.");
        return false;
    }

    printf("\nОбработано измерений: %d\n", processed);
    printf("Ошибочных записей: %d\n", errors);

    return processed > 0;
}

float statistics(const float q[], int n, float interval_min, float interval_max)
{
    (void)q;
    (void)n;
    (void)interval_min;
    (void)interval_max;
    return 0.0f;
}
