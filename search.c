#include <stdlib.h>
#include "search.h"

PDICT init_dictionary(int size, char order)
{
  PDICT pdict;

  if (size <= 0 || (order != SORTED && order != NOT_SORTED)) {
    return NULL;
  }

  pdict = (PDICT) malloc(sizeof(DICT));
  if (pdict == NULL) {
    return NULL;
  }

  pdict->table = (int *) malloc((size_t)size * sizeof(int));
  if (pdict->table == NULL) {
    free(pdict);
    return NULL;
  }

  pdict->size = size;
  pdict->n_data = 0;
  pdict->order = order;

  return pdict;
}

void free_dictionary(PDICT pdict)
{
  if (pdict == NULL) {
    return;
  }

  if (pdict->table != NULL) {
    free(pdict->table);
  }

  free(pdict);
}

int insert_dictionary(PDICT pdict, int key)
{
  int u, j, a, ob = 0;

  if (pdict == NULL || pdict->table == NULL || pdict->n_data < 0 || pdict->n_data >= pdict->size) {
    return ERR;
  }

  if (pdict->order == NOT_SORTED) {
    pdict->table[pdict->n_data] = key;
    pdict->n_data++;
    return 0;
  }

  u = pdict->n_data;
  pdict->table[u] = key;
  pdict->n_data++;

  a = pdict->table[u];
  j = u - 1;
  while (j >= 0) {
    ob++;
    if (pdict->table[j] > a) {
      pdict->table[j + 1] = pdict->table[j];
      j--;
    } else {
      break;
    }
  }
  pdict->table[j + 1] = a;

  return ob;
}

int massive_insertion_dictionary(PDICT pdict, int *keys, int n_keys)
{
  int i, ret, total_ob = 0;

  if (pdict == NULL || keys == NULL || n_keys < 0) {
    return ERR;
  }

  for (i = 0; i < n_keys; i++) {
    ret = insert_dictionary(pdict, keys[i]);
    if (ret == ERR) {
      return ERR;
    }
    total_ob += ret;
  }

  return total_ob;
}

int search_dictionary(PDICT pdict, int key, int *ppos, pfunc_search method)
{
  if (pdict == NULL || pdict->table == NULL || ppos == NULL || method == NULL || pdict->n_data < 0) {
    return ERR;
  }

  if (pdict->n_data == 0) {
    *ppos = NOT_FOUND;
    return 0;
  }

  return method(pdict->table, 0, pdict->n_data - 1, key, ppos);
}

int bin_search(int *table, int F, int L, int key, int *ppos)
{
  int low, high, mid, ob = 0;

  if (table == NULL || ppos == NULL || F < 0 || L < F) {
    return ERR;
  }

  low = F;
  high = L;

  while (low <= high) {
    mid = low + (high - low) / 2;
    ob++;
    if (table[mid] == key) {
      *ppos = mid;
      return ob;
    }

    ob++;
    if (table[mid] < key) {
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }

  *ppos = NOT_FOUND;
  return ob;
}

int lin_search(int *table, int F, int L, int key, int *ppos)
{
  int i, ob = 0;

  if (table == NULL || ppos == NULL || F < 0 || L < F) {
    return ERR;
  }

  for (i = F; i <= L; i++) {
    ob++;
    if (table[i] == key) {
      *ppos = i;
      return ob;
    }
  }

  *ppos = NOT_FOUND;
  return ob;
}

int lin_auto_search(int *table, int F, int L, int key, int *ppos)
{
  int i, temp, ob = 0;

  if (table == NULL || ppos == NULL || F < 0 || L < F) {
    return ERR;
  }

  for (i = F; i <= L; i++) {
    ob++;
    if (table[i] == key) {
      if (i > F) {
        temp = table[i];
        table[i] = table[i - 1];
        table[i - 1] = temp;
        *ppos = i - 1;
      } else {
        *ppos = i;
      }
      return ob;
    }
  }

  *ppos = NOT_FOUND;
  return ob;
}