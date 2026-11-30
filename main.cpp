#include <stdio.h>
#include "symulacja.h"

int main()
{
    skrzyzowanie_t skrzyzowanie;

    inicjalizujSkrzyzowanie(&skrzyzowanie, 5);

    printf("Aktualny krok: %d\n", skrzyzowanie.aktualnyKrok);
    if (skrzyzowanie.sygnalizacja.aktualnaFaza == FAZA_POLNOC_POLUDNIE){
        printf("Aktualna faza: POLNOC - POLUDNIE\n");    
    }
    else{
        printf("Aktualna faza: WSCHOD - ZACHOD\n"); 
    }
    
    printf("Pojazdy na polnocy: %d\n", skrzyzowanie.polnoc.liczbaPojazdow);

    zwolnijSkrzyzowanie(&skrzyzowanie);

    return 0;
}