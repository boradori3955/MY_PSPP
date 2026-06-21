#ifndef CSV_PARSER_H
#define CSV_PARSER_H

#include "dataset.h"

// 성공하면 0, 파일을 열 수 없으면 -1을 반환한다.
int parse_csv(Dataset *dataset, const char *filename);

#endif