/* Модуль 4: пирамидальная, подсчетом, поразрядная, чтение data.txt, таблица результатов, столбики и report.txt */
#ifndef MODULE4_H
#define MODULE4_H

#include <stddef.h>
#include "common.h"

#define MAX_N 50000
#define MAX_COUNT_VALUE 10000000

SortStats heap_sort(int *a, int n);
SortStats counting_sort(int *a, int n);
SortStats radix_sort(int *a, int n);

int load_data(const char *filename, DataSet *data, char *error, size_t error_size);

int run_all_sorts(const DataSet *data, const char *report_name);

#endif
