#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int rows;
    int cols;
    unsigned char *pixels;
} Image;

int main(int argc, char *argv[]){

    if(argc == 2 && strcmp(argv[1], "--help") == 0){
        printf("Usage:\n");
        printf("  %s --help\n", argv[0]);
        printf("  %s <command> <file>\n", argv[0]);
        printf("Commands:\n");
        printf("  test   - Validate the bitmap file.\n");
        printf("  hline  - Find the longest horizontal line.\n");
        printf("  vline  - Find the longest vertical line.\n");
        printf("  square - Find the largest square.\n");
        return 0;
    }

    if (argc != 3) {
        fprintf(stderr, "Invalid\n");
        return 1;
    }

    if(strcmp(argv[1], "test") != 0 && strcmp(argv[1], "hline") != 0 && strcmp(argv[1], "vline") != 0 && strcmp(argv[1], "square") != 0) {
        fprintf(stderr, "Invalid\n");
        return 1;
    }
    
    FILE *file = fopen(argv[2], "r");
    if (file == NULL) {
        fprintf(stderr, "Invalid\n");
        return 1;
    }

    int rows, cols;
    if (fscanf(file, "%d %d", &rows, &cols) != 2) {
        fprintf(stderr, "Invalid\n");
        fclose(file);
        return 1;
    }

    if (rows <= 0 || cols <= 0) {
        fprintf(stderr, "Invalid\n");
        fclose(file);
        return 1;
    }

    Image img;
    img.rows = rows;
    img.cols = cols;
    img.pixels = malloc((size_t)rows * cols * sizeof(*img.pixels));
    if (img.pixels == NULL) {
        fprintf(stderr, "Invalid\n");
        fclose(file);
        return 1;
    }

    int pixel;
    size_t count = (size_t)rows * cols;
    for (size_t i = 0; i < count; i++){
        if (fscanf(file, "%d", &pixel) != 1 || (pixel != 0 && pixel != 1)) {
            fprintf(stderr, "Invalid\n");
            free(img.pixels);
            fclose(file);
            return 1;
        }

        img.pixels[i] = pixel;
    }

    char extra;
    if (fscanf(file, " %c", &extra) == 1 || ferror(file)) {
        fprintf(stderr, "Invalid\n");
        free(img.pixels);
        fclose(file);
        return 1;
    }

    if (strcmp(argv[1], "test") == 0) {
        printf("Valid\n");
    }

    fclose(file);
    free(img.pixels);

    return 0;
}