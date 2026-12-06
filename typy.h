#ifndef TYPY_H
#define TYPY_H


enum etap_przejazdu_t
{
    W_KOLEJCE,
    NA_SRODKU,
    PO_DRUGIEJ_STRONIE
};

enum kierunek_t{
    POLNOC,
    POLUDNIE,
    WSCHOD,
    ZACHOD
};

struct pojazd_t{
    int id;
    int krokPojawienia;
    etap_przejazdu_t etap;
    kierunek_t kierunek;
};

struct kolejka_t{
    pojazd_t* pojazdy;
    int liczbaPojazdow;
    int pojemnosc;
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
    int obsluzonePolnoc;
    int obsluzonePoludnie;
    int obsluzoneWschod;
    int obsluzoneZachod;
    pojazd_t* pojazdyNaSkrzyzowaniu;
    int liczbaPojazdowNaSkrzyzowaniu;
    int pojemnoscPojazdowNaSkrzyzowaniu;
    int sumaCzasuOczekiwania;
    int maksymalnaKolejkaPolnoc;
    int maksymalnaKolejkaPoludnie;
    int maksymalnaKolejkaWschod;
    int maksymalnaKolejkaZachod;
};

struct zdarzenie_t{
    int krokPojawienia;
    kierunek_t kierunek;
};

struct lista_zdarzen_t{
    zdarzenie_t* zdarzenia;
    int liczbaZdarzen;
    int pojemnosc;
    int indeks;
};

#endif