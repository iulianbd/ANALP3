/**
 *
 * Descripcion: Implementation of function that generate permutations
 *
 * File: permutations.c
 * Autor: Carlos Aguirre
 * Version: 1.1
 * Fecha: 21-09-2019
 *
 */

#include <stdlib.h>
#include "permutations.h"

void swap(int *a, int *b)
{
  int temp;

  if (a == NULL || b == NULL) {
    return;
  }

  temp = *a;
  *a = *b;
  *b = temp;
}

int random_num(int inf, int sup)
{
  if (inf < 0 || inf > sup) {
    return ERR;
  }

  return inf + rand() % (sup - inf + 1);
}

int* generate_perm(int N)
{
  int i, j;
  int *perm;

  if (N <= 0) {
    return NULL;
  }

  perm = (int *) malloc(N * sizeof(int));
  if (perm == NULL) {
    return NULL;
  }

  for (i = 0; i < N; i++) {
    perm[i] = i + 1;
  }

  for (i = 0; i < N; i++) {
    j = random_num(i, N - 1);
    if (j == ERR) {
      free(perm);
      return NULL;
    }
    swap(&perm[i], &perm[j]);
  }

  return perm;
}

int* generate_permutation(int size)
{
  return generate_perm(size);
}

int** generate_permutations(int n_perms, int N)
{
  int i, j;
  int **perms;

  if (n_perms <= 0 || N <= 0) {
    return NULL;
  }

  perms = (int **) malloc(n_perms * sizeof(int *));
  if (perms == NULL) {
    return NULL;
  }

  for (i = 0; i < n_perms; i++) {
    perms[i] = generate_permutation(N);
    if (perms[i] == NULL) {
      for (j = 0; j < i; j++) {
        free(perms[j]);
      }
      free(perms);
      return NULL;
    }
  }

  return perms;
}