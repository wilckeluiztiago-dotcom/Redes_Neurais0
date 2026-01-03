set title 'Rota Otimizada TSP - Paraná' font ',14'
set xlabel 'Longitude'
set ylabel 'Latitude'
set grid
plot 'rota.dat' using 1:2 with lines lw 2 lc rgb 'blue' title 'Rota', \
     'rota.dat' using 1:2:3 with labels offset 0,1 font ',8' notitle, \
     'rota.dat' using 1:2 with points pt 7 ps 1.5 lc rgb 'red' notitle
pause -1
