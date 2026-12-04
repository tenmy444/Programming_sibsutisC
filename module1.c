
#include <stdio.h>
#include <stdlib.h>
#include "module1.h"

void generate_data(DataSet *data)
{
    int n = data->n;

    for (int i = 0; i < n; i++) {
        data->random[i] = rand() % 10000;   
        data->reversed[i] = n - i;          
        data->almost_sorted[i] = i + 1;     
    }

    
    if (n > 1) {
        int changes = n / 20 + 1;
        for (int k = 0; k < changes; k++) {
            int i = rand() % (n - 1);
            int tmp = data->almost_sorted[i];
            data->almost_sorted[i] = data->almost_sorted[i + 1];
            data->almost_sorted[i + 1] = tmp;
        }
    }
}


static void write_row(FILE *f, const int *a, int n)
{
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d%c", a[i], i == n - 1 ? '\n' : ' ');
    }
}


int save_data(const char *filename, const DataSet *data)
{
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        return 0;
    }

    fprintf(f, "%d\n", data->n);
    write_row(f, data->random, data->n);
    write_row(f, data->reversed, data->n);
    write_row(f, data->almost_sorted, data->n);

    int failed = ferror(f);
    if (fclose(f) != 0) {
        failed = 1;
    }
    return !failed;
}


SortStats bubble_sort(int *a, int n)
{
    SortStats stats = new_stats();

    for (int pass = 0; pass < n - 1; pass++) {
        for (int i = 0; i < n - 1 - pass; i++) {
            if (is_greater(a[i], a[i + 1], &stats)) {
                swap_items(&a[i], &a[i + 1], &stats);
            }
        }
    }
    return stats;
}


SortStats selection_sort(int *a, int n)
{
    SortStats stats = new_stats();

    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if (is_greater(a[min], a[j], &stats)) {
                min = j;
            }
        }
        if (min != i) {
            swap_items(&a[i], &a[min], &stats);
        }
    }
    return stats;
}


SortStats insertion_sort(int *a, int n)
{
    SortStats stats = new_stats();

    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && is_greater(a[j], key, &stats)) {
            a[j + 1] = a[j];
            stats.swaps++;
            j--;
        }
        a[j + 1] = key;
    }
    return stats;
}
