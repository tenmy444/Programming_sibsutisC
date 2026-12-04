
#ifndef MODULE1_H
#define MODULE1_H

#include "common.h"


void generate_data(DataSet *data);


int save_data(const char *filename, const DataSet *data);

SortStats bubble_sort(int *a, int n);
SortStats selection_sort(int *a, int n);
SortStats insertion_sort(int *a, int n);

#endif
