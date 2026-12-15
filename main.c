#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>
#include "process.h"
#include "io.h"

int main(void)
{
    Settings settings = { 0, 100, 50, 10 };
    FILE* fin;
    char filename[256];
    int choice;
    int result;
    int ch;

    setlocale(LC_ALL, ".UTF8");
    setlocale(LC_NUMERIC, "C");

    while (1)
    {
        puts("\n=== Мониторинг активности катализатора ===");
        puts("1. Чтение из файла");
        puts("2. Чтение из стандартного потока");
        puts("3. Настройка параметров");
        puts("0. Выход");
        printf("Выберите действие: ");

        if (scanf("%d", &choice) != 1)
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            puts("Ошибка ввода пункта меню.");
            continue;
        }

        if (choice == 0)
            break;

        if (choice == 3)
        {
            printf("Минимальное X: ");
            if (scanf("%f", &settings.x_min) != 1)
                return EXIT_FAILURE;

            printf("Максимальное X: ");
            if (scanf("%f", &settings.x_max) != 1)
                return EXIT_FAILURE;

            printf("Номинальное Q: ");
            if (scanf("%f", &settings.q_nominal) != 1)
                return EXIT_FAILURE;

            printf("Допустимое отклонение Q: ");
            if (scanf("%f", &settings.q_max_dev) != 1)
                return EXIT_FAILURE;

            if (!isfinite(settings.x_min) ||
                !isfinite(settings.x_max) ||
                !isfinite(settings.q_nominal) ||
                !isfinite(settings.q_max_dev) ||
                settings.x_min < 0 ||
                settings.x_max > 100 ||
                settings.x_min > settings.x_max ||
                settings.q_max_dev < 0)
            {
                puts("Некорректные настройки.");
                settings = (Settings){ 0, 100, 50, 10 };
            }

            continue;
        }

        if (choice == 1)
        {
            printf("Введите имя файла: ");

            if (scanf("%255s", filename) != 1)
                return EXIT_FAILURE;

            fin = fopen(filename, "r");

            if (fin == NULL)
            {
                puts("Ошибка открытия файла.");
                continue;
            }
        }
        else if (choice == 2)
        {
            fin = stdin;

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            puts("Введите значения X (для завершения нажмите Ctrl+Z):");
        }
        else
        {
            puts("Нет такого пункта меню.");
            continue;
        }

        result = process_stream(fin, &settings);

        if (fin != stdin)
            fclose(fin);

        if (result >= 0)
            printf("\nОбработано записей: %d\n", result);

        if (choice == 2)
            return EXIT_SUCCESS;
    }

    return EXIT_SUCCESS;
}