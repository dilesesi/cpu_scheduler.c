#include <stdio.h>

#define MAX_SUREC 100

/* GLOBAL DEGISKENLER */
int g_saat = 0;
int g_baglam_degisimi = 0;
int g_son_surec = 0;

/*
 * Ne yapar: Gantt semasina blok ekler, satir basina en fazla 6 blok yazar
 * ve baglam degisimlerini hesaplar.
 */
void gantt_blok_ekle(int surec_no, int baslangic, int bitis, int sifirla) {

    static int satir_blok_sayaci = 0;

    if (sifirla) {
        if (satir_blok_sayaci > 0) {
            printf("\n");
        }

        satir_blok_sayaci = 0;
        return;
    }

    if (satir_blok_sayaci > 0) {
        printf(" ");
    }

    if (surec_no == 0) {
        printf("[BOS %d-%d]", baslangic, bitis);
    }
    else {
        printf("[P%d %d-%d]", surec_no, baslangic, bitis);

        if (g_son_surec != 0 && g_son_surec != surec_no) {
            g_baglam_degisimi++;
        }

        g_son_surec = surec_no;
    }

    satir_blok_sayaci++;

    if (satir_blok_sayaci == 6) {
        printf("\n");
        satir_blok_sayaci = 0;
    }
}

/*
 * Ne yapar: Her algoritmadan once sistem ve surec dizilerini sifirlar.
 */
void sistemi_sifirla(int n, const int cpu[],
                     int kalan[], int bitis[], int bitti[]) {

    int i;

    g_saat = 0;
    g_baglam_degisimi = 0;
    g_son_surec = 0;

    gantt_blok_ekle(0, 0, 0, 1);

    for (i = 0; i < n; i++) {
        kalan[i] = cpu[i];
        bitis[i] = 0;
        bitti[i] = 0;
    }
}

/*
 * Ne yapar: Donus ve bekleme surelerini hesaplar.
 * Ortalama degerleri pointer parametreleriyle geri dondurur.
 */
void ortalamalari_hesapla(int n,
                          const int gelis[],
                          const int cpu[],
                          const int bitis[],
                          int donus[],
                          int bekleme[],
                          double *ort_bekleme,
                          double *ort_donus) {

    int i;

    double toplam_bekleme = 0.0;
    double toplam_donus = 0.0;

    for (i = 0; i < n; i++) {

        donus[i] = bitis[i] - gelis[i];

        bekleme[i] = donus[i] - cpu[i];

        toplam_donus += donus[i];
        toplam_bekleme += bekleme[i];
    }

    *ort_bekleme = toplam_bekleme / n;
    *ort_donus = toplam_donus / n;
}

/*
 * Ne yapar: Algoritmanin sonuc tablosunu ve ortalama degerlerini yazdirir.
 */
void sonuclari_yazdir(const char *algoritma_adi,
                      int n,
                      const int no[],
                      const int gelis[],
                      const int cpu[],
                      const int bitis[],
                      const int donus[],
                      const int bekleme[],
                      double ort_bekleme,
                      double ort_donus) {

    int i;

    printf("\n--- %s SONUC TABLOSU ---\n", algoritma_adi);

    printf("Surec\tGelis\tCPU\tBitis\tDonus\tBekleme\n");

    for (i = 0; i < n; i++) {

        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               no[i],
               gelis[i],
               cpu[i],
               bitis[i],
               donus[i],
               bekleme[i]);
    }

    printf("Ortalama Bekleme Suresi: %.2f\n", ort_bekleme);
    printf("Ortalama Donus Suresi  : %.2f\n", ort_donus);
    printf("Baglam Degisimi Sayisi : %d\n", g_baglam_degisimi);
}

/*
 * Ne yapar: FCFS algoritmasini uygular.
 * Gelis zamanina gore siralar ve surecleri kesintisiz calistirir.
 */
void calistir_fcfs(int n,
                   const int no[],
                   const int gelis[],
                   const int cpu[],
                   double *ort_bekleme,
                   double *ort_donus) {

    int kalan[MAX_SUREC];
    int bitis[MAX_SUREC];
    int bitti[MAX_SUREC];

    int donus[MAX_SUREC];
    int bekleme[MAX_SUREC];

    int sira[MAX_SUREC];

    int i, j, gecici, idx, baslangic;

    sistemi_sifirla(n, cpu, kalan, bitis, bitti);

    printf("\n=== FCFS GANTT SEMASI ===\n");

    for (i = 0; i < n; i++) {
        sira[i] = i;
    }

    /* Gelis zamanina gore siralama */
    for (i = 0; i < n - 1; i++) {

        for (j = 0; j < n - i - 1; j++) {

            int a = sira[j];
            int b = sira[j + 1];

            if (gelis[a] > gelis[b] ||
                (gelis[a] == gelis[b] && no[a] > no[b])) {

                gecici = sira[j];
                sira[j] = sira[j + 1];
                sira[j + 1] = gecici;
            }
        }
    }

    for (i = 0; i < n; i++) {

        idx = sira[i];

        /* CPU bos kalirsa */
        if (g_saat < gelis[idx]) {

            gantt_blok_ekle(0, g_saat, gelis[idx], 0);

            g_saat = gelis[idx];
        }

        baslangic = g_saat;

        g_saat += cpu[idx];

        bitis[idx] = g_saat;
        bitti[idx] = 1;

        gantt_blok_ekle(no[idx], baslangic, g_saat, 0);
    }

    gantt_blok_ekle(0, 0, 0, 1);

    ortalamalari_hesapla(n, gelis, cpu, bitis,
                         donus, bekleme,
                         ort_bekleme, ort_donus);

    sonuclari_yazdir("FCFS", n, no, gelis, cpu,
                     bitis, donus, bekleme,
                     *ort_bekleme, *ort_donus);
}

/*
 * Ne yapar: Kesintisiz SJF algoritmasini uygular.
 * Gelmis surecler arasindan CPU suresi en kisa olani secer.
 */
void calistir_sjf(int n,
                  const int no[],
                  const int gelis[],
                  const int cpu[],
                  double *ort_bekleme,
                  double *ort_donus) {

    int kalan[MAX_SUREC];
    int bitis[MAX_SUREC];
    int bitti[MAX_SUREC];

    int donus[MAX_SUREC];
    int bekleme[MAX_SUREC];

    int tamamlanan = 0;
    int i, secilen, en_erken, baslangic;

    sistemi_sifirla(n, cpu, kalan, bitis, bitti);

    printf("\n=== SJF GANTT SEMASI ===\n");

    while (tamamlanan < n) {

        secilen = -1;

        /* Uygun surecler arasindan en kisayi sec */
        for (i = 0; i < n; i++) {

            if (!bitti[i] && gelis[i] <= g_saat) {

                if (secilen == -1) {
                    secilen = i;
                }

                else if (cpu[i] < cpu[secilen]) {
                    secilen = i;
                }

                else if (cpu[i] == cpu[secilen]) {

                    if (gelis[i] < gelis[secilen] ||
                        (gelis[i] == gelis[secilen] &&
                         no[i] < no[secilen])) {

                        secilen = i;
                    }
                }
            }
        }

        /* Calisacak surec yoksa */
        if (secilen == -1) {

            en_erken = -1;

            for (i = 0; i < n; i++) {

                if (!bitti[i] &&
                    (en_erken == -1 || gelis[i] < en_erken)) {

                    en_erken = gelis[i];
                }
            }

            gantt_blok_ekle(0, g_saat, en_erken, 0);

            g_saat = en_erken;
        }

        else {

            baslangic = g_saat;

            g_saat += cpu[secilen];

            bitis[secilen] = g_saat;
            bitti[secilen] = 1;

            tamamlanan++;

            gantt_blok_ekle(no[secilen], baslangic, g_saat, 0);
        }
    }

    gantt_blok_ekle(0, 0, 0, 1);

    ortalamalari_hesapla(n, gelis, cpu, bitis,
                         donus, bekleme,
                         ort_bekleme, ort_donus);

    sonuclari_yazdir("SJF", n, no, gelis, cpu,
                     bitis, donus, bekleme,
                     *ort_bekleme, *ort_donus);
}

/*
 * Ne yapar: Round Robin algoritmasini uygular.
 * P1'den Pn'ye sirayla ilerler ve surecleri quantum kadar calistirir.
 */
void calistir_rr(int n,
                 const int no[],
                 const int gelis[],
                 const int cpu[],
                 int quantum,
                 double *ort_bekleme,
                 double *ort_donus) {

    int kalan[MAX_SUREC];
    int bitis[MAX_SUREC];
    int bitti[MAX_SUREC];

    int donus[MAX_SUREC];
    int bekleme[MAX_SUREC];

    int tamamlanan = 0;

    int i, turda_calisti;
    int calisma_suresi;
    int baslangic;
    int en_erken;

    sistemi_sifirla(n, cpu, kalan, bitis, bitti);

    printf("\n=== ROUND ROBIN (Quantum = %d) GANTT SEMASI ===\n",
           quantum);

    while (tamamlanan < n) {

        turda_calisti = 0;

        /* Her turda P1'den Pn'ye kadar kontrol edilir */
        for (i = 0; i < n; i++) {

            if (!bitti[i] && gelis[i] <= g_saat) {

                turda_calisti = 1;

                if (kalan[i] < quantum) {
                    calisma_suresi = kalan[i];
                }
                else {
                    calisma_suresi = quantum;
                }

                baslangic = g_saat;

                g_saat += calisma_suresi;

                kalan[i] -= calisma_suresi;

                gantt_blok_ekle(no[i], baslangic, g_saat, 0);

                if (kalan[i] == 0) {

                    bitti[i] = 1;
                    bitis[i] = g_saat;

                    tamamlanan++;
                }
            }
        }

        /* Turda hicbir surec calismadiysa */
        if (!turda_calisti && tamamlanan < n) {

            en_erken = -1;

            for (i = 0; i < n; i++) {

                if (!bitti[i] &&
                    (en_erken == -1 || gelis[i] < en_erken)) {

                    en_erken = gelis[i];
                }
            }

            gantt_blok_ekle(0, g_saat, en_erken, 0);

            g_saat = en_erken;
        }
    }

    gantt_blok_ekle(0, 0, 0, 1);

    ortalamalari_hesapla(n, gelis, cpu, bitis,
                         donus, bekleme,
                         ort_bekleme, ort_donus);

    sonuclari_yazdir("ROUND ROBIN", n, no, gelis, cpu,
                     bitis, donus, bekleme,
                     *ort_bekleme, *ort_donus);
}

/*
 * Ne yapar: Uc algoritmanin ortalama bekleme surelerini karsilastirir.
 */
void algoritmalari_karsilastir(double fcfs_bek,
                               double sjf_bek,
                               double rr_bek) {

    printf("\n================ KARSILASTIRMA ================\n");

    printf("FCFS Ortalama Bekleme        : %.2f\n", fcfs_bek);
    printf("SJF Ortalama Bekleme         : %.2f\n", sjf_bek);
    printf("Round Robin Ortalama Bekleme : %.2f\n", rr_bek);

    /* Esitlikte FCFS, SJF, Round Robin onceligi */
    if (fcfs_bek <= sjf_bek && fcfs_bek <= rr_bek) {

        printf("En Dusuk Ortalama Bekleme Suresi: FCFS (%.2f)\n",
               fcfs_bek);
    }

    else if (sjf_bek <= rr_bek) {

        printf("En Dusuk Ortalama Bekleme Suresi: SJF (%.2f)\n",
               sjf_bek);
    }

    else {

        printf("En Dusuk Ortalama Bekleme Suresi: Round Robin (%.2f)\n",
               rr_bek);
    }

    printf("===============================================\n");
}

/*
 * Ne yapar: Surec bilgilerini alir, algoritmalari calistirir
 * ve sonuclari karsilastirir.
 */
int main(void) {

    int n, quantum, i;

    int no[MAX_SUREC];
    int gelis[MAX_SUREC];
    int cpu[MAX_SUREC];

    double fcfs_ort_bek, fcfs_ort_don;
    double sjf_ort_bek, sjf_ort_don;
    double rr_ort_bek, rr_ort_don;

    printf("Surec sayisini giriniz (1-%d): ", MAX_SUREC);

    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_SUREC) {

        printf("Gecersiz surec sayisi!\n");
        return 1;
    }

    /* Surec bilgilerini kullanicidan alma */
    for (i = 0; i < n; i++) {

        no[i] = i + 1;

        printf("P%d Gelis Zamani ve CPU Suresi: ", no[i]);

        if (scanf("%d %d", &gelis[i], &cpu[i]) != 2 ||
            gelis[i] < 0 || cpu[i] <= 0) {

            printf("Gecersiz gelis zamani veya CPU suresi!\n");
            return 1;
        }
    }

    printf("Round Robin icin Zaman Dilimi (Quantum) giriniz: ");

    if (scanf("%d", &quantum) != 1 || quantum <= 0) {

        printf("Gecersiz zaman dilimi!\n");
        return 1;
    }

    /* Algoritmalari sirayla calistir */
    calistir_fcfs(n, no, gelis, cpu,
                  &fcfs_ort_bek, &fcfs_ort_don);

    calistir_sjf(n, no, gelis, cpu,
                 &sjf_ort_bek, &sjf_ort_don);

    calistir_rr(n, no, gelis, cpu, quantum,
                &rr_ort_bek, &rr_ort_don);

    /* Sonuclari karsilastir */
    algoritmalari_karsilastir(fcfs_ort_bek,
                              sjf_ort_bek,
                              rr_ort_bek);

    return 0;
}
