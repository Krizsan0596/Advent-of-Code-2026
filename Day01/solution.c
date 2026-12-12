

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Frequency {
    int number;
    int count;
} Frequency;

int compare(const void* a, const void* b) {
    return (((Frequency*)b)->count - ((Frequency*)a)->count);
}

int main(void) {
    FILE* file = fopen("input.txt", "r");

    int count = 0;
    int temp;
    while (fscanf(file, "%d", &temp) == 1) {
        count++;
    }

    rewind(file);

    int* nums = malloc(sizeof(int) * count);
    for (int i = 0; i < count; i++) {
        fscanf(file, "%d", &nums[i]);
    }
    fclose(file);

    Frequency* freqs = malloc(sizeof(Frequency) * count);
    int index = 0;

    for (int i = 0; i < count; i++) {
        bool match = false;
        for (int j = 0; j < index; j++) {
            if (freqs[j].number == nums[i]) {
                freqs[j].count++;
                match = true;
                break;
            }
        }
        if (!match) {
            freqs[index].number = nums[i];
            freqs[index].count = 1;
            index++;
        }
    }

    qsort(freqs, index, sizeof(Frequency), compare);
    
    printf("%d %d %d", freqs[0].number, freqs[1].number, freqs[2].number);

    printf("\n%d", freqs[0].number * freqs[1].number * freqs[2].number);

    printf("\n%d", freqs[index - 1].number * freqs[index - 2].number * freqs[index - 3].number);

    free(freqs);
    free(nums);

    return 0;
}
