
#include <stdlib.h>
#include "common.h"

SortStats new_stats(void)
{
    SortStats stats = {0, 0, 1};
    return stats;
}

int is_greater(int x, int y, SortStats *stats)
{
    stats->comparisons++;
    return x > y;
}

void swap_items(int *x, int *y, SortStats *stats)
{
    int tmp = *x;
    *x = *y;
    *y = tmp;
    stats->swaps++;
}

int dataset_create(DataSet *data, int n)
{
    data->n = n;
    data->random = malloc(n * sizeof(int));
    data->reversed = malloc(n * sizeof(int));
    data->almost_sorted = malloc(n * sizeof(int));
    if (data->random == NULL || data->reversed == NULL || data->almost_sorted == NULL) {
        dataset_free(data);
        return 0;
    }
    return 1;
}

void dataset_free(DataSet *data)
{
    free(data->random);
    free(data->reversed);
    free(data->almost_sorted);
    data->random = NULL;
    data->reversed = NULL;
    data->almost_sorted = NULL;
    data->n = 0;
}
