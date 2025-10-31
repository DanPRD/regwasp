
#pragma once

#include <stdint.h>

static_assert(true);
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
    char file_name[64];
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
    uint16_t signature;
} HCell;


typedef struct IndexLeaf {
    char signature[2];
    uint16_t num_elements;
    uint32_t key_node_offsets[];
} IndexLeaf;


typedef struct FastLeafElement {
    uint32_t key_node_offset;
    char name_hint[4];
} FastLeafElement;

typedef struct FastLeaf {
    char signature[2];
    uint16_t num_elements;
    FastLeafElement elements[];
} FastLeaf;


typedef struct HashLeafElement {
    uint32_t key_node_offset;
    uint32_t name_hash;
} HashLeafElement;

typedef struct HashLeaf {
    char signature[2];
    uint16_t num_elements;
    HashLeafElement elements[];
} HashLeaf;


typedef struct IndexRoot {
    char signature[2];
    uint16_t num_elements;
    uint32_t subkey_offsets[];
} IndexRoot;


typedef struct KeyNode {
    char signature[2];
    uint16_t flags;
    uint64_t last_written_timestamp;
    uint32_t access_bits;
    uint32_t parent_offset;
    uint32_t num_subkeys;
    uint32_t num_volatile_subkeys;
    uint32_t subkey_list_offset;
    uint32_t volatile_subkey_list_offset;
    uint32_t num_keyvals;
    uint32_t values_list_offset;
    uint32_t security_offset;
    uint32_t class_name_offset;
    uint32_t max_subkey_name_length;
    uint32_t max_value_name_length;
    uint32_t max_value_data_size;
    uint32_t workvar;
    uint16_t name_length;
    uint16_t class_length;
} KeyNode;

typedef struct KeyValue {
    char signature[2];
    uint16_t name_length;
    uint32_t data_size;
    uint32_t data_offset;
    uint32_t data_type;
    uint16_t flags;
    uint16_t spare;
    char name[];
} KeyValue;

typedef struct KeySecurity {
    char signature[2];
    uint16_t reserved;
    uint32_t flink;
    uint32_t blink;
    uint32_t ref_count;
    uint32_t descriptor_size;
    char descriptor[];
} KeySecurity;

typedef struct BigData {
    char signature[2];
    uint16_t num_segments;
    uint32_t segment_list_offset;
} BigData;



#pragma pack(pop)
