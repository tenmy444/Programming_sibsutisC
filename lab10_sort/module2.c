/* Модуль 2: шейкерная, гномья и сортировка расческой */
#include "module2.h"

/* Шейкерная: пузырек в обе стороны по очереди */
SortStats shaker_sort(int *a, int n)
{
    SortStats stats = new_stats();
    int left = 0;
    int right = n - 1;

    while (left < right) {
        int last = left; /* место последнего обмена */

        /* слева направо: большие уходят в конец */
        for (int i = left; i < right; i++) {
            if (is_greater(a[i], a[i + 1], &stats)) {
                swap_items(&a[i], &a[i + 1], &stats);
                last = i;
            }
        }
        right = last; /* правее все уже на местах */

        /* справа налево: маленькие уходят в начало */
        last = right;
        for (int i = right; i > left; i--) {
            if (is_greater(a[i - 1], a[i], &stats)) {
                swap_items(&a[i - 1], &a[i], &stats);
                last = i;
            }
        }
        left = last;
    }
    return stats;
}

/* Гномья: идем вперед, пока порядок верный, иначе меняем и шагаем назад */
SortStats gnome_sort(int *a, int n)
{
    SortStats stats = new_stats();
    int i = 1;

    while (i < n) {
        if (i > 0 && is_greater(a[i - 1], a[i], &stats)) {
            swap_items(&a[i - 1], &a[i], &stats);
            i--;
        } else {
            i++;
        }
    }
    return stats;
}

/* Расческа: пузырек с большим шагом, шаг постепенно уменьшается до 1 */
SortStats comb_sort(int *a, int n)
{
    SortStats stats = new_stats();
    int gap = n;
    int swapped = 1;

    while (gap > 1 || swapped) {
        gap = (int)(gap / 1.247); /* стандартный коэффициент уменьшения */
        if (gap < 1) {
            gap = 1;
        }
        swapped = 0;
        for (int i = 0; i + gap < n; i++) {
            if (is_greater(a[i], a[i + gap], &stats)) {
                swap_items(&a[i], &a[i + gap], &stats);
                swapped = 1;
            }
        }
    }
    return stats;
}
