#include <stdlib.h>
#include "module3.h"

SortStats shell_sort(int *a, int n)
{
    SortStats stats = new_stats();

    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int key = a[i];
            int j = i;
            while (j >= gap && is_greater(a[j - gap], key, &stats)) {
                a[j] = a[j - gap];
                stats.swaps++;
                j -= gap;
            }
            a[j] = key;
        }
    }
    return stats;
}

static void quick_part(int *a, int left, int right, SortStats *stats)
{
    while (left < right) {
        int pivot = a[left + (right - left) / 2];
        int i = left;
        int j = right;

        while (i <= j) {
            while (is_greater(pivot, a[i], stats)) { /* a[i] < pivot */
                i++;
            }
            while (is_greater(a[j], pivot, stats)) { /* a[j] > pivot */
                j--;
            }
            if (i <= j) {
                if (i < j) {
                    swap_items(&a[i], &a[j], stats);
                }
                i++;
                j--;
            }
        }

        if (j - left < right - i) {
            quick_part(a, left, j, stats);
            left = i;
        } else {
            quick_part(a, i, right, stats);
            right = j;
        }
    }
}

SortStats quick_sort(int *a, int n)
{
    SortStats stats = new_stats();
    quick_part(a, 0, n - 1, &stats);
    return stats;
}

static void merge_part(int *a, int *tmp, int left, int right, SortStats *stats)
{
    if (right - left < 2) {
        return;
    }

    int mid = left + (right - left) / 2;
    merge_part(a, tmp, left, mid, stats);
    merge_part(a, tmp, mid, right, stats);

    int i = left;
    int j = mid;
    int k = left;

    while (i < mid && j < right) {
        if (is_greater(a[i], a[j], stats)) {
            tmp[k++] = a[j++];
        } else {
            tmp[k++] = a[i++];
        }
    }
    while (i < mid) {
        tmp[k++] = a[i++];
    }
    while (j < right) {
        tmp[k++] = a[j++];
    }

    for (k = left; k < right; k++) {
        a[k] = tmp[k];
        stats->swaps++;
    }
}

SortStats merge_sort(int *a, int n)
{
    SortStats stats = new_stats();
    int *tmp = malloc(n * sizeof(int)); /* вспомогательный массив */

    if (tmp == NULL) {
        stats.ok = 0;
        return stats;
    }
    merge_part(a, tmp, 0, n, &stats);
    free(tmp);
    return stats;
}
