/* Author: Ömer Çal */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "rfc_parser.h"

// Gelen string metni analiz eden ana fonksiyon
HttpRequest parse_priority_header(int id, const char* header_string) {
    HttpRequest req;
    req.request_id = id;
    req.urgency = 7; // Varsayýlan olarak en düþük önceliði atýyoruz
    req.incremental = false;
    
    // Gelen metni güvenli bir þekilde kendi struct yapýmýza kopyalýyoruz
    strncpy(req.raw_header, header_string, 127);
    req.raw_header[127] = '\0'; // String bitiþ karakteri garantisi

    // "urgency=" kelimesini metin içinde arýyoruz
    char* pos = strstr(header_string, "urgency=");
    if (pos) {
        // Bulduðumuz yerin 8 karakter sonrasý tam olarak sayýya denk gelir
        // Karakteri ('3' gibi) gerçek bir tam sayýya (3) çeviriyoruz
        req.urgency = *(pos + 8) - '0'; 
        
        // Güvenlik: RFC 9213 standardý dýþýna çýkýlýrsa sýnýrla
        if (req.urgency < 0) req.urgency = 0;
        if (req.urgency > 7) req.urgency = 7;
    }

    // Metinde "i" (incremental) harfi var mý diye kontrol ediyoruz
    if (strstr(header_string, "i")) {
        req.incremental = true;
    }

    return req;
}
