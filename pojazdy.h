#ifndef POJAZDY_H
#define POJAZDY_H
#include "typy.h"

void inicjalizujKolejke(kolejka_t* kolejka);
void zwolnijKolejke(kolejka_t* kolejka);
int dodajPojazd(kolejka_t* kolejka, pojazd_t pojazd);
void usunPojazd(kolejka_t* kolejka);
int dodajPojazdDoKolejki(skrzyzowanie_t* skrzyzowanie, pojazd_t pojazd, kierunek_t kierunek);
int wprowadzPojazdNaSkrzyzowanie(skrzyzowanie_t* skrzyzowanie, pojazd_t pojazd);
void usunPojazdZeSkrzyzowania(skrzyzowanie_t* skrzyzowanie, int indeks);

#endif