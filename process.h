#ifndef PROCESS_H
#define PROCESS_H

// Возможные состояния технологического процесса.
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
    int measurement_limit;
} Settings;

// Структура для накопления статистических показателей.
typedef struct
{
    int count;
    float previous_q;
    float sum_increments;
    float min_increment;
    float max_increment;
} Statistics;

// Вычисляет показатель Q по значению X.
// Параметр: x — активность катализатора.
// Возвращает: рассчитанное значение Q.
float calc_q(float x);

// Проверяет состояние технологического процесса.
// Параметры: q — показатель Q, settings — настройки.
// Возвращает: STATE_NORMAL или STATE_ALARM.
ProcessState check_state(float q, const Settings* settings);

// Выводит результат контроля.
// Параметры: state — состояние процесса, x — значение X, q — показатель Q.
// Возвращает: ничего.
void print_state(ProcessState state, float x, float q);

// Инициализирует статистические показатели.
// Параметр: stats — структура статистики.
// Возвращает: ничего.
void init_statistics(Statistics* stats);

// Добавляет значение Q и рассчитывает абсолютный прирост.
// Параметры: stats — структура статистики, q — новое значение Q.
// Возвращает: ничего.
void update_statistics(Statistics* stats, float q);

// Выводит средний, максимальный и минимальный абсолютные приросты.
// Параметр: stats — рассчитанные статистические показатели.
// Возвращает: ничего.
void print_statistics(const Statistics* stats);

#endif