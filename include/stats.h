#ifndef STATS_H
#define STATS_H

#include "dataset.h"

typedef struct {
    double value;
    int count;
} FreqEntry;

double mean(Dataset *dataset, int col_index);
double stddev(Dataset *dataset, int col_index);
double min_val(Dataset *dataset, int col_index);
double max_val(Dataset *dataset, int col_index);
double median(Dataset *dataset, int col_index);
void quartiles(Dataset *dataset, int col_index, double *q1, double *q2, double *q3);
FreqEntry *frequencies(Dataset *dataset, int col_index, int *out_size);
double correlation(Dataset *dataset, int x_col_index, int y_col_index);
void independent_t_test(Dataset *dataset, int group_col_index, int value_col_index, double *t_value, double *p_value);
void chi_square(Dataset *dataset, int row_var_col_index, int col_var_col_index, double *chi_sq, double *p_value);
void anova(Dataset *dataset, int group_col_index, int value_col_index, double *F_value, double *p_value);
void paired_t_test(Dataset *dataset, int first_col_index, int second_col_index, double *t_value, double *p_value);

#endif