#ifndef KULLANICI_H
#define KULLANICI_H

typedef struct {
    char kullaniciAdi[50];
    char sifre[50];
    char rol[10];
} Kullanici;

extern Kullanici kullanicilar[];
extern int kullaniciSayisi;

int girisYap(char *kullaniciAdi, char *rolu);
void kayitOl();
void sifremiUnuttum();
void adminPaneli();
void ogrenciPaneli(char* kullaniciAdi);
void kullanicilariKaydet();
void kullanicilariYukle();

#endif
