#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kullanici.h"
#include "kitap.h"

#define KULLANICI_DOSYASI "dosyalar/kullanicilar.txt"

int kullaniciSayisi = 0;
Kullanici kullanicilar[100];

int girisYap(char *kullaniciAdi, char *rolu) {
    char girilenKullaniciAdi[50], girilenSifre[50];
    printf("Kullanýcý Adý: ");
    scanf("%s", girilenKullaniciAdi);
    printf("Þifre: ");
    scanf("%s", girilenSifre);

    // Admin kontrolü
    if (strcmp(girilenKullaniciAdi, "admin") == 0 && strcmp(girilenSifre, "admin123") == 0) {
        strcpy(kullaniciAdi, "admin");
        strcpy(rolu, "admin");
        return 1;
    }

    FILE *fp = fopen(KULLANICI_DOSYASI, "r");
    if (!fp) {
        printf("Kullanýcý dosyasý açýlamadý.\n");
        return 0;
    }

    Kullanici k;
    while (fscanf(fp, "%s %s", k.kullaniciAdi, k.sifre) == 2) {
        if (strcmp(girilenKullaniciAdi, k.kullaniciAdi) == 0 &&
            strcmp(girilenSifre, k.sifre) == 0) {
            strcpy(kullaniciAdi, k.kullaniciAdi);
            strcpy(rolu, "ogrenci"); // tüm kayýt olanlar öðrenci
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    printf("Giriþ baþarýsýz.\n");
    return 0;
}

void kayitOl() {
    Kullanici yeni;
    printf("Yeni kullanýcý adý: ");
    scanf("%s", yeni.kullaniciAdi);
    printf("Þifre: ");
    scanf("%s", yeni.sifre);
    // Rol sormaya gerek yok
    strcpy(yeni.rol, "ogrenci");

    FILE *fp = fopen(KULLANICI_DOSYASI, "a");
    if (!fp) {
        printf("Kullanýcý dosyasý açýlamadý.\n");
        return;
    }

    fprintf(fp, "%s %s\n", yeni.kullaniciAdi, yeni.sifre);  // rol yazmaya gerek yok
    fclose(fp);
    printf("Kullanýcý baþarýyla eklendi.\n");
}

void adminPaneli() {
    int secim;
    do {
        printf("\n=== Admin Paneli ===\n");
        printf("1. Yeni Kullanýcý Ekle\n");
        printf("2. Kitap Ekle\n");
        printf("3. Kitap Güncelle\n");
        printf("4. Kitap Sil\n");
        printf("5. Geciken Kitaplarý Kontrol Et\n");
        printf("6. Çýkýþ\n");
        printf("Seçiminiz: ");
        scanf("%d", &secim);

        switch (secim) {
            case 1:
                kayitOl();
                break;
            case 2:
                kitapEkle();
                break;
            case 3:
                kitapGuncelle();
                break;
            case 4:
                kitapSil();
                break;
            case 5:
                gecikmeleriKontrolEt();
                break;
            case 6:
                printf("Admin panelinden çýkýlýyor...\n");
                break;
            default:
                printf("Geçersiz seçim!\n");
        }
    } while (secim != 6);
}

void ogrenciPaneli(char* kullaniciAdi) {
    int secim;
    do {
        printf("\n=== Öðrenci Paneli ===\n");
        printf("1. Kitap Ara\n");
        printf("2. Kitap Ödünç Al\n");
        printf("3. Kitap Ýade Et\n");
        printf("4. Üzerimdeki Kitaplar\n");
        printf("5. Çýkýþ\n");
        printf("Seçiminiz: ");
        scanf("%d", &secim);

        switch (secim) {
            case 1:
                kitapAra();
                break;
            case 2:
                kitapOduncAl(kullaniciAdi);
                break;
            case 3:
                kitapIadeEt(kullaniciAdi);
                break;
            case 4:
                uzerimdekiKitaplar(kullaniciAdi);
                break;
            case 5:
                printf("Öðrenci panelinden çýkýlýyor...\n");
                break;
            default:
                printf("Geçersiz seçim!\n");
        }
    } while (secim != 5);
}

void sifremiUnuttum() {
    char kullaniciAdi[50];
    char yeniSifre[50];
    int bulundu = 0;

    printf("\n--- Þifremi Unuttum ---\n");
    printf("Kullanýcý adýnýzý girin: ");
    scanf("%s", kullaniciAdi);

    for (int i = 0; i < kullaniciSayisi; i++) {
        if (strcmp(kullanicilar[i].kullaniciAdi, kullaniciAdi) == 0) {
            bulundu = 1;
            printf("Yeni þifrenizi girin: ");
            scanf("%s", yeniSifre);
            strcpy(kullanicilar[i].sifre, yeniSifre);
            kullanicilariKaydet();
            printf("Þifre baþarýyla güncellendi.\n");
            break;
        }
    }

    if (!bulundu) {
        printf("Kullanýcý bulunamadý.\n");
    }
}

void kullanicilariKaydet() {
    FILE *fp = fopen(KULLANICI_DOSYASI, "w");
    if (!fp) {
        printf("Kullanýcý dosyasý yazýlamadý.\n");
        return;
    }

    for (int i = 0; i < kullaniciSayisi; i++) {
        fprintf(fp, "%s %s\n", kullanicilar[i].kullaniciAdi,
                              kullanicilar[i].sifre);
    }

    fclose(fp);
}

void kitaplariKaydet() {
    FILE *dosya = fopen("kitaplar.txt", "w");
    if (dosya == NULL) {
        printf("Kitap dosyasý kaydedilemedi.\n");
        return;
    }

    for (int i = 0; i < kitapSayisi; i++) {
        fprintf(dosya, "%s|%s|%s|%s|%d\n",
                kitaplar[i].isbn,
                kitaplar[i].ad,
                kitaplar[i].yazar,
                kitaplar[i].kategori,
                kitaplar[i].adet);
    }

    fclose(dosya);
}
void kullanicilariYukle() {
    FILE *fp = fopen(KULLANICI_DOSYASI, "r");
    if (!fp) {
        printf("Kullanýcý dosyasý açýlamadý.\n");
        return;
    }

    kullaniciSayisi = 0;
    while (fscanf(fp, "%s %s", kullanicilar[kullaniciSayisi].kullaniciAdi,
                                   kullanicilar[kullaniciSayisi].sifre) == 2) {
        strcpy(kullanicilar[kullaniciSayisi].rol, "ogrenci");
        kullaniciSayisi++;
    }

    fclose(fp);
}
