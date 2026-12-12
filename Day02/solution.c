

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int compare(const void* a, const void* b) {
    const char template[] = "rvbgyo";

    const char* pa = strchr(template, *(char*)a);
    const char* pb = strchr(template, *(char*)b);

    return (pa > pb) - (pa < pb);
}

int main(void) {
    const char colors[] = "roygbv";

    FILE* file = fopen("input.txt", "r");

    fseek(file, 0, SEEK_END);
    long len = ftell(file);
    rewind(file);
    char* input = malloc(sizeof(char) * len);
    fscanf(file, "%s", input);

    qsort(input, len, sizeof(char), compare);

    int sum = 0;
    char current = 'r';
    
    for (int i = 0; i < strlen(input); i++) {
        char next = input[i];
        const char* current_ptr = strchr(colors, current);
        const char* next_ptr = strchr(colors, next);

        if (current_ptr == NULL || next_ptr == NULL) {
            perror("Invalid input");
            return 1;
        }
        
        int current_index = current_ptr - colors;
        int next_index = next_ptr - colors;

        if ((next_index - current_index) <= 0) {
            sum += 6 - (current_index - next_index);
        } else {
            sum += next_index - current_index;
        }
        current = next;
    }

    printf("%d\n", sum);

    free(input);

    return 0;
}
