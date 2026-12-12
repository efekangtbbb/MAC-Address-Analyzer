#include <stdio.h>
#include <string.h>

int hex_gecerli_mi(char c) {
    return (c >= '0' && c <= '9') ||
           (c >= 'a' && c <= 'f') ||
           (c >= 'A' && c <= 'F');
}

int hex_deger(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
    if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
    return 0;
}

int main() {
    char mac[30];

    printf("MAC Adresi Dogrulama ve Analiz Araci\n");
    printf("MAC adresini girin (ornek: 00:1A:2B:3C:4D:5E): ");
    scanf("%29s", mac);

    if (strlen(mac) != 17) {
        printf("Hatali uzunluk! MAC adresi 17 karakter olmalidir (XX:XX:XX:XX:XX:XX).\n");
        return 1;
    }

    char ayrac = mac[2];
    if (ayrac != ':' && ayrac != '-') {
        printf("Hatali ayrac! ':' veya '-' kullanin.\n");
        return 1;
    }

    for (int i = 0; i < 17; i++) {
        if ((i + 1) % 3 == 0) {
            if (mac[i] != ayrac) {
                printf("Hatali format! Ayraclar tutarli olmalidir.\n");
                return 1;
            }
        } else {
            if (!hex_gecerli_mi(mac[i])) {
                printf("Gecersiz karakter! Sadece 0-9 ve A-F kullanilabilir.\n");
                return 1;
            }
        }
    }

    int ilk_bayt = hex_deger(mac[0]) * 16 + hex_deger(mac[1]);

    printf("\nGecerli MAC Adresi: %s\n", mac);

    if (ilk_bayt % 2 == 0) {
        printf("Iletim Turu: Unicast (Tekil cihaza yonelik trafik)\n");
    } else {
        printf("Iletim Turu: Multicast (Coklu gruba yonelik trafik)\n");
    }

    if ((ilk_bayt & 2) == 0) {
        printf("Yonetim Turu: UAA (Evrensel / Donanim ureticisi tarafindan atanan)\n");
    } else {
        printf("Yonetim Turu: LAA (Yerel olarak atanmis / Degistirilmis olabilir)\n");
    }

    return 0;
}
