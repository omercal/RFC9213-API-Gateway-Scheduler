/* Author: omer */
#include <stdio.h>
#include "priority_queue.h"
#include "rfc_parser.h"

int main() {
    /* ESKI C KURALLARI: Tum degiskenler en tepede tanimlanmak ZORUNDADIR */
    MinHeap* gateway_queue;
    int i;
    HttpRequest req;
    HttpRequest processed;
    const char* raw_requests[] = {
        "urgency=5",      // Orta dusuk
        "urgency=1, i",   // Cok yuksek
        "urgency=7",      // En dusuk
        "urgency=0",      // KRITIK (Ilk islenmesi gereken)
        "urgency=3"       // Orta
    };

    /* Kodlar (islemler) degisken tanimlamalarindan sonra baslar */
    printf("=== omer API Gateway Request Scheduler (RFC 9213) ===\n\n");

    // 1. Kuyrugu olustur (Baslangic kapasitesi 10)
    gateway_queue = create_heap(10);

    printf("--- Gelen Istekler Parse Ediliyor ve Kuyruga Ekleniyor ---\n");
    
    // 3. Istekleri ayristir ve sisteme ekle
    for (i = 0; i < 5; i++) {
        req = parse_priority_header(i + 101, raw_requests[i]);
        printf("[LOG-omer] Istek ID: %d, Aciliyet (Urgency): %d kuyruga eklendi.\n", req.request_id, req.urgency);
        insert_request(gateway_queue, req);
    }

    printf("\n--- Istekler Isleniyor (Min-Heap Algoritmasina Gore) ---\n");
    
    // 4. Kuyruktan en acil olanlari cikar ve yazdir
    while (gateway_queue->size > 0) {
        processed = extract_min(gateway_queue);
        printf("[ISLEDI] ID: %d | Oncelik: %d | Orijinal Metin: %s\n", 
               processed.request_id, processed.urgency, processed.raw_header);
    }

    // 5. Bellek yonetimi (Sifir bellek sizintisi icin temizlik)
    free_heap(gateway_queue);
    
    printf("\nSistem bellegi temizlendi ve guvenli sekilde kapatildi. (omer)\n");
    
    return 0;
}
