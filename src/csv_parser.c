#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "csv_parser.h"

int parse_csv(Dataset *dataset, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror(filename);
        return -1;
    }

    char line[1024];
    int is_header = 1;

    dataset->num_vars = 0;
    dataset->var_capacity = 8;
    dataset->vars = malloc(dataset->var_capacity * sizeof(Variable));
    dataset->num_cases = 0;
    dataset->case_capacity = 4;
    dataset->cases = malloc(dataset->case_capacity * sizeof(Case));

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (is_header) {
            // 헤더 파싱
            char *token = strtok(line, ",\n");
            while (token != NULL) {
                // 공간이 꽉 찼으면 realloc
                if (dataset->num_vars == dataset->var_capacity) {
                    dataset->var_capacity *= 2;
                    dataset->vars = realloc(dataset->vars,
                        dataset->var_capacity * sizeof(Variable));
                }
                Variable *var = &dataset->vars[dataset->num_vars];
                strncpy(var->name, token, sizeof(var->name) - 1);
                var->name[sizeof(var->name) - 1] = '\0';
                var->type = 'N'; // N: number, S: string
                dataset->num_vars++;
                token = strtok(NULL, ",\n");
            }
            is_header = 0;
        }
        else {
            // 데이터 파싱
            Case row;
            row.values = malloc(dataset->num_vars * sizeof(double));
            int field_index = 0;
            char *token = strtok(line, ",\n");
            while (token != NULL) {
                row.values[field_index] = atof(token);
                field_index++;
                token = strtok(NULL, ",\n");
            }
            row.num_values = field_index;
            // 공간이 꽉 찼으면 realloc
            if (dataset->num_cases == dataset->case_capacity) {
                dataset->case_capacity *= 2;
                dataset->cases = realloc(dataset->cases,
                    dataset->case_capacity * sizeof(Case));
            }
            dataset->cases[dataset->num_cases++] = row;
        }
    }

    fclose(fp);
    return 0;
}