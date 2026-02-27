set terminal pngcairo size 1200,800 enhanced font "Arial,12"
set output "coupler_plot.png"

set title "Coupler Curve (Alpha = 42 degrees)"
set xlabel "X (mm)"
set ylabel "Y (mm)"
set grid
set size ratio -1

plot "coupler.dat" using 1:2 with lines lw 2 title "Coupler Curve"

set output
set terminal qt