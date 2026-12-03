#include <stdio.h>
#include "symulacja.h"

int main(){
    skrzyzowanie_t skrzyzowanie;
    lista_zdarzen_t lista_zdarzen;
    inicjalizujZdarzenia(&lista_zdarzen);
    
    FILE* scenariusz = fopen("scenariusz.txt", "r");

    
    if(scenariusz == NULL){
        printf("Wczytanie scenariusza nie powiodło się!");
        zwolnijZdarzenia(&lista_zdarzen);
        return 1;
    }
    if(wczytajScenariusz(scenariusz, &lista_zdarzen)){
        printf("Wczytanie scenariusza powiodło się!");
    }else{
        printf("Wczytanie scenariusza nie powiodło się!");
        zwolnijZdarzenia(&lista_zdarzen);
        fclose(scenariusz);
        return 1;
    }
    fclose(scenariusz);
    return 0;
}