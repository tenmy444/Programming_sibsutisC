/* Модуль 4: пирамидальная, подсчетом, поразрядная, чтение data.txt, таблица и отчет */
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "module1.h"
#include "module2.h"
#include "module3.h"
#include "module4.h"

#define BAR_WIDTH 20

typedef struct {
    const char *name;
    SortFunction sort;
} Algorithm;

typedef struct {
    SortStats stats;
    double time_ms;
} Result;

static const Algorithm ALGORITHMS[] = {
    {"пузырек", bubble_sort},
    {"выбор", selection_sort},
    {"вставками", insertion_sort},
    {"шейкер", shaker_sort},
    {"гномья", gnome_sort},
    {"расческой", comb_sort},
    {"Шелла", shell_sort},
    {"быстрая", quick_sort},
    {"слиянием", merge_sort},
    {"пирамидальная", heap_sort},
    {"подсчетом", counting_sort},
    {"поразрядная", radix_sort},
};

#define ALGORITHM_COUNT ((int)(sizeof(ALGORITHMS) / sizeof(ALGORITHMS[0])))

/* ---------- Сортировки ---------- */

/* Пирамидальная */
static void sift_down(int *a, int root, int size, SortStats *stats)
{
    while (2 * root + 1 < size) {
        int child = 2 * root + 1;

        if (child + 1 < size && is_greater(a[child + 1], a[child], stats)) {
            child++;
        }
        if (!is_greater(a[child], a[root], stats)) {
            return;
        }
        swap_items(&a[root], &a[child], stats);
        root = child;
    }
}

SortStats heap_sort(int *a, int n)
{
    SortStats stats = new_stats();

    for (int i = n / 2 - 1; i >= 0; i--) {
        sift_down(a, i, n, &stats);
    }
    for (int end = n - 1; end > 0; end--) {
        swap_items(&a[0], &a[end], &stats);
        sift_down(a, 0, end, &stats);
    }
    return stats;
}

/* Подсчетом */
static int find_max(const int *a, int n, int *max)
{
    *max = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] < 0) {
            return 0;
        }
        if (a[i] > *max) {
            *max = a[i];
        }
    }
    return 1;
}

SortStats counting_sort(int *a, int n)
{
    SortStats stats = new_stats();
    int max;

    if (!find_max(a, n, &max) || max > MAX_COUNT_VALUE) {
        stats.ok = 0;
        return stats;
    }

    int *count = calloc((size_t)max + 1, sizeof(int));
    if (count == NULL) {
        stats.ok = 0;
        return stats;
    }

    for (int i = 0; i < n; i++) {
        count[a[i]]++;
    }

    int pos = 0;
    for (int value = 0; value <= max; value++) {
        for (int k = 0; k < count[value]; k++) {
            a[pos++] = value;
            stats.swaps++;
        }
    }

    free(count);
    return stats;
}

/* Поразрядная */
SortStats radix_sort(int *a, int n)
{
    SortStats stats = new_stats();
    int max;

    if (!find_max(a, n, &max)) {
        stats.ok = 0;
        return stats;
    }

    int *output = malloc(n * sizeof(int));
    if (output == NULL) {
        stats.ok = 0;
        return stats;
    }

    for (long long exp = 1; max / exp > 0; exp *= 10) {
        int count[10] = {0};

        for (int i = 0; i < n; i++) {
            count[(a[i] / exp) % 10]++;
        }

        for (int d = 1; d < 10; d++) {
            count[d] += count[d - 1];
        }

        for (int i = n - 1; i >= 0; i--) {
            int digit = (a[i] / exp) % 10;
            output[--count[digit]] = a[i];
        }
        for (int i = 0; i < n; i++) {
            a[i] = output[i];
            stats.swaps++;
        }
    }

    free(output);
    return stats;
}

/* ---------- Чтение файла с проверками ---------- */
typedef enum { WORD_OK, WORD_END_OF_LINE, WORD_END_OF_FILE, WORD_BAD } WordStatus;

static WordStatus read_number(FILE *f, int *value)
{
    char word[32];
    int length = 0;
    int c = fgetc(f);

    while (c == ' ' || c == '\t' || c == '\r') {
        c = fgetc(f);
    }
    if (c == '\n') {
        return WORD_END_OF_LINE;
    }
    if (c == EOF) {
        return WORD_END_OF_FILE;
    }

    while (c != EOF && !isspace(c)) {
        if (length >= (int)sizeof(word) - 1) {
            return WORD_BAD;
        }
        word[length++] = (char)c;
        c = fgetc(f);
    }
    word[length] = '\0';
    if (c != EOF) {
        ungetc(c, f);
    }

    char *end;
    errno = 0;
    long number = strtol(word, &end, 10);
    if (end != word + length || errno == ERANGE || number < INT_MIN || number > INT_MAX) {
        return WORD_BAD;
    }
    *value = (int)number;
    return WORD_OK;
}

static int read_row(FILE *f, int *a, int n, int line, char *error, size_t error_size)
{
    int value;

    for (int i = 0; i < n; i++) {
        WordStatus status = read_number(f, &a[i]);
        if (status == WORD_BAD) {
            snprintf(error, error_size, "строка %d: на позиции %d не целое число", line, i + 1);
            return 0;
        }
        if (status != WORD_OK) {
            snprintf(error, error_size, "строка %d: чисел %d, а нужно %d", line, i, n);
            return 0;
        }
    }

    WordStatus status = read_number(f, &value);
    if (status != WORD_END_OF_LINE && status != WORD_END_OF_FILE) {
        snprintf(error, error_size, "строка %d: есть лишние данные после %d чисел", line, n);
        return 0;
    }
    return 1;
}

int load_data(const char *filename, DataSet *data, char *error, size_t error_size)
{
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        snprintf(error, error_size, "не удалось открыть %s (сначала создайте данные)", filename);
        return 0;
    }

    int first = fgetc(f);
    if (first == EOF) {
        snprintf(error, error_size, "файл пустой");
        fclose(f);
        return 0;
    }
    ungetc(first, f);

    int n;
    if (!read_row(f, &n, 1, 1, error, error_size)) {
        fclose(f);
        return 0;
    }
    if (n < 1 || n > MAX_N) {
        snprintf(error, error_size, "строка 1: N должно быть от 1 до %d", MAX_N);
        fclose(f);
        return 0;
    }

    DataSet loaded;
    if (!dataset_create(&loaded, n)) {
        snprintf(error, error_size, "не хватило памяти");
        fclose(f);
        return 0;
    }

    int ok = read_row(f, loaded.random, n, 2, error, error_size)
          && read_row(f, loaded.reversed, n, 3, error, error_size)
          && read_row(f, loaded.almost_sorted, n, 4, error, error_size);

    if (ok) {
        int c;
        while ((c = fgetc(f)) != EOF) {
            if (!isspace(c)) {
                snprintf(error, error_size, "в файле есть лишние строки");
                ok = 0;
                break;
            }
        }
    }

    fclose(f);
    if (!ok) {
        dataset_free(&loaded);
        return 0;
    }
    *data = loaded;
    return 1;
}

/* ---------- Замеры, таблица и отчет ---------- */
static int is_sorted(const int *a, int n)
{
    for (int i = 1; i < n; i++) {
        if (a[i - 1] > a[i]) {
            return 0;
        }
    }
    return 1;
}

static Result measure(SortFunction sort, const int *source, int *copy, int n)
{
    Result result;
    int repeats = 0;
    clock_t start = clock();
    clock_t elapsed;

    do {
        memcpy(copy, source, n * sizeof(int));
        result.stats = sort(copy, n);
        repeats++;
        elapsed = clock() - start;
    } while (result.stats.ok && elapsed < CLOCKS_PER_SEC / 20 && repeats < 10000);

    result.time_ms = 1000.0 * elapsed / CLOCKS_PER_SEC / repeats;
    if (result.stats.ok && !is_sorted(copy, n)) {
        result.stats.ok = 0;
    }
    return result;
}

static void print_padded(FILE *out, const char *text, int width)
{
    int length = 0;

    for (const char *p = text; *p != '\0'; p++) {
        if (((unsigned char)*p & 0xC0) != 0x80) {
            length++;
        }
    }
    fputs(text, out);
    for (; length < width; length++) {
        fputc(' ', out);
    }
}

static void print_bar(FILE *out, long long value, long long max)
{
    if (value == 0) {
        fputs("░", out);
        return;
    }
    int length = (int)(value * BAR_WIDTH / max);
    if (length < 1) {
        length = 1;
    }
    for (int i = 0; i < length; i++) {
        fputs("█", out);
    }
}

static void print_table(FILE *out, const char *title, const Result *results, int n)
{
    long long max = 1;
    for (int i = 0; i < ALGORITHM_COUNT; i++) {
        if (results[i].stats.ok && results[i].stats.comparisons > max) {
            max = results[i].stats.comparisons;
        }
    }

    fprintf(out, "\n%s, N=%d\n", title, n);
    print_padded(out, "алгоритм", 15);
    fputs("   сравнений  перестановок        время\n", out);

    for (int i = 0; i < ALGORITHM_COUNT; i++) {
        print_padded(out, ALGORITHMS[i].name, 15);
        if (!results[i].stats.ok) {
            fputs("  не выполнена (отрицательные/слишком большие числа или нет памяти)\n", out);
            continue;
        }
        fprintf(out, "%12lld  %12lld  %8.3f мс  ",
                results[i].stats.comparisons, results[i].stats.swaps, results[i].time_ms);
        print_bar(out, results[i].stats.comparisons, max);
        fputc('\n', out);
    }
}

int run_all_sorts(const DataSet *data, const char *report_name)
{
    const char *titles[] = {"Случайный порядок", "По убыванию", "Почти по возрастанию"};
    const int *arrays[] = {data->random, data->reversed, data->almost_sorted};

    int *copy = malloc(data->n * sizeof(int));
    if (copy == NULL) {
        printf("Ошибка: не хватило памяти.\n");
        return 0;
    }

    FILE *report = fopen(report_name, "w");
    if (report == NULL) {
        printf("Ошибка: не удалось создать %s\n", report_name);
        free(copy);
        return 0;
    }

    for (int set = 0; set < 3; set++) {
        Result results[ALGORITHM_COUNT];

        for (int i = 0; i < ALGORITHM_COUNT; i++) {
            results[i] = measure(ALGORITHMS[i].sort, arrays[set], copy, data->n);
        }
        print_table(stdout, titles[set], results, data->n);
        print_table(report, titles[set], results, data->n);
        fflush(stdout);
    }

    free(copy);
    int failed = ferror(report);
    if (fclose(report) != 0 || failed) {
        printf("Ошибка записи в %s\n", report_name);
        return 0;
    }
    printf("\nОтчет сохранен в %s\n", report_name);
    return 1;
}