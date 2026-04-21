#ifndef RFC_PARSER_H
#define RFC_PARSER_H

#include <stdbool.h>

// Gelen her bir að isteðini temsil eden Veri Yapýsý
typedef struct {
    int request_id;       // Ýsteðin kimliði 
    int urgency;          // RFC 9213'e göre aciliyet (0 = En acil, 7 = En az acil)
    bool incremental;     // Parça parça iþlenebilir mi?
    char raw_header[128]; // Gelen orijinal metin
} HttpRequest;

// ÝÞTE BENÝM YAZMAYI UNUTTUÐUM O KRÝTÝK SATIR:
HttpRequest parse_priority_header(int id, const char* header_string);

#endif
