/* Главный файл: меню программы */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "module1.h"
#include "module4.h"

#define DATA_FILE "data.txt"
#define REPORT_FILE "report.txt"

/* Спрашивает целое число от min до max, пока не введут правильно.
 * Возвращает 0, если ввод закончился (Ctrl+D / Ctrl+Z) */
static int ask_number(const char *prompt, int min, int max, int *result)
{
    char line[64];

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 0;
        }

        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            int c; /* строка не влезла: выбрасываем остаток */
            while ((c = getchar()) != '\n' && c != EOF) {
            }
            printf("Слишком длинный ввод.\n");
            continue;
        }

        char *end;
        errno = 0;
        long value = strtol(line, &end, 10);
        int has_digits = end != line;
        while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') {
            end++;
        }

        if (has_digits && *end == '\0' && errno == 0 && value >= min && value <= max) {
            *result = (int)value;
            return 1;
        }
        printf("Нужно целое число от %d до %d.\n", min, max);
    }
}

static void print_menu(void)
{
    printf("\n╔══════════════════════════════════════╗\n");
    printf("║         СРАВНЕНИЕ СОРТИРОВОК         ║\n");
    printf("╠══════════════════════════════════════╣\n");
    printf("║  1. Создать новые данные (data.txt)  ║\n");
    printf("║  2. Запустить все сортировки         ║\n");
    printf("║  3. Показать последний отчет         ║\n");
    printf("║  0. Выход                            ║\n");
    printf("╚══════════════════════════════════════╝\n");
}

static void create_data(void)
{
    char prompt[96];
    int n;
    DataSet data;

    snprintf(prompt, sizeof(prompt), "Сколько чисел (1..%d)? ", MAX_N);
    if (!ask_number(prompt, 1, MAX_N, &n)) {
        return;
    }
    if (!dataset_create(&data, n)) {
        printf("Ошибка: не хватило памяти.\n");
        return;
    }
    generate_data(&data);
    if (save_data(DATA_FILE, &data)) {
        printf("Данные сохранены в %s\n", DATA_FILE);
    } else {
        printf("Ошибка: не удалось записать %s\n", DATA_FILE);
    }
    dataset_free(&data);
}

static void sort_data(void)
{
    DataSet data;
    char error[160];

    if (!load_data(DATA_FILE, &data, error, sizeof(error))) {
        printf("Ошибка: %s\n", error);
        return;
    }
    if (data.n > 10000) {
        printf("Массив большой, подождите...\n");
        fflush(stdout);
    }
    run_all_sorts(&data, REPORT_FILE);
    dataset_free(&data);
}

static void show_report(void)
{
    FILE *f = fopen(REPORT_FILE, "r");
    if (f == NULL) {
        printf("Отчета еще нет: сначала выберите пункт 2.\n");
        return;
    }
    int c;
    while ((c = fgetc(f)) != EOF) {
        putchar(c);
    }
    fclose(f);
}

int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); /* чтобы в Windows читались русские буквы */
#endif
    srand((unsigned)time(NULL));

    for (;;) {
        int choice;

        print_menu();
        if (!ask_number("Ваш выбор: ", 0, 3, &choice) || choice == 0) {
            break;
        }
        if (choice == 1) {
            create_data();
        } else if (choice == 2) {
            sort_data();
        } else {
            show_report();
        }
    }
    printf("До свидания!\n");
    return 0;
}
