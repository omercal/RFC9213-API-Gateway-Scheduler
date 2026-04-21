#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include "rfc_parser.h"

// Min-Heap (Öncelikli Kuyruk) Veri Yapýsý
typedef struct {
    HttpRequest *array; // Ýstekleri tutacak dinamik dizi (malloc ile yönetilecek)
    int capacity;       // Dizinin anlýk maksimum kapasitesi
    int size;           // Kuyrukta o an bekleyen aktif istek sayýsý
} MinHeap;

// Fonksiyon Prototipleri (Hangi iþleri yapacaðýmýzý burada ilan ediyoruz)
MinHeap* create_heap(int initial_capacity);
void insert_request(MinHeap* heap, HttpRequest req);
HttpRequest extract_min(MinHeap* heap);
void free_heap(MinHeap* heap);

// Algoritmanýn kalbi: Aþaðý ve yukarý yönlü aðaç düzenleme
void heapify_up(MinHeap* heap, int index);
void heapify_down(MinHeap* heap, int index);
void swap_requests(HttpRequest* a, HttpRequest* b);

#endif
