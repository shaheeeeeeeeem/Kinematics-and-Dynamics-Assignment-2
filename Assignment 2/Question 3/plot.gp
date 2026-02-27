set terminal pngcairo size 1200,800 enhanced font "Arial,12"
set output "polynomial_plot.png"

set title "Zero Crossings of the Polynomial"
set xlabel "x"
set ylabel "f(x)"
set grid

set xzeroaxis linewidth 2
set yzeroaxis linewidth 2

set xrange [-5:5]
set yrange [-2500:2500]

plot "data.dat" using 1:2 with lines lw 2 title "f(x)"

set output
set terminal qt