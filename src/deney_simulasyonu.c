/* Isıl Deney Simülasyonu
   BTÜ Algoritmalar ve Programlama proje ödevi
   Enes Tuna - 26360859423 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define C_SU 4186.0
#define MALZEME_SAYISI 8
#define SATIR_UZUNLUGU 100

/* Klavyeden bir satır okur ve sondaki '\n' karakterini siler.
   Sayılar da önce satır olarak okunur, böylece hatalı girişten geriye karakter kalmaz. */
void satirOku(const char *istem, char *satir, int kapasite) {
    printf("%s", istem);
    fflush(stdout);
    if (fgets(satir, kapasite, stdin) == NULL) {
        puts("\nGirdi sona erdi. Program kapatılıyor.");
        exit(1);
    }

    char *son = strchr(satir, '\n');
    if (son != NULL) {
        *son = '\0';
    } else {
        /* Satır diziye sığmadı, kalan karakterleri at. */
        int karakter = getchar();
        while (karakter != '\n' && karakter != EOF) {
            karakter = getchar();
        }
    }
}

/* Ad ve sicil no için: boş bırakılırsa yeniden ister. */
void yaziOku(const char *istem, char *yazi, int kapasite) {
    char ilk;

    satirOku(istem, yazi, kapasite);
    /* " %c" boşlukları atlar, geriye karakter kalmadıysa yazı boştur. */
    while (sscanf(yazi, " %c", &ilk) != 1) {
        puts("Uyarı: Bu alan boş bırakılamaz.");
        satirOku(istem, yazi, kapasite);
    }
}

/* Sıcaklık ve ısı gibi negatif olabilen değerleri okur. */
void sayiOku(const char *istem, double *deger) {
    char satir[SATIR_UZUNLUGU], fazla;

    satirOku(istem, satir, SATIR_UZUNLUGU);
    /* Sayıdan sonra başka karakter varsa (5kg, 1,5 gibi) sscanf 2 döndürür. */
    while (sscanf(satir, "%lf %c", deger, &fazla) != 1 || !isfinite(*deger)) {
        puts("Uyarı: Geçersiz sayı. Örnek yazım: 1.5");
        satirOku(istem, satir, SATIR_UZUNLUGU);
    }
}

/* Kütle, uzunluk, alan, hacim, kalınlık ve güç için: negatif değeri mutlak değere çevirir.
   sifirUyarisi NULL değilse sıfır kabul edilmez ve değer yeniden istenir. */
void boyutOku(const char *istem, double *deger, const char *sifirUyarisi) {
    while (1) {
        sayiOku(istem, deger);
        fputs((*deger < 0) ? "Not: Negatif girildi, mutlak değeri alındı.\n" : "", stdout);
        *deger = (*deger < 0) ? -(*deger) : *deger;
        if (*deger != 0 || sifirUyarisi == NULL) {
            return;
        }
        printf("Uyarı: %s Değeri yeniden girin.\n", sifirUyarisi);
    }
}

/* Menüden 0-9 arası seçim alır, menü dışı seçimde yeniden ister. */
int menuSecimiOku(void) {
    double secim;

    sayiOku("Seçiminiz (0-9): ", &secim);
    while (secim < 0 || secim > 9 || secim != (int)secim) {
        puts("Uyarı: Menüde böyle bir seçim yok (0-9 arası girin).");
        sayiOku("Seçiminiz (0-9): ", &secim);
    }
    return (int)secim;
}

/* Bütün deneylerin ortak fonksiyonu: en büyük ve en küçük sonucun indisini bulur. */
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;
    /* Eşitlikte ilk malzemenin indisi korunur. */
    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

/* Her tutanağın üst kısmı. */
void baslikYaz(const char *ad, const char *sicil) {
    puts("\n========== DENEY TUTANAĞI ==========");
    printf("Mühendis : %s\nSicil No : %s\n", ad, sicil);
}

/* Malzeme adını 9 karaktere tamamlar. Türkçe harfler 2 bayt olduğu için
   %-9s hizayı bozuyor, bu yüzden karakterler tek tek sayılıyor. */
void malzemeYaz(const char *ad) {
    int karakterSayisi = 0;

    printf("%s", ad);
    while (*ad != '\0') {
        /* UTF-8 karakterinin devam baytları ayrı karakter sayılmaz. */
        if (((unsigned char)*ad & 0xC0) != 0x80) {
            karakterSayisi++;
        }
        ad++;
    }
    printf("%*s : ", 9 - karakterSayisi, "");
}

/* Sekiz malzemenin sonucunu alt alta yazar. */
void sonuclariYaz(const char **malzemeler, const double *sonuclar,
                  const char *simge, const char *birim) {
    puts("------------------------------------");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        malzemeYaz(*(malzemeler + i));
        printf("%s = %10.2f %s\n", simge, *(sonuclar + i), birim);
    }
}

/* En yüksek ve en düşük sonucu veren malzemeyi yazar. */
void ucDegerleriYaz(const char **malzemeler, const double *sonuclar,
                    const char *birim) {
    int maxIndis, minIndis;

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    puts("------------------------------------");
    printf("En yüksek : %s (%.2f %s)\n", *(malzemeler + maxIndis),
           *(sonuclar + maxIndis), birim);
    printf("En düşük  : %s (%.2f %s)\n", *(malzemeler + minIndis),
           *(sonuclar + minIndis), birim);
}

/* Deney 1: Q = m * c * ΔT */
int isiMiktariDeneyi(const char **malzemeler, const double *ozgulIsi,
                     const char *ad, const char *sicil, const double *kutle,
                     const double *sicaklikFarki) {
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof *sonuclar);
    if (sonuclar == NULL) {
        puts("Uyarı: Sonuç dizisi için bellek ayrılamadı.");
        return 0;
    }
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = *kutle * *(ozgulIsi + i) * *sicaklikFarki + 0.0; /* -0.00 yazmasın */
    }
    baslikYaz(ad, sicil);
    printf("Deney 1  : Isı Miktarı\nGirdiler : m = %.2f kg, ΔT = %.2f °C\n", *kutle, *sicaklikFarki);
    sonuclariYaz(malzemeler, sonuclar, "Q", "J");
    ucDegerleriYaz(malzemeler, sonuclar, "J");
    if (*kutle == 0 || *sicaklikFarki == 0) {
        puts("Yorum     : Isı alışverişi olmadı.\n            Bütün sonuçlar sıfırdır.");
    } else if (*sicaklikFarki > 0) {
        puts("Yorum     : Cisim ısı aldı.\n            Özgül ısı büyüdükçe Q artar.");
    } else {
        puts("Yorum     : Cisim ısı verdi.\n            Özgül ısı büyüdükçe Q daha negatif olur.");
    }
    free(sonuclar);
    return 1;
}

/* Deney 2: ΔT = Q / (m * c) */
int sicaklikDegisimiDeneyi(const char **malzemeler, const double *ozgulIsi,
                           const char *ad, const char *sicil, const double *isi,
                           const double *kutle) {
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof *sonuclar);
    if (sonuclar == NULL) {
        puts("Uyarı: Sonuç dizisi için bellek ayrılamadı.");
        return 0;
    }
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = *isi / (*kutle * *(ozgulIsi + i));
    }
    baslikYaz(ad, sicil);
    printf("Deney 2  : Sıcaklık Değişimi\nGirdiler : Q = %.2f J, m = %.2f kg\n", *isi, *kutle);
    sonuclariYaz(malzemeler, sonuclar, "ΔT", "°C");
    ucDegerleriYaz(malzemeler, sonuclar, "°C");
    if (*isi == 0) {
        puts("Yorum     : Isı alışverişi olmadığı için sıcaklıklar değişmedi.");
    } else if (*isi < 0) {
        puts("Yorum     : Cisim soğudu.\n            Özgül ısı küçüldükçe ΔT daha negatif olur.");
    } else {
        puts("Yorum     : Cisim ısındı.\n            Özgül ısı küçüldükçe ΔT artar.");
    }
    free(sonuclar);
    return 1;
}

/* Deney 3: m = ρ * V */
int kutleDeneyi(const char **malzemeler, const double *ozkutle,
                const char *ad, const char *sicil, const double *hacim) {
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof *sonuclar);
    if (sonuclar == NULL) {
        puts("Uyarı: Sonuç dizisi için bellek ayrılamadı.");
        return 0;
    }
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = *(ozkutle + i) * *hacim;
    }
    baslikYaz(ad, sicil);
    printf("Deney 3  : Kütle Ölçümü\nGirdiler : V = %g m³\n", *hacim);
    sonuclariYaz(malzemeler, sonuclar, "m", "kg");
    ucDegerleriYaz(malzemeler, sonuclar, "kg");
    puts((*hacim == 0) ? "Yorum     : Hacim sıfır olduğu için tüm kütleler sıfırdır."
                       : "Yorum     : Aynı hacimde özkütle büyüdükçe kütle artar.");
    free(sonuclar);
    return 1;
}

/* Deney 4: C = ρ * V * c */
int isiSigasiDeneyi(const char **malzemeler, const double *ozkutle,
                    const double *ozgulIsi, const char *ad, const char *sicil,
                    const double *hacim) {
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof *sonuclar);
    if (sonuclar == NULL) {
        puts("Uyarı: Sonuç dizisi için bellek ayrılamadı.");
        return 0;
    }
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double kutle = *(ozkutle + i) * *hacim;
        *(sonuclar + i) = kutle * *(ozgulIsi + i);
    }
    baslikYaz(ad, sicil);
    printf("Deney 4  : Isı Sığası\nGirdiler : V = %g m³\n", *hacim);
    sonuclariYaz(malzemeler, sonuclar, "C", "J/K");
    ucDegerleriYaz(malzemeler, sonuclar, "J/K");
    puts((*hacim == 0) ? "Yorum     : Hacim sıfır olduğu için tüm ısı sığaları sıfırdır."
                       : "Yorum     : Özkütle ile özgül ısının çarpımı\n            büyüdükçe ısı sığası artar.");
    free(sonuclar);
    return 1;
}

/* Deney 5: ΔL = L0 * α * ΔT (diziye mm olarak yazılır) */
int boycaUzamaDeneyi(const char **malzemeler, const double *uzamaKatsayisi,
                     const char *ad, const char *sicil, const double *ilkBoy,
                     const double *sicaklikFarki) {
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof *sonuclar);
    if (sonuclar == NULL) {
        puts("Uyarı: Sonuç dizisi için bellek ayrılamadı.");
        return 0;
    }
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double farkMetre = *ilkBoy * *(uzamaKatsayisi + i) * *sicaklikFarki;
        *(sonuclar + i) = farkMetre * 1000.0 + 0.0;
    }
    baslikYaz(ad, sicil);
    printf("Deney 5  : Boyca Uzama\nGirdiler : L0 = %g m, ΔT = %.2f °C\n", *ilkBoy, *sicaklikFarki);
    puts("------------------------------------");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        /* Son boy için milimetreyi yeniden metreye çevir. */
        double sonBoy = *ilkBoy + *(sonuclar + i) / 1000.0;
        malzemeYaz(*(malzemeler + i));
        printf("ΔL = %10.2f mm   L = %13.6f m\n", *(sonuclar + i), sonBoy);
    }
    ucDegerleriYaz(malzemeler, sonuclar, "mm");
    if (*ilkBoy == 0 || *sicaklikFarki == 0) {
        puts("Yorum     : Boy değişmedi.\n            Bütün boy farkları sıfırdır.");
    } else if (*sicaklikFarki > 0) {
        puts("Yorum     : Çubuk uzadı.\n            Uzama katsayısı büyüdükçe uzama artar.");
    } else {
        puts("Yorum     : Çubuk kısaldı.\n            Uzama katsayısı büyüdükçe kısalma artar.");
    }
    free(sonuclar);
    return 1;
}

/* Deney 6: ΔV = V0 * 3α * ΔT (cm³) */
int hacimceGenlesmeDeneyi(const char **malzemeler, const double *uzamaKatsayisi,
                          const char *ad, const char *sicil, const double *ilkHacim,
                          const double *sicaklikFarki) {
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof *sonuclar);
    if (sonuclar == NULL) {
        puts("Uyarı: Sonuç dizisi için bellek ayrılamadı.");
        return 0;
    }
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double katsayi = 3.0 * *(uzamaKatsayisi + i);
        double farkMetrekup = *ilkHacim * katsayi * *sicaklikFarki;
        *(sonuclar + i) = farkMetrekup * 1e6 + 0.0;
    }
    baslikYaz(ad, sicil);
    printf("Deney 6  : Hacimce Genleşme\nGirdiler : V0 = %g m³, ΔT = %.2f °C\n", *ilkHacim, *sicaklikFarki);
    sonuclariYaz(malzemeler, sonuclar, "ΔV", "cm³");
    ucDegerleriYaz(malzemeler, sonuclar, "cm³");
    if (*ilkHacim == 0 || *sicaklikFarki == 0) {
        puts("Yorum     : Hacim değişmedi.\n            Bütün hacim farkları sıfırdır.");
    } else if (*sicaklikFarki > 0) {
        puts("Yorum     : Cisim genleşti.\n            Genleşme katsayısı büyüdükçe ΔV artar.");
    } else {
        puts("Yorum     : Cisim büzüldü.\n            Genleşme katsayısı büyüdükçe büzülme artar.");
    }
    free(sonuclar);
    return 1;
}

/* Deney 7: P = k * A * (T1 - T2) / d */
int isiIletimiDeneyi(const char **malzemeler, const double *isiIletkenligi,
                     const char *ad, const char *sicil, const double *alan,
                     const double *kalinlik, const double *t1, const double *t2) {
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof *sonuclar);
    if (sonuclar == NULL) {
        puts("Uyarı: Sonuç dizisi için bellek ayrılamadı.");
        return 0;
    }
    double sicaklikFarki = *t1 - *t2;
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = *(isiIletkenligi + i) * *alan * sicaklikFarki / *kalinlik + 0.0;
    }
    baslikYaz(ad, sicil);
    printf("Deney 7  : Isı İletimi\nGirdiler : A = %g m², d = %g m,\n           T1 = %.2f °C, T2 = %.2f °C\n",
           *alan, *kalinlik, *t1, *t2);
    sonuclariYaz(malzemeler, sonuclar, "P", "W");
    ucDegerleriYaz(malzemeler, sonuclar, "W");
    if (*alan == 0 || sicaklikFarki == 0) {
        puts("Yorum     : Alan veya sıcaklık farkı sıfır olduğu için ısı akışı yok.");
    } else if (sicaklikFarki < 0) {
        puts("Yorum     : T1 < T2 olduğu için ısı ters yönde akar.\n            Isı iletkenliği büyüdükçe geçen ısı artar.");
    } else {
        puts("Yorum     : Isı sıcak taraftan soğuk tarafa akar.\n            Isı iletkenliği büyüdükçe geçen ısı artar.");
    }
    free(sonuclar);
    return 1;
}

/* Deney 8: t = m * c * ΔT / P */
int isiticiSuresiDeneyi(const char **malzemeler, const double *ozgulIsi,
                        const char *ad, const char *sicil, const double *kutle,
                        const double *sicaklikFarki, const double *guc) {
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof *sonuclar);
    if (sonuclar == NULL) {
        puts("Uyarı: Sonuç dizisi için bellek ayrılamadı.");
        return 0;
    }
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double isi = *kutle * *(ozgulIsi + i) * *sicaklikFarki;
        *(sonuclar + i) = isi / *guc;
    }
    baslikYaz(ad, sicil);
    printf("Deney 8  : Isıtıcı Süresi\nGirdiler : m = %.2f kg, ΔT = %.2f °C, P = %.2f W\n",
           *kutle, *sicaklikFarki, *guc);
    puts("------------------------------------");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double sure = *(sonuclar + i);
        malzemeYaz(*(malzemeler + i));
        /* Önce toplam saniyeyi yuvarla, sonra dakika ve saniyeye ayır. */
        long long toplamSaniye = (long long)(sure + 0.5);
        printf("t = %10.2f s  (%lld dk : %02lld sn)\n", sure, toplamSaniye / 60, toplamSaniye % 60);
    }
    ucDegerleriYaz(malzemeler, sonuclar, "s");
    puts((*kutle == 0 || *sicaklikFarki == 0)
             ? "Yorum     : Isı gerekmiyor.\n            Bütün süreler sıfırdır."
             : "Yorum     : Özgül ısı büyüdükçe ısınma süresi uzar.");
    free(sonuclar);
    return 1;
}

/* Deney 9: T_son = (m1*c*T1 + m2*c_su*T2) / (m1*c + m2*c_su) */
int isilDengeDeneyi(const char **malzemeler, const double *ozgulIsi,
                    const char *ad, const char *sicil, const double *m1,
                    const double *t1, const double *m2, const double *t2) {
    double *sonuclar = malloc(MALZEME_SAYISI * sizeof *sonuclar);
    if (sonuclar == NULL) {
        puts("Uyarı: Sonuç dizisi için bellek ayrılamadı.");
        return 0;
    }
    /* Tek cisim varsa ya da sıcaklıklar eşitse sıcaklık değişmez. */
    double suSigasi = *m2 * C_SU;
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        if (*m1 == 0) {
            *(sonuclar + i) = *t2;
        } else if (*m2 == 0 || *t1 == *t2) {
            *(sonuclar + i) = *t1;
        } else {
            double parcaSigasi = *m1 * *(ozgulIsi + i);
            double pay = parcaSigasi * *t1 + suSigasi * *t2;
            *(sonuclar + i) = pay / (parcaSigasi + suSigasi);
        }
    }
    baslikYaz(ad, sicil);
    printf("Deney 9  : Isıl Denge\nGirdiler : m1 = %.2f kg, T1 = %.2f °C,\n           m2 = %.2f kg, T2 = %.2f °C\n",
           *m1, *t1, *m2, *t2);
    sonuclariYaz(malzemeler, sonuclar, "T_son", "°C");
    ucDegerleriYaz(malzemeler, sonuclar, "°C");
    if (*m1 == 0 || *m2 == 0) {
        puts("Yorum     : Tek cisim var.\n            Isı alışverişi olmadı, sıcaklık değişmedi.");
    } else if (*t1 == *t2) {
        puts("Yorum     : İlk sıcaklıklar eşit olduğu için ısı alışverişi olmadı.");
    } else if (*t1 > *t2) {
        puts("Yorum     : Malzeme ısı verdi, su ısı aldı.\n            Özgül ısı büyüdükçe T_son yükselir.");
    } else {
        puts("Yorum     : Malzeme ısı aldı, su ısı verdi.\n            Özgül ısı büyüdükçe T_son düşer.");
    }
    free(sonuclar);
    return 1;
}

int main(void) {
    /* Paralel diziler: aynı indis aynı malzemeyi gösterir. */
    const char *malzemeler[8] = {
        "Alüminyum", "Bakır", "Demir", "Gümüş", "Altın", "Kurşun", "Titanyum", "Cam"
    };
    double ozgulIsi[MALZEME_SAYISI] = {900, 385, 450, 235, 129, 128, 523, 840};
    double ozkutle[MALZEME_SAYISI] = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};
    double uzamaKatsayisi[MALZEME_SAYISI] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    double isiIletkenligi[MALZEME_SAYISI] = {237, 401, 80, 429, 318, 35, 22, 1.0};
    char ad[100], sicil[32];
    int deneySayisi = 0;

    /* Windows konsolunda Türkçe karakterler için */
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    yaziOku("Mühendisin adı soyadı: ", ad, sizeof ad);
    yaziOku("Laboratuvar sicil no: ", sicil, sizeof sicil);
    while (1) {
        double kutle, sicaklikFarki, isi, hacim, ilkBoy, alan, kalinlik, guc;
        double m1, t1, m2, t2;

        puts("\n========== ISIL DENEY MENÜSÜ ==========\n"
             "1. Isı Miktarı\n2. Sıcaklık Değişimi\n3. Kütle Ölçümü\n4. Isı Sığası\n"
             "5. Boyca Uzama\n6. Hacimce Genleşme\n7. Isı İletimi\n8. Isıtıcı Süresi\n"
             "9. Isıl Denge\n0. Çıkış");
        switch (menuSecimiOku()) {
        case 0:
            printf("\n========== OTURUM ÖZETİ ==========\nMühendis : %s\nSicil No : %s\nYapılan deney sayısı: %d\n", ad, sicil, deneySayisi);
            return 0;
        case 1:
            boyutOku("Cismin kütlesi m (kg): ", &kutle, NULL);
            sayiOku("Sıcaklık değişimi ΔT (°C): ", &sicaklikFarki);
            deneySayisi += isiMiktariDeneyi(malzemeler, ozgulIsi, ad, sicil, &kutle, &sicaklikFarki);
            break;
        case 2:
            sayiOku("Cisme verilen ısı Q (J): ", &isi);
            boyutOku("Cismin kütlesi m (kg): ", &kutle, "Kütle sıfır olamaz.");
            deneySayisi += sicaklikDegisimiDeneyi(malzemeler, ozgulIsi, ad, sicil, &isi, &kutle);
            break;
        case 3:
            boyutOku("Numunenin hacmi V (m³): ", &hacim, NULL);
            deneySayisi += kutleDeneyi(malzemeler, ozkutle, ad, sicil, &hacim);
            break;
        case 4:
            boyutOku("Numunenin hacmi V (m³): ", &hacim, NULL);
            deneySayisi += isiSigasiDeneyi(malzemeler, ozkutle, ozgulIsi, ad, sicil, &hacim);
            break;
        case 5:
            boyutOku("Çubuğun ilk boyu L0 (m): ", &ilkBoy, NULL);
            sayiOku("Sıcaklık değişimi ΔT (°C): ", &sicaklikFarki);
            deneySayisi += boycaUzamaDeneyi(malzemeler, uzamaKatsayisi, ad, sicil, &ilkBoy, &sicaklikFarki);
            break;
        case 6:
            boyutOku("Cismin ilk hacmi V0 (m³): ", &hacim, NULL);
            sayiOku("Sıcaklık değişimi ΔT (°C): ", &sicaklikFarki);
            deneySayisi += hacimceGenlesmeDeneyi(malzemeler, uzamaKatsayisi, ad, sicil, &hacim, &sicaklikFarki);
            break;
        case 7:
            boyutOku("Levhanın alanı A (m²): ", &alan, NULL);
            boyutOku("Levhanın kalınlığı d (m): ", &kalinlik, "Kalınlık sıfır olamaz.");
            sayiOku("Sıcak tarafın sıcaklığı T1 (°C): ", &t1);
            sayiOku("Soğuk tarafın sıcaklığı T2 (°C): ", &t2);
            deneySayisi += isiIletimiDeneyi(malzemeler, isiIletkenligi, ad, sicil, &alan, &kalinlik, &t1, &t2);
            break;
        case 8:
            boyutOku("Cismin kütlesi m (kg): ", &kutle, NULL);
            do {
                sayiOku("İstenen sıcaklık artışı ΔT (°C): ", &sicaklikFarki);
                if (sicaklikFarki < 0) {
                    puts("Uyarı: Isıtıcı soğutma yapamaz, ΔT negatif olamaz. Yeniden girin.");
                }
            } while (sicaklikFarki < 0);
            boyutOku("Isıtıcının gücü P (W): ", &guc, "Güç sıfır olamaz.");
            deneySayisi += isiticiSuresiDeneyi(malzemeler, ozgulIsi, ad, sicil, &kutle, &sicaklikFarki, &guc);
            break;
        case 9:
            boyutOku("Malzemenin kütlesi m1 (kg): ", &m1, NULL);
            sayiOku("Malzemenin sıcaklığı T1 (°C): ", &t1);
            boyutOku("Suyun kütlesi m2 (kg): ", &m2, NULL);
            sayiOku("Suyun sıcaklığı T2 (°C): ", &t2);
            while (m1 == 0 && m2 == 0) {
                puts("Uyarı: İki kütle birden sıfır olamaz. Değerleri yeniden girin.");
                boyutOku("Malzemenin kütlesi m1 (kg): ", &m1, NULL);
                boyutOku("Suyun kütlesi m2 (kg): ", &m2, NULL);
            }
            deneySayisi += isilDengeDeneyi(malzemeler, ozgulIsi, ad, sicil, &m1, &t1, &m2, &t2);
            break;
        }
    }
}
