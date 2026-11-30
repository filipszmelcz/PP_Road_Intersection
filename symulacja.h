#define SYMULACJA_H

struct pojazd_t{
    int id;
    int krokPojawienia;
};

struct kolejka_t{
    pojazd_t* pojazdy;
    int liczbaPojazdow;
    int pojemnosc;
};

enum kierunek_t{
    POLNOC,
    POLUDNIE,
    WSCHOD,
    ZACHOD
};

enum faza_t{
    FAZA_POLNOC_POLUDNIE,
    FAZA_WSCHOD_ZACHOD
};

struct sygnalizacja_t{
    faza_t aktualnaFaza;
    int czasTrwaniaFazy;
    int licznik;
};

struct skrzyzowanie_t{
    kolejka_t polnoc;
    kolejka_t poludnie;
    kolejka_t wschod;
    kolejka_t zachod;

    sygnalizacja_t sygnalizacja;

    int aktualnyKrok;
    int liczbaObsluzonych;
};

void inicjalizujKolejke(kolejka_t* kolejka);
int dodajPojazd(kolejka_t* kolejka, pojazd_t pojazd);
void usunPojazd(kolejka_t* kolejka);
void zwolnijKolejke(kolejka_t* kolejka);
void inicjalizujSkrzyzowanie(skrzyzowanie_t* skrzyzowanie, int czasTrwaniaFazy);
void zwolnijSkrzyzowanie(skrzyzowanie_t* skrzyzowanie);
void aktualizujSygnalizacje(sygnalizacja_t* sygnalizacja);
