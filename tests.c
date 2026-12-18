#include <stdio.h>
#include <math.h>
#include "process.h"
#include "tests.h"

// Проверяет правильность расчёта Q, состояния процесса и статистики.
// Возвращает: ничего.
void run_tests(void)
{
    Settings settings = { 0, 100, 50, 10, 0 };
    Statistics stats;
    int passed = 0;
    int total = 0;

    // Тест 1. Первая ветвь расчёта Q.
    total++;
    if (fabsf(calc_q(63) - 11.0f) < 0.01f)
    {
        puts("Тест 1: первая ветвь расчёта Q — пройден.");
        passed++;
    }
    else
        puts("Тест 1: ошибка первой ветви расчёта Q.");

    // Тест 2. Вторая ветвь расчёта Q.
    total++;
    if (fabsf(calc_q(65) - 25.0f) < 0.01f)
    {
        puts("Тест 2: вторая ветвь расчёта Q — пройден.");
        passed++;
    }
    else
        puts("Тест 2: ошибка второй ветви расчёта Q.");

    // Тест 3. Граница второй ветви расчёта Q.
    total++;
    if (fabsf(calc_q(90) - 75.0f) < 0.01f)
    {
        puts("Тест 3: расчёт Q при X = 90 — пройден.");
        passed++;
    }
    else
        puts("Тест 3: ошибка расчёта Q при X = 90.");

    // Тест 4. Третья ветвь расчёта Q.
    total++;
    if (fabsf(calc_q(92) - 56.0f) < 0.01f)
    {
        puts("Тест 4: третья ветвь расчёта Q — пройден.");
        passed++;
    }
    else
        puts("Тест 4: ошибка третьей ветви расчёта Q.");

    // Тест 5. Нормальное состояние.
    total++;
    if (check_state(50, &settings) == STATE_NORMAL)
    {
        puts("Тест 5: нормальное состояние — пройден.");
        passed++;
    }
    else
        puts("Тест 5: ошибка определения нормального состояния.");

    // Тест 6. Верхняя граница допуска.
    total++;
    if (check_state(60, &settings) == STATE_NORMAL)
    {
        puts("Тест 6: верхняя граница допуска — пройден.");
        passed++;
    }
    else
        puts("Тест 6: ошибка верхней границы допуска.");

    // Тест 7. Нижняя граница допуска.
    total++;
    if (check_state(40, &settings) == STATE_NORMAL)
    {
        puts("Тест 7: нижняя граница допуска — пройден.");
        passed++;
    }
    else
        puts("Тест 7: ошибка нижней границы допуска.");

    // Тест 8. Тревожное состояние выше допуска.
    total++;
    if (check_state(61, &settings) == STATE_ALARM)
    {
        puts("Тест 8: тревожное состояние — пройден.");
        passed++;
    }
    else
        puts("Тест 8: ошибка определения тревожного состояния.");

    // Тест 9. Тревожное состояние ниже допуска.
    total++;
    if (check_state(39, &settings) == STATE_ALARM)
    {
        puts("Тест 9: тревога при отклонении вниз — пройден.");
        passed++;
    }
    else
        puts("Тест 9: ошибка определения тревоги при отклонении вниз.");

    // Тест 10. Расчёт абсолютных приростов.
    total++;
    init_statistics(&stats);
    update_statistics(&stats, 10);
    update_statistics(&stats, 15);
    update_statistics(&stats, 8);

    if (stats.count == 3 &&
        fabsf(stats.sum_increments - 12.0f) < 0.01f &&
        fabsf(stats.min_increment - 5.0f) < 0.01f &&
        fabsf(stats.max_increment - 7.0f) < 0.01f)
    {
        puts("Тест 10: расчёт статистики — пройден.");
        passed++;
    }
    else
        puts("Тест 10: ошибка расчёта статистики.");

    printf("\nПройдено тестов: %d из %d\n", passed, total);
}