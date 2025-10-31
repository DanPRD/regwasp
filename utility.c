#include "utility.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <wchar.h>



char *utf16le_decode(uint16_t *src, int count) {
    wchar_t wbuf[count];
    for (size_t i = 0; i < count; i++) {
	wbuf[i] = (wchar_t)src[i];
    }

    wbuf[count] = L'\0';

    char *dst = malloc(count*4 + 1);
    size_t n = wcstombs(dst, wbuf, count*4+1); 
    if (n == (size_t)-1) {
	free(dst);
	return NULL;
    }
    return dst;
}
