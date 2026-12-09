#include <stdio.h>
#include <stdlib.h>
#include "search.h"
#include "times.h"

static void run_experiment(pfunc_search method, char order, char* file,
                           int min_size, int max_size, int size_incr,
                           int n_perms, pfunc_key_generator generator,
                           int n_keys)
{
  printf("Generando %s...\n", file);
  fflush(stdout);

  if (generate_search_times(method, order, file, min_size, max_size,
                            size_incr, n_perms, generator, n_keys) == ERR) {
    fprintf(stderr, "Error generando %s\n", file);
    exit(EXIT_FAILURE);
  }
}

int main(void)
{
  int min_size = 1000;
  int max_size = 10000;
  int size_incr = 1000;
  int n_perms = 100;
  int n_keys = 10000;

  srand(12345);

  /* 1. Generador uniforme - Diccionario ordenado */
  run_experiment(lin_search, SORTED, "unif_ord_lin.log",
                 min_size, max_size, size_incr, n_perms, uniform_key_generator, n_keys);
  run_experiment(bin_search, SORTED, "unif_ord_bin.log",
                 min_size, max_size, size_incr, n_perms, uniform_key_generator, n_keys);
  run_experiment(lin_auto_search, SORTED, "unif_ord_auto.log",
                 min_size, max_size, size_incr, n_perms, uniform_key_generator, n_keys);

  /* 2. Generador uniforme - Diccionario no ordenado */
  run_experiment(lin_search, NOT_SORTED, "unif_noord_lin.log",
                 min_size, max_size, size_incr, n_perms, uniform_key_generator, n_keys);
  run_experiment(lin_auto_search, NOT_SORTED, "unif_noord_auto.log",
                 min_size, max_size, size_incr, n_perms, uniform_key_generator, n_keys);

  /* 3. Generador potencial - Diccionario ordenado */
  run_experiment(lin_search, SORTED, "pot_ord_lin.log",
                 min_size, max_size, size_incr, n_perms, potential_key_generator, n_keys);
  run_experiment(bin_search, SORTED, "pot_ord_bin.log",
                 min_size, max_size, size_incr, n_perms, potential_key_generator, n_keys);
  run_experiment(lin_auto_search, SORTED, "pot_ord_auto.log",
                 min_size, max_size, size_incr, n_perms, potential_key_generator, n_keys);

  /* 4. Generador potencial - Diccionario no ordenado */
  run_experiment(lin_search, NOT_SORTED, "pot_noord_lin.log",
                 min_size, max_size, size_incr, n_perms, potential_key_generator, n_keys);
  run_experiment(lin_auto_search, NOT_SORTED, "pot_noord_auto.log",
                 min_size, max_size, size_incr, n_perms, potential_key_generator, n_keys);

  /* 5. Generador gausiano - Diccionario ordenado */
  run_experiment(lin_search, SORTED, "gaus_ord_lin.log",
                 min_size, max_size, size_incr, n_perms, gaussian_key_generator, n_keys);
  run_experiment(bin_search, SORTED, "gaus_ord_bin.log",
                 min_size, max_size, size_incr, n_perms, gaussian_key_generator, n_keys);
  run_experiment(lin_auto_search, SORTED, "gaus_ord_auto.log",
                 min_size, max_size, size_incr, n_perms, gaussian_key_generator, n_keys);

  /* 6. Generador gausiano - Diccionario no ordenado */
  run_experiment(lin_search, NOT_SORTED, "gaus_noord_lin.log",
                 min_size, max_size, size_incr, n_perms, gaussian_key_generator, n_keys);
  run_experiment(lin_auto_search, NOT_SORTED, "gaus_noord_auto.log",
                 min_size, max_size, size_incr, n_perms, gaussian_key_generator, n_keys);

  printf("Todos los experimentos han finalizado correctamente.\n");
  return 0;
}