

#include <stdio.h>
#include <stdlib.h>
#define SIZE 141
#define TREE '#'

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

    int counter = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (lines[i][j] != TREE) continue;

            for (int k = j + 1; k < SIZE; k++) {
                if (lines[i][k] != TREE) continue;
                int diff = k - j;

                if (i + diff >= SIZE) break;
                if (lines[i + diff][j] == TREE && lines[i + diff][k] == TREE) {
                    counter++;
                }
            }
        }
    }

    printf("%d\n", counter);
    free(lines);
    return 0;
}
