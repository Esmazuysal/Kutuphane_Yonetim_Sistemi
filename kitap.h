
#ifndef KITAP_H
#define KITAP_H

#define MAX_KITAP 1000

typedef struct {
    char isbn[20];
    char ad[50];
    char yazar[50];
    char kategori[30];
    int adet;
} Kitap;

extern Kitap kitaplar[];
extern int kitapSayisi;

void kitapEkle();
void kitapGuncelle();
void kitapSil();
void kitapAra();
void kitapOduncAl(char* kullanici);
void kitapIadeEt(char* kullanici);
void uzerimdekiKitaplar(char* kullanici);
void gecikmeleriKontrolEt();

#endif
