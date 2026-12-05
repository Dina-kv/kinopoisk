#ifndef MOVIE_H
#define MOVIE_H

#define DLINA_NAZVANIYA 100

typedef struct {
    char nazvanie[DLINA_NAZVANIYA];
    int god;
    float reiting;
} Film;

void zagruzit_iz_fayla(const char* imya_fayla, Film** filmy, int* kolichestvo);
void sohranit_v_fayl(const char* imya_fayla, Film* filmy, int kolichestvo);
void vyvesti_filmy(Film* filmy, int kolichestvo);
void dobavit_film(Film** filmy, int* kolichestvo);
void udalit_film(Film** filmy, int* kolichestvo);
void redaktirovat_film(Film* filmy, int kolichestvo);
void poisk_filmov(Film* filmy, int kolichestvo);

#endif
