#ifndef OUTPUT_H
#define OUTPUT_H

#include "dataset.h"

void print_separator(int name_width);
void print_header(int name_width);
void print_row(int name_width, char *name, double mean_value, double stddev_value, double min_value, double max_value, double median_value, double q1, double q2, double q3);
void print_descriptives(Dataset *dataset, int *column_indices, int column_count);
void print_frequencies(Dataset *dataset, int col_index);
void print_independent_ttest(Dataset *dataset, int group_col_index, int value_col_index, double t_value, double p_value);
void print_chisquare(Dataset *dataset, int row_var_col_index, int col_var_col_index, double chi_sq, double p_value);
void print_anova(Dataset *dataset, int group_col_index, int value_col_index, double F_value, double p_value);
void print_paired_ttest(Dataset *dataset, int first_col_index, int second_col_index, double t_value, double p_value);

#endif