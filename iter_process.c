#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 100 million integers (~400MB) - exceeds standard stack limits
#define NUM_INTS 100000000

// Approach 2: Iterative I/O (Frequent Secondary Storage Access)
void iterative_process() {
    int val;
    FILE *in = fopen("input.txt", "r");
    FILE *out = fopen("output_iterative.txt", "w");
    if (!in || !out) return;

    // Frequent access to Secondary Storage for every integer processed [cite: 649, 750]
    for (int i = 0; i < NUM_INTS; i++) {
        if (fscanf(in, "%d", &val) == 1) {
            val *= 5; // CPU processes value, then writes it back out
            fprintf(out, "%d\n", val);
        }
    }
    
    fclose(in);
    fclose(out);
}

int main() {
    clock_t start, end;

    // Measure Iterative (Disk-focused)
    printf("Starting Iterative Process...\n");
    start = clock();
    iterative_process();
    end = clock();
    printf("Iterative Process Time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}