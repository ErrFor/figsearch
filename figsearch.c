#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int rows;
    int cols;
    unsigned char *pixels;
} Image;

int main(int argc, char *argv[]){
FILE *file = fopen(argv[2], "r");
if (file == NULL) {
    fprintf(stderr, "Error opening file\n");
    return 1;
}

int rows, cols;
if (fscanf(file, "%d %d", &rows, &cols) != 2) {
    fprintf(stderr, "Error reading matrix dimensions\n");
    fclose(file);
    return 1;
}

Image img;
img.rows = rows;
img.cols = cols;
img.pixels = malloc((size_t)rows * cols * sizeof(*img.pixels));
if (img.pixels == NULL) {
    fprintf(stderr, "Memory allocation failed\n");
    fclose(file);
    return 1;
}

size_t count = (size_t)rows * cols;
for (size_t i = 0; i < count; i++){
        if (fscanf(file, "%hhu", &img.pixels[i]) != 1) {
            fprintf(stderr, "Error reading pixel data\n");
            free(img.pixels);
            fclose(file);
            return 1;
    }
}

fclose(file);
free(img.pixels);

return 0;
}