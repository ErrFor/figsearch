# FigSearch

Simple C program for finding geometric shapes in monochrome bitmap images.

The program reads a bitmap from a text file and searches for the longest horizontal and vertical lines or the largest square formed by black pixels.

## Features

- Bitmap loading and input validation
- Longest horizontal and vertical line detection
- Largest square detection based on its perimeter, regardless of interior pixels
- Selection of the topmost and then leftmost shape when multiple shapes have the same maximum size
- Dynamic memory allocation using a one-dimensional pixel array
- Command-line interface with built-in help

## Build

```bash
gcc -std=c23 -Wall -Wextra -Werror -pedantic figsearch.c -o figsearch
```

A compiler with C23 support is required.

## Usage

Show available commands:
```bash
./figsearch --help
```

Validate a bitmap file:
```bash
./figsearch test obrazek.txt
```

Find the longest horizontal line:
```bash
./figsearch hline obrazek.txt
```

Find the longest vertical line:
```bash
./figsearch vline obrazek.txt
```

Find the largest square:
```bash
./figsearch square obrazek.txt
```

## Input Format

The first two numbers specify the image dimensions (rows and columns), followed by the pixel values in row-major order. Numbers are separated by whitespace.

- `0` represents a white pixel.
- `1` represents a black pixel.

Example bitmap (`obrazek.txt`):

```text
4 5
0 0 1 1 1
0 0 1 0 1
1 0 1 1 1
1 1 1 1 1
```

## Example Output

| Command | Output |
| --- | --- |
| `./figsearch test obrazek.txt` | `Valid` |
| `./figsearch hline obrazek.txt` | `3 0 3 4` |
| `./figsearch vline obrazek.txt` | `0 2 3 2` |
| `./figsearch square obrazek.txt` | `0 2 2 4` |

Coordinates are zero-based and printed in the format `R1 C1 R2 C2`, representing the starting and ending row and column of the detected shape.

If no black pixels are present, the search commands print `Not found`. Invalid bitmap files are reported as `Invalid` on standard error.

The project was created as part of the IZP course at FIT VUT.