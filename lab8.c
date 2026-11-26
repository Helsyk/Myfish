#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ANSI_CLEAR   "\033[H\033[J"
#define ANSI_BOLD    "\033[1m"
#define ANSI_RESET   "\033[0m"

enum direction { DIR_LEFT, DIR_RIGHT, DIR_UP, DIR_DOWN };
//Память под откат ходов
typedef struct {
    int *frames;
    int  count;
    int  capacity;
    int  cells_total;
} move_history;
//Подготовка памяти для сессии перед началом игры
static void history_init(move_history *past, int cells_total)
{
    past->frames      = NULL;
    past->count       = 0;
    past->capacity    = 0;
    past->cells_total = cells_total;
}
//Динамическое увеличение памяти для ходов
static void history_push(move_history *past, const int *cells)
{
    if (past->count == past->capacity) {
        past->capacity = (past->capacity == 0) ? 4 : past->capacity * 2;
        int *grown = realloc(past->frames,
                             (size_t)past->capacity * past->cells_total * sizeof(int));
        if (grown == NULL) {
            fprintf(stderr, "не хватило памяти под историю ходов\n");
            exit(EXIT_FAILURE);
        }
        past->frames = grown;
    }
    memcpy(past->frames + (size_t)past->count * past->cells_total,
           cells, (size_t)past->cells_total * sizeof(int));
    past->count++;
}
//Откат на ход назад
static int history_pop(move_history *past, int *cells)
{
    if (past->count == 0)
        return 0;
    past->count--;
    memcpy(cells,
           past->frames + (size_t)past->count * past->cells_total,
           (size_t)past->cells_total * sizeof(int));
    return 1;
}
//очистка памяти 
static void history_free(move_history *past)
{
    free(past->frames);
    past->frames   = NULL;
    past->count    = 0;
    past->capacity = 0;
}
//Заполнение нулями всех клеток
static int *board_alloc(int side)
{
    int *cells = calloc((size_t)side * side, sizeof(int));
    if (cells == NULL) {
        fprintf(stderr, "не хватило памяти под поле\n");
        exit(EXIT_FAILURE);
    }
    return cells;
}
//Рандомные числа 2 и 4
static int spawn_new_tile(int *cells, int side)
{
    int empties = 0;
    for (int k = 0; k < side * side; k++)
        if (cells[k] == 0)
            empties++;
    if (empties == 0)
        return 0;

    int picked = rand() % empties;
    for (int k = 0; k < side * side; k++) {
        if (cells[k] == 0 && picked-- == 0) {
            cells[k] = (rand() % 10 == 0) ? 4 : 2;
            return 1;
        }
    }
    return 0;
}
//Слияние клеток
static int shift_line_left(const int *source, int *target, int side, long *score_gain)
{
    int changed = 0;
    int out = 0; //Запись в source
    int pos = 0; //берем из target

    for (int k = 0; k < side; k++)
        target[k] = 0;

    while (pos < side) {
        if (source[pos] == 0) {
            pos++;
            continue;
        }
        if (pos + 1 < side && source[pos] == source[pos + 1]) {
            target[out] = source[pos] * 2;
            *score_gain += source[pos] * 2;
            pos += 2;
        } else {
            target[out] = source[pos];
            pos++;
        }
        out++;
    }
//Проверка на изменение
    for (int k = 0; k < side; k++)
        if (target[k] != source[k])
            changed = 1;
    return changed;
}
//Разметка поля, движение
static void line_cell(int line_index, int pos, int side, int dir,
                      int *row, int *col)
{
    switch (dir) {
    case DIR_LEFT:  *row = line_index;         *col = pos;            break;
    case DIR_RIGHT: *row = line_index;         *col = side - 1 - pos; break;
    case DIR_UP:    *row = pos;                *col = line_index;     break;
    case DIR_DOWN:  *row = side - 1 - pos;     *col = line_index;     break;
    }
}
//Нажатие и перебор ячеек с числами
static int perform_move(int *cells, int side, int dir, long *score_total)
{
    int moved = 0;
    int *source = malloc((size_t)side * sizeof(int));
    int *target = malloc((size_t)side * sizeof(int));
    if (source == NULL || target == NULL) {
        fprintf(stderr, "не хватило памяти под линию\n");
        exit(EXIT_FAILURE);
    }

    for (int ln = 0; ln < side; ln++) {
        for (int p = 0; p < side; p++) {
            int r, c;
            line_cell(ln, p, side, dir, &r, &c);
            source[p] = cells[r * side + c];
        }
        long gained = 0;
        if (shift_line_left(source, target, side, &gained))
            moved = 1;
        *score_total += gained;
        for (int p = 0; p < side; p++) {
            int r, c;
            line_cell(ln, p, side, dir, &r, &c);
            cells[r * side + c] = target[p];
        }
    }

    free(source);
    free(target);
    return moved;
}
//Конец игры
static int moves_still_possible(const int *cells, int side)
{
    for (int r = 0; r < side; r++)
        for (int c = 0; c < side; c++) {
            int here = cells[r * side + c];
            if (here == 0)
                return 1;
            if (c + 1 < side && cells[r * side + c + 1] == here)
                return 1;
            if (r + 1 < side && cells[(r + 1) * side + c] == here)
                return 1;
        }
    return 0;
}
//Отрисовка каждого значения
static const char *tile_color(int value)
{
    switch (value) {
    case 2:    return "\033[37m";
    case 4:    return "\033[33m";
    case 8:    return "\033[93m";
    case 16:   return "\033[31m";
    case 32:   return "\033[91m";
    case 64:   return "\033[35m";
    case 128:  return "\033[95m";
    case 256:  return "\033[36m";
    case 512:  return "\033[96m";
    case 1024: return "\033[34m";
    case 2048: return "\033[92m";
    default:   return "\033[90m";
    }
}
//Отрисовка поля
static void print_board(const int *cells, int side, long score_total,
                        int moves_done, int undo_depth)
{
    printf(ANSI_CLEAR);
    printf("2048 | ходов: %d | счет: %ld | откатов в истории: %d\n",
           moves_done, score_total, undo_depth);
    printf("управление: w/a/s/d  |  u — назад  |  q — выход\n\n");

    for (int r = 0; r < side; r++) {
        for (int c = 0; c < side; c++)
            printf("+-----");
        printf("+\n");
        for (int c = 0; c < side; c++) {
            int value = cells[r * side + c];
            if (value == 0)
                printf("|     ");
            else
                printf("|%s%5d%s", tile_color(value), value, ANSI_RESET);
        }
        printf("|\n");
    }
    for (int c = 0; c < side; c++)
        printf("+-----");
    printf("+\n");
    fflush(stdout);
}
//размер поля
int main(int argc, char **argv)
{
    int side = 4;
    if (argc > 1) {
        side = atoi(argv[1]);
        if (side < 2 || side > 20) {
            fprintf(stderr, "размер поля должен быть от 2 до 20\n");
            return EXIT_FAILURE;
        }
    }

    srand((unsigned)time(NULL)); //Рандомная последовательность
//Вывод на верхнюю плашку
    int *cells = board_alloc(side);
    long score_total = 0;
    int  moves_done  = 0;
    int  undo_used   = 0;
    int  celebrated  = 0;

    move_history past;
    history_init(&past, side * side);

    spawn_new_tile(cells, side);
    spawn_new_tile(cells, side);
//Цикл ходов человека
    while (1) {
        print_board(cells, side, score_total, moves_done, past.count);

        printf("ход: ");
        char cmd;
        if (scanf(" %c", &cmd) != 1)
            break;
//Выход
        if (cmd == 'q' || cmd == 'Q') {
            printf("выход. счет: %ld, ходов: %d\n", score_total, moves_done);
            break;
        }
//Откат назад
        if (cmd == 'u' || cmd == 'U') {
            if (history_pop(&past, cells)) {
                undo_used++;
                printf("откат принят (всего откатов: %d)\n", undo_used);
            } else {
                printf("откатывать уже нечего\n");
            }
            continue;
        }
//Нажатие клавиш
        int dir;
        switch (cmd) {
        case 'a': case 'A': dir = DIR_LEFT;  break;
        case 'd': case 'D': dir = DIR_RIGHT; break;
        case 'w': case 'W': dir = DIR_UP;    break;
        case 's': case 'S': dir = DIR_DOWN;  break;
        default: continue;
        }

        history_push(&past, cells);
//Если тупик
        if (!perform_move(cells, side, dir, &score_total)) {
            printf("так сдвигать нечего — попробуйте другую сторону\n");
            continue;
        }
        moves_done++;
        spawn_new_tile(cells, side);
// Ура, победа
        if (!celebrated)
            for (int k = 0; k < side * side; k++)
                if (cells[k] >= 2048) {
                    celebrated = 1;
                    printf("победа! собрана плитка 2048 (можно играть дальше)\n");
                }
// капут
        if (!moves_still_possible(cells, side)) {
            print_board(cells, side, score_total, moves_done, past.count);
            printf("ходов не осталось. игра окончена. счет: %ld\n", score_total);
            break;
        }
    }
// Очистка поля
    history_free(&past);
    free(cells);
    return EXIT_SUCCESS;
}
