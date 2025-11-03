#pragma once

#include "regtypes.h"
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#define HBINS_OFFSET 4096
#define KEY_NODE "nk"
#define INDEX_LEAF "li"
#define FAST_LEAF "lf"
#define HASH_LEAF "lh"
#define INDEX_ROOT "ri"
#define KEY_VALUE "vk"
#define KEY_SECURITY "sk"
#define BIG_DATA "db"

#define REG_NONE 0x0
#define REG_SZ 0x1
#define REG_EXPAND_SZ 0x2
#define REG_BINARY 0x3
#define REG_DWORD 0x4
#define REG_DWORD_BIG_ENDIAN 0x5
#define REG_LINK 0x6
#define REG_MULTI_SZ 0x7
#define REG_RESOURCE_LIST 0x8
#define REG_FULL_RESOURCE_DESCRIPTOR 0x9
#define REG_RESOURCE_REQUIREMENTS_LIST 0xa
#define REG_QWORD 0xb

#define WINDOWS_TICK 10000000ULL
#define SEC_TO_UNIX_EPOCH 11644473600ULL


enum ValueDisplayType {
    WINDOWS_FILETIME,
    UNIX_TIME,
    UTF16LE,
    NUMBER,
    WINDOWS_SYSTEMTIME,
    HEX
};

typedef struct NotableValue {
    const char *value_name;
    const enum ValueDisplayType display_type;
} NotableValue;

typedef struct NotableKey {
    const char *key;
    const NotableValue *values;
    const size_t num_values;
} NotableKey;

extern const NotableKey notable_keys[];

extern const size_t num_notable_keys;


char *utf16le_decode(const uint16_t *src, int count);

bool is_cell_type(HCell *cell, const char *test_signature);

bool is_notable_key(const char *key_path);

const NotableValue *find_notable_value(const char *key_path, const char *value_name, size_t name_len);

bool pattern_includes_key(const char *pattern, const char *key);

char *filetime_to_utc(uint64_t filetime);

char *systemtime_to_utc(uint8_t *systemtime);

char *unix_to_utc(uint64_t unixtime);
