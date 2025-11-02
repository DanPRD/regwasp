#pragma once

#include <stdint.h>

#pragma pack(push, 1)

typedef struct BaseBlock {
    char signature[4];
    uint32_t primary_seq_num;
    uint32_t secondary_seq_num;
    uint64_t last_written_ts;
    uint32_t major_version;
    uint32_t minor_version;
    uint32_t file_type;
    uint32_t file_format;
    uint32_t root_cell_offset;
    uint32_t hbins_data_size;
    uint32_t clustering_factor;
    uint16_t file_name[32];
    uint8_t reserved_one[396];
    uint32_t checksum;
    uint8_t reserved_two[3576];
    uint32_t boot_type;
    uint32_t boot_recover;
} BaseBlock;


typedef struct HBin {
    char signature[4];
    uint32_t offset;
    uint32_t size;
    uint64_t reserved;
    uint64_t timestamp;
    uint32_t spare;
} HBin;


typedef struct HCell {
    uint32_t size;
    char signature[2];
} HCell;


typedef struct IndexLeaf {
    uint16_t num_elements;
    uint32_t key_node_offsets[];
} IndexLeaf;


typedef struct FastLeafElement {
    uint32_t key_node_offset;
    char name_hint[4];
} FastLeafElement;

typedef struct FastLeaf {
    uint16_t num_elements;
    FastLeafElement elements[];
} FastLeaf;


typedef struct HashLeafElement {
    uint32_t key_node_offset;
    uint32_t name_hash;
} HashLeafElement;

typedef struct HashLeaf {
    uint16_t num_elements;
    HashLeafElement elements[];
} HashLeaf;


typedef struct IndexRoot {
    uint16_t num_elements;
    uint32_t subkey_offsets[];
} IndexRoot;


typedef struct KeyNode {
    uint16_t flags;
    uint64_t last_written_timestamp;
    uint32_t access_bits;
    uint32_t parent_offset;
    uint32_t num_subkeys;
    uint32_t num_volatile_subkeys;
    uint32_t subkey_list_offset;
    uint32_t volatile_subkey_list_offset;
    uint32_t num_values;
    uint32_t values_list_offset;
    uint32_t security_offset;
    uint32_t class_name_offset;
    uint32_t max_subkey_name_length;
    uint32_t max_subkey_classname_length;
    uint32_t max_value_name_length;
    uint32_t max_value_data_size;
    uint32_t workvar;
    uint16_t name_length;
    uint16_t class_length;
    char name[];
} KeyNode;

typedef struct KeyValue {
    uint16_t name_length;
    uint32_t data_size;
    uint32_t data_offset;
    uint32_t data_type;
    uint16_t flags;
    uint16_t spare;
    char name[];
} KeyValue;

typedef struct KeySecurity {
    uint16_t reserved;
    uint32_t flink;
    uint32_t blink;
    uint32_t ref_count;
    uint32_t descriptor_size;
    char descriptor[];
} KeySecurity;

typedef struct BigData {
    uint16_t num_segments;
    uint32_t segment_list_offset;
} BigData;

typedef struct SAMFEntry {
    uint32_t signature;
    uint32_t flags;
    uint64_t last_login_time;
    uint64_t account_expires;
    uint64_t last_pasw_change;
    uint64_t unknown1;
    uint64_t last_incorrect_password;
    uint64_t unknown2;
    uint64_t unknown3;
    uint16_t unknown5;
    uint8_t  num_logins;
} SAMFEntry;

typedef struct SAMVEntry {
    uint32_t unknown0;
    uint32_t account_type;
    uint32_t unknown1;
    uint32_t username_offset;
    uint32_t username_length;
    uint16_t unknown2;
    uint32_t fullname_offset;
    uint32_t fullname_length;
    uint16_t unknown3;
    uint32_t comment_offset;
    uint32_t comment_length;
    uint8_t  unknown4[40];
    uint32_t driveletter_offset;
    uint32_t driveletter_length;
    uint32_t unknown5;
    uint32_t logonscript_offset;
    uint32_t logonscript_length;
    uint32_t unknown6;
    uint32_t profilepath_offset;
    uint32_t profilepath_length;
    uint32_t unknown7;
    uint32_t workstations_offset;
    uint32_t workstations_length;
    uint8_t  unknown8[28];
    uint32_t lmhash_offset;
    uint32_t lmhash_length;
    uint32_t unknown9;
    uint32_t nthash_offset;
    uint32_t nthash_length;
} SAMVEntry;


typedef struct SystemTime {
    uint16_t year;
    uint16_t month;
    uint16_t day_of_week;
    uint16_t day;
    uint16_t hour;
    uint16_t minute;
    uint16_t second;
    uint16_t milliseconds;
} SystemTime;


#pragma pack(pop)
