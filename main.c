#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include <windows.h>
#include "process.h"
#include "io.h"
#include "tests.h"

// Проверяет корректность настроек программы.
// Параметр: settings — структура с настройками.
// Возвращает: 1, если настройки корректны, иначе 0.
int check_settings(const Settings* settings)
{
    if (settings->x_min != settings->x_min ||
        settings->x_max != settings->x_max ||
        settings->q_nominal != settings->q_nominal ||
        settings->q_max_dev != settings->q_max_dev)
        return 0;

    if (settings->x_min < 0 ||
        settings->x_min > 100 ||
        settings->x_max < 0 ||
        settings->x_max > 100 ||
        settings->x_min > settings->x_max)
        return 0;

    if (settings->q_nominal > FLT_MAX ||
        settings->q_nominal < -FLT_MAX ||
        settings->q_max_dev < 0 ||
        settings->q_max_dev > FLT_MAX)
        return 0;

    if (settings->measurement_limit < 0)
        return 0;

    return 1;
}

// Выполняет основную работу программы.
// Возвращает: код завершения программы.
int main(void)
{
    Settings settings = { 0, 100, 50, 10, 0 };
    FILE* fin;
    char filename[256];
    int choice;
    int result;
    int ch;

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    while (1)
    {
        puts("\n=== Мониторинг активности катализатора ===");
        puts("1. Контроль из файла");
        puts("2. Контроль из стандартного потока");
        puts("3. Настройка параметров");
        puts("4. Статистика первых 15 измерений");
        puts("5. Тестирование");
        puts("0. Выход");
        printf("Выберите действие: ");

        if (scanf_s("%d", &choice) != 1)
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            puts("Ошибка ввода пункта меню.");
            continue;
        }

        if (choice == 0)
            break;

        switch (choice)
        {
        case 1:
        case 4:
            printf("Введите имя входного файла: ");

            if (scanf_s("%255s", filename,
                (unsigned)sizeof(filename)) != 1)
            {
                puts("Ошибка ввода имени файла.");
                continue;
            }

            if (filename[0] == '-' && filename[1] == '\0')
            {
                fin = stdin;
            }
            else
            {
                fin = fopen(filename, "r");

                if (fin == NULL)
                {
                    puts("Ошибка открытия файла.");
                    continue;
                }
            }

            if (choice == 1)
                result = process_stream(fin, &settings);
            else
                result = process_statistics(fin, &settings);

            if (fin != stdin)
                fclose(fin);

            if (result >= 0)
                printf("Обработано записей: %d\n", result);

            break;

        case 2:
            fin = stdin;

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            puts("Введите значения X. Для завершения нажмите Ctrl+Z.");

            result = process_stream(fin, &settings);

            if (result >= 0)
                printf("Обработано записей: %d\n", result);

            return EXIT_SUCCESS;

        case 3:
            printf("Минимальное X: ");
            if (scanf_s("%f", &settings.x_min) != 1)
                return EXIT_FAILURE;

            printf("Максимальное X: ");
            if (scanf_s("%f", &settings.x_max) != 1)
                return EXIT_FAILURE;

            printf("Номинальное Q: ");
            if (scanf_s("%f", &settings.q_nominal) != 1)
                return EXIT_FAILURE;

            printf("Допустимое отклонение Q: ");
            if (scanf_s("%f", &settings.q_max_dev) != 1)
                return EXIT_FAILURE;

            printf("Количество измерений (0 — до конца файла): ");
            if (scanf_s("%d", &settings.measurement_limit) != 1)
                return EXIT_FAILURE;

            if (!check_settings(&settings))
            {
                puts("Некорректные настройки. Восстановлены значения по умолчанию.");
                settings = (Settings){ 0, 100, 50, 10, 0 };
            }
            else
            {
                puts("Настройки сохранены.");
            }

            break;

        case 5:
            run_tests();
            break;

        default:
            puts("Нет такого пункта меню.");
            break;
        }
    }

    return EXIT_SUCCESS;
}