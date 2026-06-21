#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stats.h"
#include "parser.h"
#include "output.h"

int find_var_col(Dataset *dataset, const char *var_name) {
    for (int i = 0; i < dataset->num_vars; i++) {
        if (strcmp(dataset->vars[i].name, var_name) == 0) {
            return i;
        }
    }
    return -1;  // 못 찾으면 -1
}

void parser(TokenList *token_list, Dataset *dataset) {
    if (token_list->count == 0) return;

    if (strcmp(token_list->tokens[0], "DESCRIPTIVES") == 0) {
        // 선택할 수 있는 변수는 최대 dataset->num_vars개이다.
        int *selected_columns = malloc(dataset->num_vars * sizeof(int));
        int selected_count = 0;

        for (int i = 1; i < token_list->count; i++) {
            if (strcmp(token_list->tokens[i], ".") == 0) break;

            int col_index = find_var_col(dataset, token_list->tokens[i]);
            if (col_index == -1) {
                fprintf(stderr, "변수를 찾을 수 없어요: %s\n", token_list->tokens[i]);
                continue;
            }
            selected_columns[selected_count++] = col_index;
        }

        print_descriptives(dataset, selected_columns, selected_count);
        free(selected_columns);
    }
    else if (strcmp(token_list->tokens[0], "FREQUENCIES") == 0) {
        for (int i = 1; i < token_list->count; i++) {
            if (strcmp(token_list->tokens[i], ".") == 0) break;

            int col_index = find_var_col(dataset, token_list->tokens[i]);
            if (col_index == -1) {
                fprintf(stderr, "변수를 찾을 수 없어요: %s\n", token_list->tokens[i]);
                continue;
            }

            print_frequencies(dataset, col_index);
        }
    }
    else if (strcmp(token_list->tokens[0], "INDEPENDENT-T-TEST") == 0) {
        if (token_list->count < 3) {
            fprintf(stderr, "INDEPENDENT-T-TEST는 변수 두 개가 필요해요\n");
            return;
        }

        int group_col_index = find_var_col(dataset, token_list->tokens[1]);
        int value_col_index = find_var_col(dataset, token_list->tokens[2]);

        if (group_col_index == -1 || value_col_index == -1) {
            fprintf(stderr, "변수를 찾을 수 없어요\n");
            return;
        }
        double t_value, p_value;
        independent_t_test(dataset, group_col_index, value_col_index, &t_value, &p_value);

        print_independent_ttest(dataset, group_col_index, value_col_index, t_value, p_value);
    }
    else if (strcmp(token_list->tokens[0], "PAIRED-T-TEST") == 0) {
        if (token_list->count < 3) {
            fprintf(stderr, "PAIRED-T-TEST는 변수 두 개가 필요해요\n");
            return;
        }

        int first_col_index = find_var_col(dataset, token_list->tokens[1]);
        int second_col_index = find_var_col(dataset, token_list->tokens[2]);

        if (first_col_index == -1 || second_col_index == -1) {
            fprintf(stderr, "변수를 찾을 수 없어요\n");
            return;
        }
        double t_value, p_value;
        paired_t_test(dataset, first_col_index, second_col_index, &t_value, &p_value);

        print_paired_ttest(dataset, first_col_index, second_col_index, t_value, p_value);
    }
    else if (strcmp(token_list->tokens[0], "CHISQUARE") == 0) {
        if (token_list->count < 3) {
            fprintf(stderr, "CHISQUARE는 변수 두 개가 필요해요\n");
            return;
        }

        int row_var_col_index = find_var_col(dataset, token_list->tokens[1]);
        int col_var_col_index = find_var_col(dataset, token_list->tokens[2]);

        if (row_var_col_index == -1 || col_var_col_index == -1) {
            fprintf(stderr, "변수를 찾을 수 없어요\n");
            return;
        }
        double chi_sq, p_value;
        chi_square(dataset, row_var_col_index, col_var_col_index, &chi_sq, &p_value);

        print_chisquare(dataset, row_var_col_index, col_var_col_index, chi_sq, p_value);
    }
    else if (strcmp(token_list->tokens[0], "ANOVA") == 0) {
        if (token_list->count < 3) {
            fprintf(stderr, "ANOVA는 변수 두 개가 필요해요\n");
            return;
        }

        int group_col_index = find_var_col(dataset, token_list->tokens[1]);
        int value_col_index = find_var_col(dataset, token_list->tokens[2]);

        if (group_col_index == -1 || value_col_index == -1) {
            fprintf(stderr, "변수를 찾을 수 없어요\n");
            return;
        }
        double F_value, p_value;
        anova(dataset, group_col_index, value_col_index, &F_value, &p_value);

        print_anova(dataset, group_col_index, value_col_index, F_value, p_value);
    }
    else {
        printf("알 수 없는 명령어: %s\n", token_list->tokens[0]);
    }
}
