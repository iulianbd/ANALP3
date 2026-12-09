set grid
set terminal pngcairo size 900,600 noenhanced font 'Verdana,10'
set xrange [500:10500]
set yrange [0:*]
set format y "%.1e"
set key left top
set xlabel 'Tamano del diccionario (N)'
set ylabel 'Tiempo medio de busqueda (segundos)'
set fit quiet

# =========================================================================
# 1. Generador uniforme - Diccionarios ordenados
# =========================================================================
u_ol_a = 1e-9; u_ol_b = 1e-8
u_ob_a = 1e-9; u_ob_b = 1e-8
u_oa_a = 1e-9; u_oa_b = 1e-8

f_uol(x) = u_ol_a * x + u_ol_b
f_uob(x) = u_ob_a * log(x) + u_ob_b
f_uoa(x) = u_oa_a * x + u_oa_b

fit f_uol(x) 'unif_ord_lin.log'  using 1:2 via u_ol_a, u_ol_b
fit f_uob(x) 'unif_ord_bin.log'  using 1:2 via u_ob_a, u_ob_b
fit f_uoa(x) 'unif_ord_auto.log' using 1:2 via u_oa_a, u_oa_b

set output 'grafica_1_unif_ord.png'
set title 'Generador Uniforme - Diccionarios Ordenados'
plot 'unif_ord_lin.log'  using 1:2 with points pt 7 ps 1.2 lc rgb "#cc0000" title 'Lineal', \
     f_uol(x) with lines lw 2 lc rgb "#cc0000" title sprintf('Ajuste Lineal: %.2e*N %+.2e', u_ol_a, u_ol_b), \
     'unif_ord_auto.log' using 1:2 with points pt 5 ps 1.2 lc rgb "#009900" title 'Autoorganizada', \
     f_uoa(x) with lines lw 2 dt 2 lc rgb "#009900" title sprintf('Ajuste Auto: %.2e*N %+.2e', u_oa_a, u_oa_b), \
     'unif_ord_bin.log'  using 1:2 with points pt 9 ps 1.2 lc rgb "#0000ff" title 'Binaria', \
     f_uob(x) with lines lw 2 lc rgb "#0000ff" title sprintf('Ajuste Binaria: %.2e*ln(N) %+.2e', u_ob_a, u_ob_b)

# =========================================================================
# 2. Generador uniforme - Diccionarios no ordenados
# =========================================================================
u_nl_a = 1e-9; u_nl_b = 1e-8
u_na_a = 1e-9; u_na_b = 1e-8

f_unl(x) = u_nl_a * x + u_nl_b
f_una(x) = u_na_a * x + u_na_b

fit f_unl(x) 'unif_noord_lin.log'  using 1:2 via u_nl_a, u_nl_b
fit f_una(x) 'unif_noord_auto.log' using 1:2 via u_na_a, u_na_b

set output 'grafica_2_unif_noord.png'
set title 'Generador Uniforme - Diccionarios No Ordenados'
plot 'unif_noord_lin.log'  using 1:2 with points pt 7 ps 1.2 lc rgb "#cc0000" title 'Lineal', \
     f_unl(x) with lines lw 2 lc rgb "#cc0000" title sprintf('Ajuste Lineal: %.2e*N %+.2e', u_nl_a, u_nl_b), \
     'unif_noord_auto.log' using 1:2 with points pt 5 ps 1.2 lc rgb "#009900" title 'Autoorganizada', \
     f_una(x) with lines lw 2 dt 2 lc rgb "#009900" title sprintf('Ajuste Auto: %.2e*N %+.2e', u_na_a, u_na_b)

# =========================================================================
# 3. Generador potencial - Diccionarios ordenados (alpha=1.5 => O(sqrt(N)))
# =========================================================================
p_ol_a = 5e-10; p_ol_b = 2e-8
p_ob_a = 3e-9;  p_ob_b = 1e-8
p_oa_a = 5e-10; p_oa_b = 2e-8

f_pol(x) = p_ol_a * sqrt(x) + p_ol_b
f_pob(x) = p_ob_a * log(x) + p_ob_b
f_poa(x) = p_oa_a * sqrt(x) + p_oa_b

fit f_pol(x) 'pot_ord_lin.log'  using 1:2 via p_ol_a, p_ol_b
fit f_pob(x) 'pot_ord_bin.log'  using 1:2 via p_ob_a, p_ob_b
fit f_poa(x) 'pot_ord_auto.log' using 1:2 via p_oa_a, p_oa_b

set output 'grafica_3_pot_ord.png'
set title 'Generador Potencial - Diccionarios Ordenados'
plot 'pot_ord_lin.log'  using 1:2 with points pt 7 ps 1.2 lc rgb "#cc0000" title 'Lineal', \
     f_pol(x) with lines lw 2 lc rgb "#cc0000" title sprintf('Ajuste Lineal: %.2e*sqrt(N) %+.2e', p_ol_a, p_ol_b), \
     'pot_ord_auto.log' using 1:2 with points pt 5 ps 1.2 lc rgb "#009900" title 'Autoorganizada', \
     f_poa(x) with lines lw 2 dt 2 lc rgb "#009900" title sprintf('Ajuste Auto: %.2e*sqrt(N) %+.2e', p_oa_a, p_oa_b), \
     'pot_ord_bin.log'  using 1:2 with points pt 9 ps 1.2 lc rgb "#0000ff" title 'Binaria', \
     f_pob(x) with lines lw 2 lc rgb "#0000ff" title sprintf('Ajuste Binaria: %.2e*ln(N) %+.2e', p_ob_a, p_ob_b)

# =========================================================================
# 4. Generador potencial - Diccionarios no ordenados
# =========================================================================
p_nl_a = 1e-9; p_nl_b = 1e-8
p_na_a = 1e-9; p_na_b = 1e-8

f_pnl(x) = p_nl_a * x + p_nl_b
f_pna(x) = p_na_a * x + p_na_b

fit f_pnl(x) 'pot_noord_lin.log'  using 1:2 via p_nl_a, p_nl_b
fit f_pna(x) 'pot_noord_auto.log' using 1:2 via p_na_a, p_na_b

set output 'grafica_4_pot_noord.png'
set title 'Generador Potencial - Diccionarios No Ordenados'
plot 'pot_noord_lin.log'  using 1:2 with points pt 7 ps 1.2 lc rgb "#cc0000" title 'Lineal', \
     f_pnl(x) with lines lw 2 lc rgb "#cc0000" title sprintf('Ajuste Lineal: %.2e*N %+.2e', p_nl_a, p_nl_b), \
     'pot_noord_auto.log' using 1:2 with points pt 5 ps 1.2 lc rgb "#009900" title 'Autoorganizada', \
     f_pna(x) with lines lw 2 dt 2 lc rgb "#009900" title sprintf('Ajuste Auto: %.2e*N %+.2e', p_na_a, p_na_b)

# =========================================================================
# 5. Generador gausiano - Diccionarios ordenados
# =========================================================================
g_ol_a = 1e-9; g_ol_b = 1e-8
g_ob_a = 1e-9; g_ob_b = 1e-8
g_oa_a = 1e-9; g_oa_b = 1e-8

f_gol(x) = g_ol_a * x + g_ol_b
f_gob(x) = g_ob_a * log(x) + g_ob_b
f_goa(x) = g_oa_a * x + g_oa_b

fit f_gol(x) 'gaus_ord_lin.log'  using 1:2 via g_ol_a, g_ol_b
fit f_gob(x) 'gaus_ord_bin.log'  using 1:2 via g_ob_a, g_ob_b
fit f_goa(x) 'gaus_ord_auto.log' using 1:2 via g_oa_a, g_oa_b

set output 'grafica_5_gaus_ord.png'
set title 'Generador Gausiano - Diccionarios Ordenados'
plot 'gaus_ord_lin.log'  using 1:2 with points pt 7 ps 1.2 lc rgb "#cc0000" title 'Lineal', \
     f_gol(x) with lines lw 2 lc rgb "#cc0000" title sprintf('Ajuste Lineal: %.2e*N %+.2e', g_ol_a, g_ol_b), \
     'gaus_ord_auto.log' using 1:2 with points pt 5 ps 1.2 lc rgb "#009900" title 'Autoorganizada', \
     f_goa(x) with lines lw 2 dt 2 lc rgb "#009900" title sprintf('Ajuste Auto: %.2e*N %+.2e', g_oa_a, g_oa_b), \
     'gaus_ord_bin.log'  using 1:2 with points pt 9 ps 1.2 lc rgb "#0000ff" title 'Binaria', \
     f_gob(x) with lines lw 2 lc rgb "#0000ff" title sprintf('Ajuste Binaria: %.2e*ln(N) %+.2e', g_ob_a, g_ob_b)

# =========================================================================
# 6. Generador gausiano - Diccionarios no ordenados
# =========================================================================
g_nl_a = 1e-9; g_nl_b = 1e-8
g_na_a = 1e-9; g_na_b = 1e-8

f_gnl(x) = g_nl_a * x + g_nl_b
f_gna(x) = g_na_a * x + g_na_b

fit f_gnl(x) 'gaus_noord_lin.log'  using 1:2 via g_nl_a, g_nl_b
fit f_gna(x) 'gaus_noord_auto.log' using 1:2 via g_na_a, g_na_b

set output 'grafica_6_gaus_noord.png'
set title 'Generador Gausiano - Diccionarios No Ordenados'
plot 'gaus_noord_lin.log'  using 1:2 with points pt 7 ps 1.2 lc rgb "#cc0000" title 'Lineal', \
     f_gnl(x) with lines lw 2 lc rgb "#cc0000" title sprintf('Ajuste Lineal: %.2e*N %+.2e', g_nl_a, g_nl_b), \
     'gaus_noord_auto.log' using 1:2 with points pt 5 ps 1.2 lc rgb "#009900" title 'Autoorganizada', \
     f_gna(x) with lines lw 2 dt 2 lc rgb "#009900" title sprintf('Ajuste Auto: %.2e*N %+.2e', g_na_a, g_na_b)