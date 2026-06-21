#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"

// token_list.tokens 공간이 꽉 찼으면 두 배로 늘린다.
static void ensure_capacity(TokenList *token_list) {
    if (token_list->count == token_list->capacity) {
        token_list->capacity *= 2;
        token_list->tokens = realloc(token_list->tokens,
            token_list->capacity * sizeof(char *));
    }
}

TokenList lexer(const char *input) {
    TokenList token_list;
    token_list.count = 0;
    token_list.capacity = 16;
    token_list.tokens = malloc(token_list.capacity * sizeof(char *));

    char *input_copy = strdup(input);  // 원본 보호
    char *token = strtok(input_copy, " \t\n");  // 공백 또는 탭 또는 개행문자로 나누기
    while (token != NULL) {
        int token_len = strlen(token);
        if (token[token_len-1] == '.') {
            // 1. '.' 제거하고 앞부분 저장
            token[token_len-1] = '\0';
            if (token_len > 1) {
                ensure_capacity(&token_list);
                token_list.tokens[token_list.count++] = strdup(token);
            }
            // 2. '.' 자체를 토큰으로 저장
            ensure_capacity(&token_list);
            token_list.tokens[token_list.count++] = strdup(".");
        } else {
            ensure_capacity(&token_list);
            token_list.tokens[token_list.count++] = strdup(token);
        }
        token = strtok(NULL, " \t\n");
    }

    free(input_copy);  // 원본 복사본 해제
    return token_list;
}