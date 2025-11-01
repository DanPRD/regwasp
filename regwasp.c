#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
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

void parse_cell(Hive *hive, HCell *cell, const char *parent_path) {


    if (is_cell_type(cell, INDEX_LEAF)) {
	printf("indexleaf");
    } else if (is_cell_type(cell, FAST_LEAF)) {
	printf("fastleaf");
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
	// skip HCell Header with sizeof(uint32_t), value list has no signature
	uint32_t *values = (uint32_t *)(hive->data + nk->values_list_offset + HBINS_OFFSET + sizeof(uint32_t));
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
	//printf("KEY: %s		VALUENAME: %.*s\n",parent_path, key_val->name_length, key_val->name);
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

	switch (key_val->data_type) {
	    case REG_EXPAND_SZ:
	    case REG_SZ: {
		//printf("\n\nKEY: %s		VALUENAME: %.*s\n", parent_path, key_val->name_length, key_val->name);
		//printf("STRING: %s (size: %d)\n", utf16le_decode((uint16_t *)data, data_size), data_size/2);
		if (is_notable_key(parent_path)) {
		    printf("Found Notable Key,Value %s\\%.*s : %s\n", parent_path, key_val->name_length, key_val->name, utf16le_decode((uint16_t *)data, data_size));
		}
		break;
	    }
	    case REG_DWORD: {
		uint32_t val = *(uint32_t *)data;
		//printf("DWORD: %u\n", val);
		break;
	    }
	    case REG_QWORD: {
		uint64_t val = *(uint64_t *)data;
		//printf("QWORD: %lu\n", val);
		break;
	    }
	    case REG_BINARY: {
		//printf("Binary (%u bytes)\n", data_size);
		break;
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
    printf("FileType: %.4s\n", base_header->signature);
    char *name = utf16le_decode(base_header->file_name, sizeof(base_header->file_name));
    printf("FileName: %s\n", name);
    printf("HBINS size: %d\n", base_header->hbins_data_size);

    uint32_t root_cell_offset = base_header->root_cell_offset + HBINS_OFFSET;
    HCell *root_cell_header = (HCell *)(hive->data + root_cell_offset);
    if(is_cell_type(root_cell_header, KEY_NODE)) {
	KeyNode *root_cell = (KeyNode *)(root_cell_header + 1);
	printf("Num values: %d\nNum subkeys: %d\n", root_cell->num_values, root_cell->num_subkeys);	
	HCell *subkey_cell = (HCell *)(hive->data + root_cell->subkey_list_offset + HBINS_OFFSET);
	parse_cell(hive, subkey_cell, "");
	    
    }

    


    free(name);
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


