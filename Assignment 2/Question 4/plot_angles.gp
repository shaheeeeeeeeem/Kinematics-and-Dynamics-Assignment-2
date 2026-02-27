set terminal pngcairo size 1200,800 enhanced font "Arial,12"
set output "angles_plot.png"

set title "Theta3 and Theta4 vs Theta2"
set xlabel "Theta2 (degrees)"
set ylabel "Angle (degrees)"
set grid

set xrange [0:360]

plot "angles.dat" using 1:2 with lines lw 2 title "Theta3", \
     "angles.dat" using 1:3 with lines lw 2 title "Theta4"

set output
set terminal qt