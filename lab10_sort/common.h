
#ifndef COMMON_H
#define COMMON_H


typedef struct {
    long long comparisons; 
    long long swaps;       
    int ok;                
} SortStats;


typedef struct {
    int n;
    int *random;        
    int *reversed;      
    int *almost_sorted; 
} DataSet;


typedef SortStats (*SortFunction)(int *a, int n);


SortStats new_stats(void);


int is_greater(int x, int y, SortStats *stats);


void swap_items(int *x, int *y, SortStats *stats);


int dataset_create(DataSet *data, int n);

void dataset_free(DataSet *data);

#endif
