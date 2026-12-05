#ifndef SCENARIUSZ_H
#define SCENARIUSZ_H

#include "typy.h"
#include <cstdio>

void inicjalizujZdarzenia(lista_zdarzen_t* lista_zdarzen);
void zwolnijZdarzenia(lista_zdarzen_t* lista_zdarzen);
int dodajZdarzenie(lista_zdarzen_t* lista_zdarzen, zdarzenie_t zdarzenie);
int wczytajScenariusz(FILE *scenariusz, lista_zdarzen_t* lista_zdarzen);

#endif