#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <wchar.h>
#include "regtypes.h"
#include "utility.h"

typedef struct Hive {
    uint8_t *data;
    size_t size;
} Hive;


Hive *read_hive(const char *filename) {
    FILE *fstream = fopen(filename, "rb");
    
    if (fstream == NULL) {
	perror("Unable to open file");
	return NULL;
    }

    if (fseek(fstream, 0, SEEK_END) != 0) {
	perror("unable to seek in file");
	return NULL;
    }

    long file_size = ftell(fstream);
    if (file_size == -1) {
	perror("unable to read file size");
	return NULL;
    }
    rewind(fstream);
    
    uint8_t *file_contents = malloc(sizeof(char) * (file_size+1));

    size_t size_read = fread(file_contents, 1, file_size, fstream);
    if ((ferror(fstream) != 0) || (size_read != file_size)) {
	fputs("Error reading from file", stderr);
	free(file_contents);
	return NULL;
    }

    fclose(fstream);

    if (memcmp(file_contents, "regf", 4) != 0) {
	printf("Error: file is not a registry hive");
	free(file_contents);
	return NULL;
    }
    
    Hive *hive = malloc(sizeof(Hive));
    hive->data = file_contents;
    hive->size = file_size;
    return hive;
}

void parse_sam_user_data(Hive *hive, KeyNode *nk) {
    char *username;
    char *last_login;
    char *last_incorrect_password;
    char *last_password_change;
    char *password_hint;
    uint32_t *values = (uint32_t *)(hive->data + nk->values_list_offset + HBINS_OFFSET + sizeof(uint32_t));
    for (int i = 0; i < nk->num_values; i ++) {
	HCell * key_cell = (HCell *)(hive->data + values[i] + HBINS_OFFSET);
	if (is_cell_type(key_cell, KEY_VALUE)) {
	    KeyValue * key_val = (KeyValue *)(key_cell +1);
	    uint8_t *data = (uint8_t *)(hive->data + key_val->data_offset + HBINS_OFFSET + sizeof(uint32_t));
	    if (key_val->name_length == 1 && key_val->name[0] == 'F' && key_val->data_type == REG_BINARY) {
		SAMFEntry *entry = (SAMFEntry *)data;
		last_login = filetime_to_utc(entry->last_login_time);
		last_incorrect_password = filetime_to_utc(entry->last_incorrect_password);
		last_password_change = filetime_to_utc(entry->last_pasw_change);
	    } else if (key_val->name_length == 1 && key_val->name[0] == 'V' && key_val->data_type == REG_BINARY) {
		SAMVEntry *entry = (SAMVEntry *)data;
		username = utf16le_decode((uint16_t *)(data + entry->username_offset +0xCC), entry->username_length/2);
	    } else if (strncmp(key_val->name, "UserPasswordHint", key_val->name_length) == 0 && key_val->data_type == REG_BINARY) {
		password_hint = utf16le_decode((uint16_t *)data, key_val->data_size/2);
	    }
	}
    }

    printf(" ┗┳━ %s\n", username ? username : "-");
    printf("  ┗┳━ %-30s %s\n", "Last Login", last_login ? last_login : "-");
    printf("   ┣━ %-30s %s\n", "Last Incorrect Password", last_incorrect_password ? last_incorrect_password: "-");
    printf("   ┣━ %-30s %s\n", "Last Password Change",  last_password_change ? last_password_change : "-");
    printf("   ┗━ %-30s %s\n", "Password Hint",  password_hint ? password_hint : "-");
}

void parse_cell(Hive *hive, HCell *cell, const char *parent_path) {


    if (is_cell_type(cell, INDEX_LEAF)) {
	printf("indexleaf");
    } else if (is_cell_type(cell, FAST_LEAF)) {
	FastLeaf *leaf = (FastLeaf *)(cell +1);
	for (int i = 0; i < leaf->num_elements; i++) {
	    HCell *child_cell = (HCell *)(hive->data + leaf->elements[i].key_node_offset + HBINS_OFFSET);
	    parse_cell(hive, child_cell, parent_path);
	}
    } else if (is_cell_type(cell, HASH_LEAF)) {
	HashLeaf *leaf = (HashLeaf *)(cell + 1);
	for (int i = 0; i < leaf->num_elements; i++) {
	    HCell *child_cell = (HCell *)(hive->data + leaf->elements[i].key_node_offset + HBINS_OFFSET);
	    parse_cell(hive, child_cell, parent_path);
	}
    } else if (is_cell_type(cell, INDEX_ROOT)) {
	IndexRoot *root = (IndexRoot *)(cell + 1);
	for (int i = 0; i < root->num_elements; i++) {
	    HCell * list_cell = (HCell *)(hive->data + root->subkey_offsets[i] + HBINS_OFFSET);
	    parse_cell(hive, list_cell, parent_path);
	}
    } else if (is_cell_type(cell, KEY_NODE)) {
	KeyNode *nk = (KeyNode *)(cell + 1);


	char full_path[1024];
	if (parent_path && *parent_path) {
	    snprintf(full_path, sizeof(full_path), "%s\\%.*s",
		     parent_path, nk->name_length, nk->name);
	} else {
	    snprintf(full_path, sizeof(full_path), "%.*s",
		     nk->name_length, nk->name);
	}

	// detect SAM user keys
	if (strcmp(parent_path, "SAM\\Domains\\Account\\Users") == 0 && 
	    nk->num_subkeys == 0 &&
	    strncmp("Names", nk->name, nk->name_length) != 0
	) {
	    parse_sam_user_data(hive, nk);
	}


	// skip HCell Header with sizeof(uint32_t), value list has no signature
	uint32_t *values = (uint32_t *)(hive->data + nk->values_list_offset + HBINS_OFFSET + sizeof(uint32_t));
	if (is_notable_key(full_path) && nk->num_values > 0) {
	    printf("\n┣┳ %s\n", full_path);
	}
	for (int i = 0; i < nk->num_values; i ++) {
	    HCell * key_cell = (HCell *)(hive->data + values[i] + HBINS_OFFSET);
	    parse_cell(hive, key_cell, full_path);
	}
	if (nk->num_subkeys > 0 && nk->subkey_list_offset != 0xffffffff) {
	    HCell *subkeys = (HCell *)(hive->data + nk->subkey_list_offset + HBINS_OFFSET);
	    parse_cell(hive, subkeys, full_path);
	}

    } else if (is_cell_type(cell, KEY_VALUE)) {
	KeyValue * key_val = (KeyValue *)(cell +1);
	uint32_t data_size;
	uint8_t *data;
	if (key_val->data_size != 0) {
	    if (key_val->data_size >> 31 & 1) {
		// clear MSB
		data_size = key_val->data_size & 0x7FFFFFFF;
		data = (uint8_t *)&key_val->data_offset;
	    } else {
		// make sure to remove HCell header
		data = (uint8_t *)(hive->data + key_val->data_offset + HBINS_OFFSET + sizeof(uint32_t));
		data_size = key_val->data_size;

	    }
	}
	const NotableValue *value = find_notable_value(parent_path, key_val->name, key_val->name_length);
	if (value) {
	    switch (value->display_type) {
		case WINDOWS_FILETIME: {
		    if (key_val->data_size != 8) return;
		    char *timestamp = filetime_to_utc(*(uint64_t *)data);
		    printf(" ┣━ %-24.*s  %s\n", key_val->name_length, key_val->name, timestamp);
		    free(timestamp);
		    break;
		}
		case UNIX_TIME: {
		    if (key_val->data_type != REG_DWORD) return;
		    char *timestamp = unix_to_utc(*(uint32_t *)data);
		    printf(" ┣━ %-24.*s  %s\n", key_val->name_length, key_val->name, timestamp);
		    free(timestamp);
		    break;
		}
		case WINDOWS_SYSTEMTIME: {
		    if (key_val->data_size != 16) return;
		    char *timestamp = systemtime_to_utc(data);
		    printf(" ┣━ %-24.*s  %s\n", key_val->name_length, key_val->name, timestamp);
		    free(timestamp);
		    break;
		}
		case UTF16LE: {
		    char *value_data = utf16le_decode((uint16_t *)data, data_size);
		    printf(" ┣━ %-24.*s  %s\n", key_val->name_length, key_val->name, value_data);
		    free(value_data);
		    break;
		}
		case NUMBER: {
		    switch (key_val->data_type) {
			case REG_DWORD: {
			    printf(" ┣━ %-24.*s  %d\n", key_val->name_length, key_val->name, *(uint32_t *)data);
			    break;
			}
			case REG_QWORD: {
			    printf(" ┣━ %-24.*s  %lu\n", key_val->name_length, key_val->name, *(uint64_t *)data);
			}
		    }
		    break;
		}
		case HEX: {
		    printf(" ┣━ %-24.*s  ", key_val->name_length, key_val->name);
		    for (int i = 0; i < data_size; i++) {
			printf("%02x ", data[i]);
		    }
		    printf("\n");
		    break;
		}
	    }
	}

    } else if (is_cell_type(cell, KEY_SECURITY)) {
	printf("keysecurity");
    } else if (is_cell_type(cell, BIG_DATA)) {
	printf("bigdata");
    }

}



int parse_hive(Hive *hive) {
    if (hive->size < sizeof(BaseBlock)) {
	printf("Error reading file: not enough data");
	return 0;
    }
    BaseBlock *base_header = (BaseBlock *)hive->data;
    char *name = utf16le_decode(base_header->file_name, sizeof(base_header->file_name));
    printf("Hive: %s\n", name);
    free(name);
    uint32_t root_cell_offset = base_header->root_cell_offset + HBINS_OFFSET;
    HCell *root_cell_header = (HCell *)(hive->data + root_cell_offset);

    if(is_cell_type(root_cell_header, KEY_NODE)) {
	KeyNode *root_cell = (KeyNode *)(root_cell_header + 1);
	HCell *subkey_cell = (HCell *)(hive->data + root_cell->subkey_list_offset + HBINS_OFFSET);
	parse_cell(hive, subkey_cell, "");
    }

    return 1;
}

int main(int argc, char * argv[]) {
    if (argc != 2) {
	printf("Usage: %s <file>", argv[0]);
    }

    Hive *hive = read_hive(argv[1]);
    if (hive == NULL) {
	return EXIT_FAILURE;
    }
    parse_hive(hive);

    return 0;

}


