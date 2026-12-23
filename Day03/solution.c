

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#define SIZE 141
#define TREE '#'

typedef struct Point {
    int y;
    int x;
} Point;

Point* grow_array(Point* array, size_t* len) {
    *len *= 1.5;
    return realloc(array, *len * sizeof(Point));
}

int main(void) {
    FILE* file = fopen("input.txt", "r");

    char (*lines)[SIZE + 1] = malloc(SIZE * sizeof(*lines));
    if (!lines) {
        return 1;
    }

    for (int i = 0; i < SIZE; i++) {
        if (fscanf(file, "%141s", lines[i]) != 1) {
            free(lines);
            return 1;
        }
    }

    size_t size = 128;
    int counter = 0;
    size_t trees_num = 0;

    Point* trees = calloc(size, sizeof(Point));

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (lines[i][j] != TREE) continue;

            if (size == trees_num) {
                trees = grow_array(trees, &size);
                if (trees == NULL) return 1;
            }

            trees[trees_num++] = (Point){i, j};
        }
    }
    
    for (int i = 0; i < trees_num; i++) {
        Point A = trees[i];
        for (int j = 0; j < trees_num; j++) {
            if (i == j) continue;
            Point B = trees[j];
            Point A_B = {B.y - A.y, B.x - A.x};
            Point rotated = {A_B.x, -A_B.y};
            Point C = {B.y + rotated.y, B.x + rotated.x};
            if (C.x >= SIZE || C.x < 0 || C.y >= SIZE || C.y < 0) continue;
            if (lines[C.y][C.x] != TREE) continue;
            Point D = {A.y + rotated.y, A.x + rotated.x};
            if (D.x >= SIZE || D.x < 0 || D.y >= SIZE || D.y < 0) continue;
            if (lines[D.y][D.x] != TREE) continue;
            counter++;
        }
    }

    counter /= 4;
    printf("%d\n", counter);
    free(lines);
    return 0;
}
