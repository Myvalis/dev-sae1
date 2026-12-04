@echo off
cd exe 

g++ ..\code\wordle.cpp -o wordle                                              
g++ ..\code\pendu.cpp -o pendu  
g++ ..\code\puissance4.cpp -o puissance4
g++ ..\code\demineur.cpp -o demineur

cd ..

g++ .\code\menu.cpp .\code\othello.cpp .\code\tic_tac_toe_stack.cpp -o SaeDev1

echo Les codes ont fini de compiler :3c
echo Pour lancer le jeu : SaeDev1.exe

pause
