#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int rows;
    int cols;
    unsigned char *pixels;
} Image;

void print_help(const char *program_name) {
    printf("Usage:\n");
    printf("  %s --help\n", program_name);
    printf("  %s <command> <file>\n", program_name);
    printf("Commands:\n");
    printf("  test   - Validate the bitmap file.\n");
    printf("  hline  - Find the longest horizontal line.\n");
    printf("  vline  - Find the longest vertical line.\n");
    printf("  square - Find the largest square.\n");
}

bool load_image(const char *filename, Image *img) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return false;
    }

    if (fscanf(file, "%d %d", &img->rows, &img->cols) != 2 ||
        img->rows <= 0 || img->cols <= 0) {
        fclose(file);
        return false;
    }

    size_t count = (size_t)img->rows * img->cols;

    img->pixels = malloc(count * sizeof(*img->pixels));
    if (img->pixels == NULL) {
        fclose(file);
        return false;
    }

    for (size_t i = 0; i < count; i++) {
        int pixel;
        if (fscanf(file, "%d", &pixel) != 1 || (pixel != 0 && pixel != 1)) {
            free(img->pixels);
            fclose(file);
            return false;
        }
        img->pixels[i] = pixel;
    }

    char extra;
    if (fscanf(file, " %c", &extra) == 1 || ferror(file)) {
        free(img->pixels);
        fclose(file);
        return false;
    }

    fclose(file);
    return true;
}

int main(int argc, char *argv[]){

    if(argc == 2 && strcmp(argv[1], "--help") == 0){
        print_help(argv[0]);
        return 0;
    }

    if (argc != 3) {
        fprintf(stderr, "Invalid\n");
        return 1;
    }

    if(strcmp(argv[1], "test") != 0 &&
       strcmp(argv[1], "hline") != 0 && 
       strcmp(argv[1], "vline") != 0 && 
       strcmp(argv[1], "square") != 0) {
        fprintf(stderr, "Invalid\n");
        return 1;
    }
    
    Image img;
    if (!load_image(argv[2], &img)) {
        fprintf(stderr, "Invalid\n");
        return 1;
    }

    if (strcmp(argv[1], "test") == 0) {
        printf("Valid\n");
    }

    free(img.pixels);

    return 0;
}