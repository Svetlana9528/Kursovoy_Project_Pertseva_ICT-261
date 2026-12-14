#ifndef IO_H
#define IO_H

#include <stdio.h>
#include "process.h"

// Читает одну запись из файла.
// Параметры: fin — источник данных, x — переменная для значения X.
// Возвращает: 1 — запись прочитана, 0 — конец файла, -1 — ошибка.
int read_record(FILE* fin, float* x);

// Последовательно обрабатывает измерения из потока.
// Параметры: fin — источник данных, settings — настройки программы.
// Возвращает: количество обработанных записей или -1 при ошибке.
int process_stream(FILE* fin, const Settings* settings);

#endif