/* Author: Ömer Çal */
#include <stdio.h>
#include <stdlib.h>
#include "priority_queue.h"

// 1. Kuyruðu Bellekte Oluþturma (Memory Allocation)
MinHeap* create_heap(int initial_capacity) {
    MinHeap* heap = (MinHeap*)malloc(sizeof(MinHeap));
    if (!heap) return NULL; // Bellek ayrýlamadýysa güvenli çýkýþ
    
    heap->array = (HttpRequest*)malloc(initial_capacity * sizeof(HttpRequest));
    if (!heap->array) {
        free(heap); // Array ayrýlamadýysa struct'ý da temizle (Memory Leak önlemi)
        return NULL;
    }
    
    heap->capacity = initial_capacity;
    heap->size = 0;
    return heap;
}

// 2. Yardýmcý Fonksiyon: Ýki isteðin yerini deðiþtirme
void swap_requests(HttpRequest* a, HttpRequest* b) {
    HttpRequest temp = *a;
    *a = *b;
    *b = temp;
}

// 3. Aþaðýdan Yukarýya Düzenleme (Insert sonrasý çalýþýr) - O(log n)
void heapify_up(MinHeap* heap, int index) {
    while (index > 0) {
        int parent_index = (index - 1) / 2;
        // Eðer eklenen elemanýn önceliði babasýndan daha KÜÇÜKSE (daha acilse) yer deðiþtir
        if (heap->array[index].urgency < heap->array[parent_index].urgency) {
            swap_requests(&heap->array[index], &heap->array[parent_index]);
            index = parent_index; // Yukarý doðru çýkmaya devam et
        } else {
            break; // Düzen saðlandý
        }
    }
}

// 4. Yeni Ýstek Ekleme
void insert_request(MinHeap* heap, HttpRequest req) {
    // Kapasite dolduysa diziyi büyüt (realloc)
    if (heap->size == heap->capacity) {
        heap->capacity *= 2;
        heap->array = (HttpRequest*)realloc(heap->array, heap->capacity * sizeof(HttpRequest));
    }
    
    // Yeni isteði dizinin en sonuna ekle
    heap->array[heap->size] = req;
    heap->size++;
    
    // Aðacýn kuralý bozulmuþ olabilir, aþaðýdan yukarýya toparla
    heapify_up(heap, heap->size - 1);
}

// 5. Yukarýdan Aþaðýya Düzenleme (Extract sonrasý çalýþýr) - O(log n)
void heapify_down(MinHeap* heap, int index) {
    int smallest = index;
    int left_child = 2 * index + 1;
    int right_child = 2 * index + 2;

    // Sol çocuk var mý ve mevcut en küçükten daha mý acil?
    if (left_child < heap->size && heap->array[left_child].urgency < heap->array[smallest].urgency) {
        smallest = left_child;
    }

    // Sað çocuk var mý ve þu anki en küçükten daha mý acil?
    if (right_child < heap->size && heap->array[right_child].urgency < heap->array[smallest].urgency) {
        smallest = right_child;
    }

    // Eðer en küçük eleman kök deðilse, yer deðiþtir ve aþaðý doðru devam et
    if (smallest != index) {
        swap_requests(&heap->array[index], &heap->array[smallest]);
        heapify_down(heap, smallest);
    }
}

// 6. En Acil Ýsteði Kuyruktan Alma (Ýþleme)
HttpRequest extract_min(MinHeap* heap) {
    if (heap->size <= 0) {
        // Kuyruk boþsa dummy (boþ) bir istek döndür
        HttpRequest empty_req = {-1, -1, false, ""};
        return empty_req;
    }
    
    // En tepedeki (en acil) isteði al
    HttpRequest min_req = heap->array[0];
    
    // En sondaki elemaný en tepeye taþý ve boyutu küçült
    heap->array[0] = heap->array[heap->size - 1];
    heap->size--;
    
    // Yeni tepe elemanýný aþaðýya doðru kaydýrarak aðacý düzenle
    if (heap->size > 0) {
        heapify_down(heap, 0);
    }
    
    return min_req;
}

// 7. Belleði Temizleme (Sýfýr Bellek Sýzýntýsý Kuralý)
void free_heap(MinHeap* heap) {
    if (heap) {
        if (heap->array) free(heap->array); // Önce içindeki diziyi yok et
        free(heap); // Sonra dýþ iskeleti yok et
    }
}
