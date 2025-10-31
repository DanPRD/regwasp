#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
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


int parse_hive(Hive *hive) {
    if (hive->size < sizeof(BaseBlock)) {
	printf("Error reading file: not enough data");
	return 0;
    }
    BaseBlock *base_header = (BaseBlock *)hive->data;
    printf("FileType: %.4s\n", base_header->signature);
    char *name = utf16le_decode(base_header->file_name, 32);
    printf("FileName: %s\n", name);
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


