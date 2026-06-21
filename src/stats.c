#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <gsl/gsl_statistics.h>
#include <gsl/gsl_cdf.h>
#include "stats.h"

double mean(Dataset *dataset, int col_index) {
    double sum = 0;
    for (int j = 0; j < dataset->num_cases; j++) {
        sum += dataset->cases[j].values[col_index];
    }
    return sum / dataset->num_cases;
}

double stddev(Dataset *dataset, int col_index) {
    double avg = mean(dataset, col_index);
    double sum = 0;
    for (int j = 0; j < dataset->num_cases; j++) {
        double diff = dataset->cases[j].values[col_index] - avg;
        sum += (diff * diff);
    }
    return sqrt(sum / dataset->num_cases);
}

double min_val(Dataset *dataset, int col_index) {
    double min = dataset->cases[0].values[col_index];
    for (int j = 1; j < dataset->num_cases; j++) {
        if (dataset->cases[j].values[col_index] < min) {
            min = dataset->cases[j].values[col_index];
        }
    }
    return min;
}

double max_val(Dataset *dataset, int col_index) {
    double max = dataset->cases[0].values[col_index];
    for (int j = 1; j < dataset->num_cases; j++) {
        if (dataset->cases[j].values[col_index] > max) {
            max = dataset->cases[j].values[col_index];
        }
    }
    return max;
}

int compare(const void *a, const void *b) {
    double da = *(double *)a;
    double db = *(double *)b;
    if (da < db) return -1;
    if (da > db) return 1;
    return 0;
}

double median(Dataset *dataset, int col_index) {
    int n = dataset->num_cases;

    double *tmp = malloc(n * sizeof(double));
    for (int j = 0; j < n; j++) {
        tmp[j] = dataset->cases[j].values[col_index];
    }

    qsort(tmp, n, sizeof(double), compare);

    double result;
    if (n % 2 == 0) {
        result = (tmp[n/2] + tmp[n/2 - 1]) / 2;  // 짝수일 때
    } else {
        result = tmp[n/2];  // 홀수일 때
    }

    free(tmp);
    return result;
}

void quartiles(Dataset *dataset, int col_index, double *q1, double *q2, double *q3) {
    int n = dataset->num_cases;

    double *tmp = malloc(n * sizeof(double));
    for (int j = 0; j < n; j++) {
        tmp[j] = dataset->cases[j].values[col_index];
    }

    qsort(tmp, n, sizeof(double), compare);

    *q1 = tmp[n/4];
    *q2 = tmp[n/2];
    *q3 = tmp[3*n/4];

    free(tmp);
}

FreqEntry *frequencies(Dataset *dataset, int col_index, int *out_size) {
    int n = dataset->num_cases;
    FreqEntry *freq = malloc(n * sizeof(FreqEntry));
    int size = 0;

    for (int j = 0; j < n; j++) {
        double val = dataset->cases[j].values[col_index];
        int found = 0;

        for (int k = 0; k < size; k++) {
            if (val == freq[k].value) {
                freq[k].count++;
                found = 1;
                break;
            }
        }

        if (!found) {
            freq[size].value = val;
            freq[size].count = 1;
            size++;
        }
    }

    *out_size = size;
    return freq;
}

double correlation(Dataset *dataset, int x_col_index, int y_col_index) {
    double mean_x = mean(dataset, x_col_index);
    double mean_y = mean(dataset, y_col_index);
    double std_x = stddev(dataset, x_col_index);
    double std_y = stddev(dataset, y_col_index);

    double sum = 0;
    for (int j = 0; j < dataset->num_cases; j++) {
        sum += (dataset->cases[j].values[x_col_index] - mean_x) * (dataset->cases[j].values[y_col_index] - mean_y);
    }

    return sum / (dataset->num_cases * std_x * std_y);
}

void independent_t_test(Dataset *dataset, int group_col_index, int value_col_index, double *t_value, double *p_value) {
    int n = dataset->num_cases;

    double distinct_group_values[2];
    int num_groups = 0;
    for (int j = 0; j < n && num_groups < 2; j++) {
        double group_value = dataset->cases[j].values[group_col_index];
        int found = 0;
        for (int k = 0; k < num_groups; k++) {
            if (distinct_group_values[k] == group_value) { found = 1; break; }
        }
        if (!found) distinct_group_values[num_groups++] = group_value;
    }

    double *group1_values = malloc(n * sizeof(double));
    double *group2_values = malloc(n * sizeof(double));
    int group1_size = 0, group2_size = 0;
    for (int j = 0; j < n; j++) {
        double group_value = dataset->cases[j].values[group_col_index];
        double measurement = dataset->cases[j].values[value_col_index];
        if (group_value == distinct_group_values[0]) group1_values[group1_size++] = measurement;
        else                                          group2_values[group2_size++] = measurement;
    }

    double group1_mean = gsl_stats_mean(group1_values, 1, group1_size);
    double group2_mean = gsl_stats_mean(group2_values, 1, group2_size);
    double group1_variance = gsl_stats_variance(group1_values, 1, group1_size);
    double group2_variance = gsl_stats_variance(group2_values, 1, group2_size);

    *t_value = (group1_mean - group2_mean) / sqrt(group1_variance/group1_size + group2_variance/group2_size);

    double df = (group1_variance/group1_size + group2_variance/group2_size) * (group1_variance/group1_size + group2_variance/group2_size)
              / ((group1_variance/group1_size)*(group1_variance/group1_size)/(group1_size-1)
                + (group2_variance/group2_size)*(group2_variance/group2_size)/(group2_size-1));
    *p_value = 2 * gsl_cdf_tdist_Q(fabs(*t_value), df);

    free(group1_values);
    free(group2_values);
}

void chi_square(Dataset *dataset, int row_var_col_index, int col_var_col_index, double *chi_sq, double *p_value) {
    int rows, cols;
    FreqEntry *row_categories = frequencies(dataset, row_var_col_index, &rows);
    FreqEntry *col_categories = frequencies(dataset, col_var_col_index, &cols);

    double **observed = malloc(rows * sizeof(double *));
    double **expected = malloc(rows * sizeof(double *));
    for (int i = 0; i < rows; i++) {
        observed[i] = calloc(cols, sizeof(double));
        expected[i] = calloc(cols, sizeof(double));
    }

    for (int k = 0; k < dataset->num_cases; k++) {
        double row_value = dataset->cases[k].values[row_var_col_index];
        double col_value = dataset->cases[k].values[col_var_col_index];
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (row_value == row_categories[i].value && col_value == col_categories[j].value) {
                    observed[i][j]++;
                }
            }
        }
    }

    int n = dataset->num_cases;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            expected[i][j] = (row_categories[i].count * col_categories[j].count) / (double)n;
        }
    }

    *chi_sq = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            double diff = observed[i][j] - expected[i][j];
            *chi_sq += (diff * diff) / expected[i][j];
        }
    }

    double df = (rows - 1) * (cols - 1);
    *p_value = gsl_cdf_chisq_Q(*chi_sq, df);

    for (int i = 0; i < rows; i++) {
        free(observed[i]);
        free(expected[i]);
    }
    free(observed);
    free(expected);
    free(row_categories);
    free(col_categories);
}

void anova(Dataset *dataset, int group_col_index, int value_col_index, double *F_value, double *p_value) {
    int num_groups;
    FreqEntry *groups = frequencies(dataset, group_col_index, &num_groups);

    double total_mean = mean(dataset, value_col_index);

    double ss_between = 0;
    for (int g = 0; g < num_groups; g++) {
        int group_n = 0;
        double group_sum = 0;
        for (int k = 0; k < dataset->num_cases; k++) {
            if (dataset->cases[k].values[group_col_index] == groups[g].value) {
                group_sum += dataset->cases[k].values[value_col_index];
                group_n++;
            }
        }
        double group_mean = group_sum / group_n;
        ss_between += group_n * (group_mean - total_mean) * (group_mean - total_mean);
    }

    double ss_within = 0;
    for (int g = 0; g < num_groups; g++) {
        double group_sum = 0;
        int group_n = 0;
        for (int k = 0; k < dataset->num_cases; k++) {
            if (dataset->cases[k].values[group_col_index] == groups[g].value) {
                group_sum += dataset->cases[k].values[value_col_index];
                group_n++;
            }
        }
        double group_mean = group_sum / group_n;
        for (int k = 0; k < dataset->num_cases; k++) {
            if (dataset->cases[k].values[group_col_index] == groups[g].value) {
                double diff = dataset->cases[k].values[value_col_index] - group_mean;
                ss_within += diff * diff;
            }
        }
    }

    int n = dataset->num_cases;
    double df_between = num_groups - 1;
    double df_within = n - num_groups;
    *F_value = (ss_between / df_between) / (ss_within / df_within);

    *p_value = gsl_cdf_fdist_Q(*F_value, df_between, df_within);

    free(groups);
}

void paired_t_test(Dataset *dataset, int first_col_index, int second_col_index, double *t_value, double *p_value) {
    int n = dataset->num_cases;

    double *diff = malloc(n * sizeof(double));
    for (int j = 0; j < n; j++) {
        diff[j] = dataset->cases[j].values[first_col_index] - dataset->cases[j].values[second_col_index];
    }

    double mean_diff = gsl_stats_mean(diff, 1, n);
    double std_diff = gsl_stats_sd(diff, 1, n);

    *t_value = mean_diff / (std_diff / sqrt(n));

    double df = n - 1;
    *p_value = 2 * gsl_cdf_tdist_Q(fabs(*t_value), df);

    free(diff);
}
