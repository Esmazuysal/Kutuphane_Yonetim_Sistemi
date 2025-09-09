#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kullanici.h"
#include "kitap.h"


void anaMenu() {
    int secim;
    char girenKullanici[50];
    char rolu[10];

    kitaplariYukle(); // kitap listesi yükleniyor
    kullanicilariYukle();

    while (1) {
        printf("\n===== ÜNÝVERSÝTE KÜTÜPHANE OTOMASYONU =====\n");
        printf("1. Giriþ Yap\n");
        printf("2. Kayýt Ol\n");
        printf("3. Þifremi Unuttum\n");
        printf("4. Çýkýþ\n");
        printf("Seçiminiz: ");
        scanf("%d", &secim);

        switch (secim) {
            case 1:
                if (girisYap(girenKullanici, rolu)) {
                    if (strcmp(rolu, "admin") == 0)
                        adminPaneli();
                    else
                        ogrenciPaneli(girenKullanici);
                }
                break;
            case 2:
                kayitOl();
                kullanicilariYukle();
                break;
            case 3:
                sifremiUnuttum();
                break;
            case 4:
                printf("Programdan çýkýlýyor...\n");
                kitaplariKaydet();
                exit(0);
            default:
                printf("Geçersiz seçim!\n");
        }
    }
}

int main() {
    anaMenu();
    return 0;
}
