# Kütüphane Yönetim Sistemi

## Proje Hakkında

Bu proje, üniversite kütüphaneleri için geliştirilmiş bir otomasyon sistemidir. C programlama dili kullanılarak geliştirilmiş olup, kitap yönetimi ve kullanıcı işlemlerini kolaylaştırmaktadır.

## Özellikler

### Kullanıcı Yönetimi
- Kullanıcı girişi ve kayıt işlemleri
- Admin ve öğrenci rolleri
- Şifre sıfırlama özelliği

### Kitap Yönetimi
- Kitap ekleme, güncelleme ve silme
- Kitap arama (ad, yazar, kategori bazında)
- Kitap ödünç alma ve iade etme
- Ödünç alınan kitapları görüntüleme
- Gecikme kontrolü

### Dosya Yönetimi
- Kitapların dosyaya kaydedilmesi
- Kullanıcı bilgilerinin dosyaya kaydedilmesi
- Ödünç işlemlerinin takibi

## Dosya Yapısı

```
├── main.c          # Ana program dosyası
├── kitap.h         # Kitap yapısı ve fonksiyon tanımları
├── kitap.c         # Kitap işlemleri implementasyonu
├── kullanici.h     # Kullanıcı yapısı ve fonksiyon tanımları
├── kullanici.c     # Kullanıcı işlemleri implementasyonu
├── kitaplar.txt    # Kitap verilerinin saklandığı dosya
└── bin/Debug/      # Derlenmiş program dosyası
```

## Derleme ve Çalıştırma

### Gereksinimler
- GCC derleyici
- C standart kütüphanesi

### Derleme
```bash
gcc -o kutuphane main.c kitap.c kullanici.c
```

### Çalıştırma
```bash
./kutuphane
```

## Kullanım

1. Program başlatıldığında ana menü görüntülenir
2. Kullanıcı girişi yaparak sisteme erişim sağlanır
3. Admin kullanıcıları kitap yönetimi yapabilir
4. Öğrenci kullanıcıları kitap arama ve ödünç alma işlemleri yapabilir

## Veri Yapıları

### Kitap Yapısı
- ISBN numarası
- Kitap adı
- Yazar adı
- Kategori
- Mevcut adet

### Kullanıcı Yönetimi
- Kullanıcı adı
- Şifre
- Rol (admin/öğrenci)

## Notlar

- Program çalıştırıldığında `dosyalar/` klasörü otomatik olarak oluşturulur
- Tüm veriler metin dosyalarında saklanır
- Sistem maksimum 1000 kitap desteği sağlar

## Geliştirici

Bu proje eğitim amaçlı geliştirilmiştir ve temel C programlama kavramlarını içermektedir.