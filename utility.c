#include "utility.h"
#include "regtypes.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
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
	if (pattern_includes_key(notable_keys[i].key, key_path)) {
	    return true;
	}
    }
    return false;
}



const NotableValue *find_notable_value(const char *key_path, const char *value_name, size_t name_len) {
    for (int i = 0; i < num_notable_keys; i ++) {
	if (pattern_includes_key(notable_keys[i].key, key_path)) {
	    for (int j = 0; j < notable_keys[i].num_values; j++) {
		if (strncmp(value_name, notable_keys[i].values[j].value_name, name_len) == 0 && strlen(notable_keys[i].values[j].value_name) == name_len) {
		    return &notable_keys[i].values[j];
		}
	    }
	}
    }
    return NULL;
}



bool pattern_includes_key(const char *pattern, const char *key) {
    size_t pattern_len = strlen(pattern);
    if (pattern_len > 1 && pattern[pattern_len - 2] == '\\' && pattern[pattern_len - 1] == '*') {
        size_t prefix_len = pattern_len - 2;

        if (strncmp(pattern, key, prefix_len) == 0) {

            const char *rhs = key + prefix_len;
            if (rhs[0] != '\\') {
                return false;
            }
            rhs++;
            if (strchr(rhs, '\\') == NULL && rhs[0] != '\0') {
                return true;
            }
        }
        return false;
    }

    return strcmp(pattern, key) == 0;
}


char *filetime_to_utc(uint64_t filetime) {
    time_t unix_time = (time_t)((filetime / WINDOWS_TICK) - SEC_TO_UNIX_EPOCH);

    struct tm t;
    gmtime_r(&unix_time, &t);

    char *buf = malloc(32);
    if (!buf) return NULL;

    if (strftime(buf, 32, "%Y-%m-%d %H:%M:%S", &t) == 0) {
        free(buf);
        return NULL;
    }

    return buf;
}

char *unix_to_utc(uint64_t unixtime) {
    time_t timestamp = (time_t)unixtime;
    struct tm t;
    gmtime_r(&timestamp, &t);

    char *buf = malloc(32);
    if (!buf) return NULL;

    if (strftime(buf, 32, "%Y-%m-%d %H:%M:%S", &t) == 0) {
        free(buf);
        return NULL;
    }

    return buf;
}


char *systemtime_to_utc(uint8_t *systemtime) {
    SystemTime *st = (SystemTime *)systemtime;
    char *buf = malloc(32);
    int n = snprintf(buf, 32, "%04u-%02u-%02u %02u:%02u:%02u", 
       st->year, st->month, st->day, st->hour, st->minute, st->second);
    if (n < 0 || n > 32) {
	free(buf);
	return NULL;
    }
    return buf;
}
