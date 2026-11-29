# CPU Süreç Zamanlayıcı Simülasyonu (C)

Bu proje, **Algoritma ve Programlama** dersi grup ödevi kapsamında tek çekirdekli bir CPU'nun süreç zamanlama (scheduling) mekanizmasını C dilinde simüle etmek amacıyla geliştirilmiştir.

## Proje Özeti

Program, kullanıcıdan alınan süreç listesini (geliş zamanı ve CPU süresi) ve zaman dilimi (*quantum*) değerini tek seferde okur ve aynı veri seti üzerinde sırasıyla üç temel zamanlama algoritmasını çalıştırır:

1. **FCFS (First Come First Served):** Kesintisiz çalışır. Süreçleri geliş zamanına göre (eşitlikte süreç numarasına göre) sıralar.
2. **SJF (Shortest Job First):** Kesintisiz çalışır. CPU her boşaldığında o ana kadar gelmiş ve tamamlanmamış süreçler arasından CPU süresi en kısa olanı seçer (eşitlikte erken geliş, ardından küçük süreç numarası önceliklidir).
3. **Round Robin (Tur Tabanlı):** Süreçleri $P_1, P_2, \dots, P_n$ sırasıyla dairesel olarak kontrol eder; sisteme gelmiş ve bitmemiş her süreci en fazla `quantum` süresi kadar çalıştırır.

Simülasyon sonunda her algoritma için **Gantt şeması** (satır başına en fazla 6 blok), **sonuç tablosu** (bitiş, dönüş ve bekleme süreleri), **bağlam değişimi (context switch) sayısı** ve **algoritmalar arası karşılaştırma** çıktısı üretilir.

---

## Kısıtlamalar ve Mimari Tasarım

Ödev yönergesine tam uyum sağlamak amacıyla aşağıdaki teknik kurallar uygulanmıştır:

* **Kütüphane Kısıtı:** Yalnızca standart giriş/çıkış kütüphanesi (`<stdio.h>`) kullanılmıştır.
* **Veri Yapıları ve Bellek:** `struct` ve dinamik bellek yönetimi (`malloc`/`free`) kullanılmamış; süreç bilgileri sabit boyutlu **paralel diziler** (`no[]`, `gelis[]`, `cpu[]`, `bitis[]`, `donus[]`, `bekleme[]`) ile indeks tutarlılığı korunarak yönetilmiştir.
* **Değişken Kapsamı ve Aktarımı:**
  * Yalnızca sistem saatini ve bağlam değişimi durumunu takip eden temel sayaçlar global tanımlanmış; diğer tüm veriler lokal diziler ve **pointer parametreler (by-reference)** aracılığıyla fonksiyonlara aktarılmıştır.
  * `ortalamalari_hesapla` fonksiyonu birden fazla sonuç döndürmek için `double *ort_bekleme` ve `double *ort_donus` pointer parametrelerini kullanır.
  * `gantt_blok_ekle` fonksiyonunda satır başına en fazla 6 blok kuralını takip etmek için kapsamı fonksiyonla sınırlı, ömrü program boyunca süren `static int satir_blok_sayaci` değişkeni kullanılmıştır.

---

## Derleme ve Çalıştırma

### Derleme
Terminal veya komut istemcisinde proje dizinine giderek `gcc` ile derleyebilirsiniz:

```bash
gcc -Wall -Wextra cpu_scheduler.c -o cpu_scheduler
```

### Çalıştırma

```bash
./cpu_scheduler
```
*(Windows ortamında `cpu_scheduler.exe` olarak çalıştırınız.)*

### Örnek Kullanım

**Girdi:**
```text
Surec sayisini giriniz (1-100): 4
P1 Gelis Zamani ve CPU Suresi: 0 8
P2 Gelis Zamani ve CPU Suresi: 1 4
P3 Gelis Zamani ve CPU Suresi: 2 9
P4 Gelis Zamani ve CPU Suresi: 3 5
Round Robin icin Zaman Dilimi (Quantum) giriniz: 4
```

**Beklenen Özet Sonuçlar:**
* **FCFS:** Ortalama Bekleme `8.75` | Ortalama Dönüş `15.25` | Bağlam Değişimi `3`
* **SJF:** Ortalama Bekleme `6.50` | Ortalama Dönüş `13.00` | Bağlam Değişimi `3`
* **Round Robin (Q=4):** Ortalama Bekleme `11.50` | Ortalama Dönüş `18.00` | Bağlam Değişimi `6`
* **En Düşük Ortalama Bekleme Süresi:** `SJF (6.50)`

---

## Dosya Yapısı ve Görev Dağılımı

* `cpu_scheduler.c`: Tüm simülasyon algoritmalarını, Gantt çizim mekanizmasını ve raporlama fonksiyonlarını içeren ana kaynak kod dosyası.
* `README.md`: Proje açıklaması, mimari detaylar ve derleme/çalıştırma kılavuzu.

| Grup Üyesi | Sorumlu Olduğu Modüller |
| :--- | :--- |
| **Doruk Erdemir** | `calistir_fcfs`, `gantt_blok_ekle`, `sistemi_sifirla`, `main` & Karşılaştırma, `calistir_sjf`, `ortalamalari_hesapla`, `sonuclari_yazdir`, `main` & Karşılaştırma,`calistir_rr`, Test & Doğrulama, `main` & Karşılaştırma |
