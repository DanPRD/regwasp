#include <stdio.h>
#include <stdlib.h>





char *read_file(const char *filename) {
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
    
    char *file_contents = malloc(sizeof(char) * (file_size+1));

    size_t size_read = fread(file_contents, 1, file_size, fstream);
    if (ferror(fstream) != 0) {
	fputs("Error reading from file", stderr);
    }

    file_contents[file_size] = '\0';
    fclose(fstream);

    return file_contents;
}

int main(int argc, char * argv[]) {
    if (argc != 2) {
	printf("Usage: %s <file>", argv[0]);
    }
    
    
    char *file_contents = read_file(argv[1]);
    if (file_contents == NULL) {
	return EXIT_FAILURE;
    }
    fwrite(file_contents, 1, 8, stdout);


    return 0;

}


