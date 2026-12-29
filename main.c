#include <stdio.h>
#include <stdlib.h>

// Sturct, telefonların birden fazla özelliğini tek bir yapıda tutar.
typedef struct
{
    char marka [30];
    char model [30];
    double fiyat;
} Telefon;

//Dosyadan telefon verilerini okuyup dinamik belleğe (pointer dizisine) aktarır.
Telefon *dosyadanOku(const char *dosyaAdi, int *adet)
{
    FILE *fp = fopen(dosyaAdi, "r");
    if (fp == NULL)
    {
        printf ("Hata: %s dosyasi acilamadi!\n", dosyaAdi);
        return NULL;
    }

    int kapasite = 10;
    *adet = 0;

    //Malloc dinamik bellek ayırır.
    Telefon *liste = (Telefon *)malloc(kapasite *sizeof(Telefon));
    if (liste == NULL)
    {
        printf ("Hata: Bellek ayrilamadi! \n");
        fclose(fp);
        return NULL;
    }

    //Her satırı geçici olarak okumak için struct değişkeni oluşturulur.
    Telefon gecici;

    //Dosya sonuna kadar her satırdan marka, model, fiyat okur.
    while (fscanf(fp, "%49s %49s %lf", gecici.marka, gecici.model, &gecici.fiyat) == 3)
    {
        //Kapasite dolarsa iki katına çıkarır.
        if (*adet == kapasite)
        {
            kapasite *=2;
            Telefon *yeniListe = (Telefon *)realloc(liste, kapasite *sizeof(Telefon));
            if (yeniListe == NULL)
            {
                printf ("Hata: Bellek genisletilemedi! \n");
                free(liste);
                fclose(fp);
                return NULL;
            }
            liste = yeniListe;
        }

        //Pointer aritmetiği kullanarak yeni kaydı diziye ekler.
        *(liste + *adet) = gecici;
        (*adet)++;
    }
    fclose(fp);
    return liste;
}

//Telefon dizisindeki tüm telefonların ortalama fiyatlarını hesaplar.
double ortalamaHesapla(const Telefon *liste, int adet)
{
    if (adet <=0 || liste==NULL)
    {
        return 0.0;
    }
    double toplam= 0.0;
    const Telefon *ptr=liste;

    //Pointer'ı her adımda bir sonraki struct'a ilerleterek fiyatlarını toplar.
    for (int i=0; i<adet; i++, ptr++)
    {
        toplam += ptr->fiyat;
    }
    return toplam/adet;
}

//Telefonları ortalama fiyata göre ucuz veya pahalı olarak dosyalara ayırır.
int dosyalaraAyir(const Telefon *liste, int adet, double ortalama, const char *ucuzDosya, const char *pahaliDosya, int *ucuzSayisi, int *pahaliSayisi) {
  FILE *fpUcuz = fopen(ucuzDosya, "w");
    if (fpUcuz == NULL)
    {
        printf ("Hata: %s dosyasi olusturulamadi!\n", ucuzDosya);
        return 0;
    }
    FILE *fpPahali = fopen(pahaliDosya, "w");
    if (fpPahali == NULL)
    {
        printf ("Hata %s dosyasi olusturulamadi!\n", pahaliDosya);
        fclose (fpUcuz);
        return 0;
    }
    *ucuzSayisi = 0;
    *pahaliSayisi = 0;

    //Tüm telefonları pointer ile gezer ve fiyata göre ilgili dosyaya yazar.
    for (const Telefon *p = liste; p < liste + adet; p++)
    {
        if (p->fiyat <= ortalama)
        {
            fprintf(fpUcuz, "%s %s %.2f \n", p->marka, p->model, p->fiyat);
            (*ucuzSayisi)++;
        }
        else
        {
            fprintf(fpPahali, "%s %s %.2f \n", p->marka, p->model ,p->fiyat);
            (*pahaliSayisi)++;
        }
    }
    fclose(fpUcuz);
    fclose(fpPahali);
    return 1;
}

int main ()
{
    int telefonSayisi =0;
    int ucuzSayisi =0;
    int pahaliSayisi =0;

    //fiyatlar.txt ddosyasından fiyatları okur.
    Telefon *telefonlar= dosyadanOku("fiyatlar.txt", &telefonSayisi);
    if (telefonlar == NULL)
    {
        return 1;
    }
    if (telefonSayisi == 0)
    {
        printf ("Hata: fiyatlar.txt dosyasinda gecerli kayit bulunamadi. \n");
        free(telefonlar);
        return 0;
    }

    //Ortalama fiyatı hesaplar.
    double ortalama = ortalamaHesapla(telefonlar, telefonSayisi);

    //Telefonları ucuz.txt ve pahalı.txt dosyalarına ayırır.
    if (!dosyalaraAyir(telefonlar, telefonSayisi, ortalama, "ucuz.txt", "pahali.txt", &ucuzSayisi, &pahaliSayisi))
    {
        free(telefonlar);
        return 1;
    }
    printf ("Toplam telefon sayisi: %d\n", telefonSayisi);
    printf ("Ortalama fiyat: %.2f TL\n", ortalama);
    printf ("ucuz.txt kayit sayisi: %d\n", ucuzSayisi);
    printf ("pahali.txt kayit sayisi: %d\n", pahaliSayisi);

    free(telefonlar);
    telefonlar = NULL;
    return 0;
}
