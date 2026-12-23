#ifndef IO_H
#define IO_H

#include <stdio.h>
#include "process.h"

// Читает одну запись из входного потока.
int read_record(FILE* fin, float* x);

// Обрабатывает измерения из файла.
int process_stream(FILE* fin, const Settings* settings);

// Обрабатывает измерения, введённые с клавиатуры.
int process_console_stream(const Settings* settings);

// Рассчитывает статистику по первым 15 значениям Q.
int process_statistics(FILE* fin, const Settings* settings);

#endif
