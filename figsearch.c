#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Bitmap stored as a one-dimensional array in row-major order
typedef struct {
    int rows;
    int cols;
    unsigned char *pixels;
} Image;

typedef struct {
    int r1, c1, r2, c2;
} Figure;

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

// Loads and validates a bitmap from a text file
// Returns false if the file is invalid or cannot be loaded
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

// Converts two-dimensional coordinates to a one-dimensional array index
unsigned char get_pixel(const Image *img, int row, int col) {
    return img->pixels[(size_t)row * img->cols + col];
}

// Update only for a strictly longer line to preserve
// the first occurrence when multiple lines have equal length
bool find_hline(const Image *img, Figure *result) {
    int max_length = 0;
    for(int row = 0; row < img->rows; row++) {
        int current_length = 0;
        for(int col = 0; col < img->cols; col++) {
            if(get_pixel(img, row, col) == 1) {
                current_length++;
                if(current_length > max_length) {
                    max_length = current_length;
                    result->r1 = row;
                    result->c1 = col - current_length + 1;
                    result->r2 = row;
                    result->c2 = col;
                }
            }else {
                current_length = 0;
            }
        }
    }
    return max_length > 0;
}

// For lines of equal length, prefer the one starting in the uppermost row
bool find_vline(const Image *img, Figure *result) {
    int max_length = 0;
    for(int col = 0; col < img->cols; col++) {
        int current_length = 0;
        for(int row = 0; row < img->rows; row++) {
            if(get_pixel(img, row, col) == 1) {
                current_length++;
                int start_row = row - current_length + 1;
                if(current_length > max_length ||
                   (current_length == max_length && start_row < result->r1)) {
                    max_length = current_length;
                    result->r1 = start_row;
                    result->c1 = col;
                    result->r2 = row;
                    result->c2 = col;
                }
            }else {
                current_length = 0;
            }
        }
    }
    return max_length > 0;
}

// Check all four sides of the square, ignoring its interior
bool is_square(const Image *img, int row, int col, int size) {
    int end_row = row + size - 1;
    int end_col = col + size - 1;

    for (int i = 0; i < size; i++) {
        if (get_pixel(img, row, col + i) != 1 ||
            get_pixel(img, end_row, col + i) != 1 ||
            get_pixel(img, row + i, col) != 1 ||
            get_pixel(img, row + i, end_col) != 1) {
            return false;
        }
    }

    return true;
}

// Search from the largest possible square to the smallest
// The first valid square satisfies both size and position requirements
bool find_square(const Image *img, Figure *result) {
    int max_size = img->rows < img->cols ? img->rows : img->cols;

    for (int size = max_size; size > 0; size--) {
        for (int row = 0; row <= img->rows - size; row++) {
            for (int col = 0; col <= img->cols - size; col++) {
                if (is_square(img, row, col, size)) {
                    result->r1 = row;
                    result->c1 = col;
                    result->r2 = row + size - 1;
                    result->c2 = col + size - 1;
                    return true;
                }
            }
        }
    }

    return false;
}

int main(int argc, char *argv[]) {

    if(argc == 2 && strcmp(argv[1], "--help") == 0) {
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
    } else {
        Figure result;
        bool found = false;

        if (strcmp(argv[1], "hline") == 0)
            found = find_hline(&img, &result);
        
        else if (strcmp(argv[1], "vline") == 0)
            found = find_vline(&img, &result);

        else if (strcmp(argv[1], "square") == 0)
            found = find_square(&img, &result);

        if (found) 
            printf("%d %d %d %d\n", result.r1, result.c1, result.r2, result.c2);
        else
            printf("Not found\n");
    }

    free(img.pixels);

    return 0;
}