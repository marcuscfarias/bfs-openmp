#ifndef ARGS_H
#define ARGS_H

#include <stdbool.h>

/*
 * Converte o texto de um argumento da linha de comando em um lado de
 * grade válido (de 1 a EXAMPLE_GRID_MAX_SIDE).
 * Retorna false se o texto não for um número inteiro ou estiver fora
 * do intervalo; nesse caso, side não é alterado.
 */
bool args_parse_grid_side(const char *text, int *side);

#endif
