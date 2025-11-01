#include "utility.h"
#include "regtypes.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

char *utf16le_decode(const uint16_t *src, int count) {
    if (!src || count <= 0) return NULL;

    // Max 3 bytes per UTF-16 code unit, +1 for null terminator
    char *dst = malloc(count * 3 + 1);
    if (!dst) return NULL;

    char *p = dst;

    for (int i = 0; i < count; i++) {
        uint16_t c = src[i];

        if (c <= 0x7F) {
            *p++ = c & 0x7F;
        } else if (c <= 0x7FF) {
            *p++ = 0xC0 | ((c >> 6) & 0x1F);
            *p++ = 0x80 | (c & 0x3F);
        } else {
            *p++ = 0xE0 | ((c >> 12) & 0x0F);
            *p++ = 0x80 | ((c >> 6) & 0x3F);
            *p++ = 0x80 | (c & 0x3F);
        }
    }

    *p = '\0';
    return dst;
}

bool is_cell_type(HCell *cell, const char *test_signature) {
    return memcmp(cell->signature, test_signature, 2) == 0;
}


bool is_notable_key(const char *key_path) {
    for (int i = 0; i < num_notable_keys; i++) {
	if (strcmp(notable_keys[i].key, key_path) == 0) {
	    return true;
	}
    }
    return false;
}
