#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Dizideki iki sayýnýn yerini deðiþtiren yardýmcý fonksiyon
void degistir(int *a, int *b) {
    int gecici = *a;
    *a = *b;
    *b = gecici;
}

int main() {
    int x, i;
    char *dosyaAdi = "ID-3M.txt";
    FILE *dosya;

    // 1. Kullanýcýdan X deðerini al
    printf("1'den kaca kadar sayilar olsun (X degeri): ");
    if (scanf("%d", &x) != 1 || x <= 0) {
        printf("Gecersiz sayi girdiniz!\n");
        return 1;
    }

    // 2. Bellek tahsisi (Büyük sayýlar için heap kullanýmý)
    int *sayilar = (int*)malloc(x * sizeof(int));
    if (sayilar == NULL) {
        printf("Yetersiz bellek!\n");
        return 1;
    }

    // 3. Diziyi 1'den X'e kadar sýralý doldur
    for (i = 0; i < x; i++) {
        sayilar[i] = i + 1;
    }

    // 4. Diziyi Karýþtýr (Fisher-Yates Shuffle Algoritmasý)
    // Her çalýþtýrmada farklý sonuç vermesi için rastgelelik çekirdeðini zamanla besle
    srand(time(NULL)); 

    for (i = x - 1; i > 0; i--) {
        // 0 ile i arasýnda rastgele bir indeks seç
        int j = rand() % (i + 1);
        
        // i. eleman ile j. elemaný takas et
        degistir(&sayilar[i], &sayilar[j]);
    }

    // 5. Dosyaya Yazma
    dosya = fopen(dosyaAdi, "w");
    if (dosya == NULL) {
        perror("Dosya olusturulamadi");
        free(sayilar);
        return 1;
    }

    // Önceki programýn formatýna uygun olmasý için ilk satýra eleman sayýsýný yazýyoruz
    fprintf(dosya, "%d\n", x);

    // Karýþýk sayýlarý yaz
    for (i = 0; i < x; i++) {
        fprintf(dosya, "%d\n", sayilar[i]);
    }

    // 6. Temizlik
    fclose(dosya);
    free(sayilar);

    printf("Islem basarili!\n");
    printf("1-%d arasi sayilar karisik olarak '%s' dosyasina kaydedildi.\n", x, dosyaAdi);
    printf("Ilk satira eleman sayisi (%d) eklendi.\n", x);

    return 0;
}
