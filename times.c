#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "times.h"
#include "search.h"
#include "permutations.h"


static void free_search_resources(int** perms, PDICT* dicts, int* keys,
                                  int n_perms, int n_dicts_created)
{
  int i;

  if (keys != NULL) {
    free(keys);
  }

  if (dicts != NULL) {
    for (i = 0; i < n_dicts_created; i++) {
      if (dicts[i] != NULL) {
        free_dictionary(dicts[i]);
      }
    }
    free(dicts);
  }

  if (perms != NULL) {
    for (i = 0; i < n_perms; i++) {
      if (perms[i] != NULL) {
        free(perms[i]);
      }
    }
    free(perms);
  }
}

short average_search_time(pfunc_search method,
                          char order,
                          int size,
                          int n_perms,
                          pfunc_key_generator generator,
                          int n_keys,
                          PTIME_AA ptime)
{
  int i, j, pos, current_ob;
  int min_ob = 0, max_ob = 0;
  int first_search = 1;
  double total_ob = 0.0;
  double total_searches;
  int** perms = NULL;
  PDICT* dicts = NULL;
  int* keys = NULL;
  clock_t start, end;

  if (method == NULL || generator == NULL || ptime == NULL ||
      (order != SORTED && order != NOT_SORTED) ||
      size <= 0 || n_perms <= 0 || n_keys <= 0) {
    return ERR;
  }

  perms = generate_permutations(n_perms, size);
  if (perms == NULL) {
    return ERR;
  }

  dicts = (PDICT*) malloc(n_perms * sizeof(PDICT));
  if (dicts == NULL) {
    free_search_resources(perms, NULL, NULL, n_perms, 0);
    return ERR;
  }

  for (i = 0; i < n_perms; i++) {
    dicts[i] = init_dictionary(size, order);
    if (dicts[i] == NULL) {
      free_search_resources(perms, dicts, NULL, n_perms, i);
      return ERR;
    }
  }

  for (i = 0; i < n_perms; i++) {
    if (massive_insertion_dictionary(dicts[i], perms[i], size) == ERR) {
      free_search_resources(perms, dicts, NULL, n_perms, n_perms);
      return ERR;
    }
  }

  keys = (int*) malloc(n_keys * sizeof(int));
  if (keys == NULL) {
    free_search_resources(perms, dicts, NULL, n_perms, n_perms);
    return ERR;
  }

  generator(keys, n_keys, size);

  start = clock();
  if (start == (clock_t)-1) {
    free_search_resources(perms, dicts, keys, n_perms, n_perms);
    return ERR;
  }

  for (i = 0; i < n_perms; i++) {
    for (j = 0; j < n_keys; j++) {
      pos = NOT_FOUND;
      current_ob = search_dictionary(dicts[i], keys[j], &pos, method);
      if (current_ob == ERR || pos == NOT_FOUND) {
        free_search_resources(perms, dicts, keys, n_perms, n_perms);
        return ERR;
      }

      total_ob += (double)current_ob;
      if (first_search) {
        min_ob = current_ob;
        max_ob = current_ob;
        first_search = 0;
      } else {
        if (current_ob < min_ob) {
          min_ob = current_ob;
        }
        if (current_ob > max_ob) {
          max_ob = current_ob;
        }
      }
    }
  }

  end = clock();
  if (end == (clock_t)-1) {
    free_search_resources(perms, dicts, keys, n_perms, n_perms);
    return ERR;
  }

  total_searches = (double)n_perms * (double)n_keys;

  ptime->size = size;
  ptime->n_elems = n_perms * n_keys;
  ptime->time = ((double)(end - start) / (double)CLOCKS_PER_SEC) / total_searches;
  ptime->average_ob = total_ob / total_searches;
  ptime->min_ob = min_ob;
  ptime->max_ob = max_ob;

  free_search_resources(perms, dicts, keys, n_perms, n_perms);

  return OK;
}

short generate_search_times(pfunc_search method,
                            char order,
                            char* file,
                            int min_size,
                            int max_size,
                            int size_incr,
                            int n_perms,
                            pfunc_key_generator generator,
                            int n_keys)
{
  int n_times, i, size;
  PTIME_AA times = NULL;

  if (method == NULL || file == NULL || generator == NULL ||
      (order != SORTED && order != NOT_SORTED) ||
      min_size <= 0 || max_size < min_size || size_incr <= 0 ||
      n_perms <= 0 || n_keys <= 0) {
    return ERR;
  }

  n_times = ((max_size - min_size) / size_incr) + 1;

  times = (PTIME_AA) malloc(n_times * sizeof(TIME_AA));
  if (times == NULL) {
    return ERR;
  }

  for (i = 0, size = min_size; i < n_times; i++, size += size_incr) {
    if (average_search_time(method, order, size, n_perms,
                            generator, n_keys, &times[i]) == ERR) {
      free(times);
      return ERR;
    }
  }

  if (save_time_table(file, times, n_times) == ERR) {
    free(times);
    return ERR;
  }

  free(times);
  return OK;
}

short save_time_table(char* file, PTIME_AA ptime, int n_times)
{
  FILE* f = NULL;
  int i;

  if (!file || !ptime || n_times <= 0) {
    return ERR;
  }

  f = fopen(file, "w");
  if (!f) {
    return ERR;
  }

  for (i = 0; i < n_times; i++) {
    if (fprintf(f, "%d %e %f %d %d\n",
                ptime[i].size,
                ptime[i].time,
                ptime[i].average_ob,
                ptime[i].max_ob,
                ptime[i].min_ob) < 0) {
      fclose(f);
      return ERR;
    }
  }

  if (fclose(f) == EOF) {
    return ERR;
  }

  return OK;
}