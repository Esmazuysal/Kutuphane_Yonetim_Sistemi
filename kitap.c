#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "kitap.h"

#define KITAP_DOSYASI "dosyalar/kitaplar.txt"
#define ODUC_DOSYASI "dosyalar/odunc.txt"



Kitap kitaplar[MAX_KITAP];
int kitapSayisi = 0;

void kitaplariYukle() {
    FILE *fp = fopen(KITAP_DOSYASI, "r");
    if (!fp) return;
    while (fscanf(fp, "%[^;];%[^;];%[^;];%[^;];%d\n", kitaplar[kitapSayisi].isbn, kitaplar[kitapSayisi].ad,
                  kitaplar[kitapSayisi].yazar, kitaplar[kitapSayisi].kategori, &kitaplar[kitapSayisi].adet) == 5) {
        kitapSayisi++;
    }
    fclose(fp);
}


void kitapAra() {
    int secim;
    char aranan[100];
    int bulundu = 0;

    printf("\n--- Kitap Arama ---\n");
    printf("1. Kitap Adýna Göre\n");
    printf("2. Yazara Göre\n");
    printf("3. Kategoriye Göre\n");
    printf("Seçiminiz: ");
    scanf("%d", &secim);
    getchar();  // \n karakterini temizlemek için

    printf("Aranacak kelime: ");
    fgets(aranan, sizeof(aranan), stdin);
    aranan[strcspn(aranan, "\n")] = '\0';  // yeni satýrý sil

    printf("\n--- Arama Sonuçlarý ---\n");
    for (int i = 0; i < kitapSayisi; i++) {
        int esit = 0;
        switch (secim) {
            case 1:
                if (strstr(kitaplar[i].ad, aranan)) esit = 1;
                break;
            case 2:
                if (strstr(kitaplar[i].yazar, aranan)) esit = 1;
                break;
            case 3:
                if (strstr(kitaplar[i].kategori, aranan)) esit = 1;
                break;
            default:
                printf("Geçersiz seçim.\n");
                return;
        }

        if (esit) {
            printf("ISBN: %s | Ad: %s | Yazar: %s | Kategori: %s | Adet: %d\n",
                   kitaplar[i].isbn,
                   kitaplar[i].ad,
                   kitaplar[i].yazar,
                   kitaplar[i].kategori,
                   kitaplar[i].adet);
            bulundu = 1;
        }
    }

    if (!bulundu) {
        printf("Hiçbir sonuç bulunamadý.\n");
    }
}

void kitapSil() {
    char isbn[20];
    int bulundu = 0;

    printf("\n--- Kitap Silme ---\n");
    printf("Silmek istediðiniz kitabýn ISBN numarasýný girin: ");
    scanf("%s", isbn);

    for (int i = 0; i < kitapSayisi; i++) {
        if (strcmp(kitaplar[i].isbn, isbn) == 0) {
            bulundu = 1;
            // Kitabý diziden çýkar: kaydýr
            for (int j = i; j < kitapSayisi - 1; j++) {
                kitaplar[j] = kitaplar[j + 1];
            }
            kitapSayisi--;
            kitaplariKaydet();
            printf("Kitap baþarýyla silindi.\n");
            break;
        }
    }

    if (!bulundu) {
        printf("Belirtilen ISBN ile kitap bulunamadý.\n");
    }
}

void kitapGuncelle() {
    char isbn[20];
    int bulundu = 0;

    printf("\n--- Kitap Güncelleme ---\n");
    printf("Güncellemek istediðiniz kitabýn ISBN numarasýný girin: ");
    scanf("%s", isbn);

    for (int i = 0; i < kitapSayisi; i++) {
        if (strcmp(kitaplar[i].isbn, isbn) == 0) {
            bulundu = 1;
            printf("Yeni kitap adý: ");
            getchar(); // \n temizle
            fgets(kitaplar[i].ad, sizeof(kitaplar[i].ad), stdin);
            kitaplar[i].ad[strcspn(kitaplar[i].ad, "\n")] = '\0';

            printf("Yeni yazar adý: ");
            fgets(kitaplar[i].yazar, sizeof(kitaplar[i].yazar), stdin);
            kitaplar[i].yazar[strcspn(kitaplar[i].yazar, "\n")] = '\0';

            printf("Yeni kategori: ");
            fgets(kitaplar[i].kategori, sizeof(kitaplar[i].kategori), stdin);
            kitaplar[i].kategori[strcspn(kitaplar[i].kategori, "\n")] = '\0';

            printf("Yeni adet: ");
            scanf("%d", &kitaplar[i].adet);

            kitaplariKaydet();
            printf("Kitap bilgileri güncellendi.\n");
            break;
        }
    }

    if (!bulundu) {
        printf("Belirtilen ISBN ile kitap bulunamadý.\n");
    }
}

void kitapEkle() {
    if (kitapSayisi >= MAX_KITAP) {
        printf("Daha fazla kitap eklenemez. Limit doldu.\n");
        return;
    }

    printf("\n--- Yeni Kitap Ekleme ---\n");
    getchar(); // Önceki scanf'ten kalan \n'yi temizle

    printf("Kitap ISBN: ");
    fgets(kitaplar[kitapSayisi].isbn, sizeof(kitaplar[kitapSayisi].isbn), stdin);
    kitaplar[kitapSayisi].isbn[strcspn(kitaplar[kitapSayisi].isbn, "\n")] = '\0';

    // ISBN tekrar kontrolü
    for (int i = 0; i < kitapSayisi; i++) {
        if (strcmp(kitaplar[i].isbn, kitaplar[kitapSayisi].isbn) == 0) {
            printf("Bu ISBN ile zaten bir kitap var. Eklenemedi.\n");
            return;
        }
    }

    printf("Kitap Adý: ");
    fgets(kitaplar[kitapSayisi].ad, sizeof(kitaplar[kitapSayisi].ad), stdin);
    kitaplar[kitapSayisi].ad[strcspn(kitaplar[kitapSayisi].ad, "\n")] = '\0';

    printf("Yazar: ");
    fgets(kitaplar[kitapSayisi].yazar, sizeof(kitaplar[kitapSayisi].yazar), stdin);
    kitaplar[kitapSayisi].yazar[strcspn(kitaplar[kitapSayisi].yazar, "\n")] = '\0';

    printf("Kategori: ");
    fgets(kitaplar[kitapSayisi].kategori, sizeof(kitaplar[kitapSayisi].kategori), stdin);
    kitaplar[kitapSayisi].kategori[strcspn(kitaplar[kitapSayisi].kategori, "\n")] = '\0';

    printf("Adet: ");
    scanf("%d", &kitaplar[kitapSayisi].adet);

    kitapSayisi++;
    kitaplariKaydet();
    printf("Kitap baþarýyla eklendi!\n");
}
void kitapOduncAl(char* kullanici) {
    char arananIsbn[20];
    printf("Ödünç almak istediðiniz kitabýn ISBN numarasýný girin: ");
    scanf("%s", arananIsbn);

    for (int i = 0; i < kitapSayisi; i++) {
        if (strcmp(kitaplar[i].isbn, arananIsbn) == 0) {
            if (kitaplar[i].adet > 0) {
                kitaplar[i].adet--;

                 FILE *fp = fopen(ODUC_DOSYASI, "a");
                if (fp) {
                    time_t now = time(NULL);
                    struct tm* t = localtime(&now);

                    fprintf(fp, "%s|%s|%04d-%02d-%02d\n",
                            kullanici,
                            kitaplar[i].isbn,
                            t->tm_year + 1900,
                            t->tm_mon + 1,
                            t->tm_mday);

                    fclose(fp);
                    printf("Kitap ödünç alýndý.\n");
                } else {
                    printf("Ödünç kayýt dosyasý açýlamadý!\n");
                }
                return;
            } else {
                printf("Kitap stokta yok.\n");
                return;
            }
        }
    }
    printf("Kitap bulunamadý.\n");
}

void kitapIadeEt(char* kullanici) {
    char isbn[20];
    printf("Ýade etmek istediðiniz kitabýn ISBN'sini girin: ");
    scanf("%s", isbn);

    FILE *fp = fopen(ODUC_DOSYASI, "r");
    FILE *temp = fopen("dosyalar/temp.txt", "w");
    int bulundu = 0;

    if (!fp || !temp) {
        printf("Dosyalar açýlamadý!\n");
        return;
    }

    char satir[200], kadi[50], kisbn[20], tarih[20];
    while (fgets(satir, sizeof(satir), fp)) {
        sscanf(satir, "%[^|]|%[^|]|%s", kadi, kisbn, tarih);
        if (strcmp(kadi, kullanici) == 0 && strcmp(kisbn, isbn) == 0) {
            bulundu = 1;
            for (int i = 0; i < kitapSayisi; i++) {
                if (strcmp(kitaplar[i].isbn, isbn) == 0) {
                    kitaplar[i].adet++;
                    break;
                }
            }
        } else {
            fprintf(temp, "%s", satir);
        }
    }

    fclose(fp);
    fclose(temp);
    remove(ODUC_DOSYASI);
    rename("dosyalar/temp.txt", ODUC_DOSYASI);

    if (bulundu) {
        printf("Kitap baþarýyla iade edildi.\n");
    } else {
        printf("Ýade edilecek kitap bulunamadý.\n");
    }
}

void uzerimdekiKitaplar(char* kullanici) {
    FILE *fp = fopen(ODUC_DOSYASI, "r");
    if (!fp) {
        printf("Ödünç kayýt dosyasý açýlamadý.\n");
        return;
    }

    char satir[200], kadi[50], isbn[20], tarih[20];
    int bulundu = 0;
    printf("\n--- Üzerinizdeki Kitaplar ---\n");

    while (fgets(satir, sizeof(satir), fp)) {
        sscanf(satir, "%[^|]|%[^|]|%s", kadi, isbn, tarih);
        if (strcmp(kadi, kullanici) == 0) {
            bulundu = 1;
            printf("ISBN: %s - Ödünç Alýnma Tarihi: %s\n", isbn, tarih);
        }
    }

    fclose(fp);
    if (!bulundu) {
        printf("Üzerinizde kitap yok.\n");
    }
}

void gecikmeleriKontrolEt() {
    FILE *fp = fopen(ODUC_DOSYASI, "r");
    if (!fp) {
        printf("Ödünç kayýt dosyasý açýlamadý.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm* t = localtime(&now);

    char satir[200], kadi[50], isbn[20], tarih[20];
    int y, m, d;
    printf("\n--- Geciken Kitaplar ---\n");

    while (fgets(satir, sizeof(satir), fp)) {
        sscanf(satir, "%[^|]|%[^|]|%d-%d-%d", kadi, isbn, &y, &m, &d);
        struct tm oduncTarihi = {0};
        oduncTarihi.tm_year = y - 1900;
        oduncTarihi.tm_mon = m - 1;
        oduncTarihi.tm_mday = d;

        time_t oduncZamani = mktime(&oduncTarihi);
        double fark = difftime(now, oduncZamani) / (60 * 60 * 24); // gün hesabý

        if (fark > 15) {
            printf("Kullanýcý: %s - ISBN: %s - Gecikme: %.0f gün\n", kadi, isbn, fark);
        }
    }

    fclose(fp);
}


