#ifndef PROCESS_H
#define PROCESS_H

// Возможные состояния процесса.
typedef enum
{
    STATE_NORMAL,
    STATE_ALARM
} ProcessState;

// Настройки программы.
typedef struct
{
    float x_min;
    float x_max;
    float q_nominal;
    float q_max_dev;
} Settings;

// Накопители статистических показателей.
typedef struct
{
    int count;
    float sum;
    float sum_squares;
    float min;
    float max;
} Statistics;

// Вычисляет показатель Q по значению X.
// Параметр: x — входное значение.
// Возвращает: рассчитанное значение Q.
float calc_q(float x);

// Проверяет состояние процесса.
// Параметры: q — значение Q, settings — настройки.
// Возвращает: состояние процесса.
ProcessState check_state(float q, const Settings* settings);

// Выводит результат контроля.
// Параметры: state — состояние, x — входное значение, q — показатель.
void print_state(ProcessState state, float x, float q);

// Инициализирует статистику.
// Параметр: stats — структура статистики.
void init_statistics(Statistics* stats);

// Добавляет значение Q в статистику.
// Параметры: stats — структура статистики, q — новое значение.
void update_statistics(Statistics* stats, float q);

// Выводит статистические показатели.
// Параметр: stats — структура статистики.
void print_statistics(const Statistics* stats);

#endif