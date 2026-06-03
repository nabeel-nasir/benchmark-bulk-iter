#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 100 million integers (~400MB) - exceeds standard stack limits
#define NUM_INTS 100000000

// Approach 1: Bulk I/O (Utilizes Primary Storage/RAM)
void bulk_process() {
    // Allocate memory in the HEAP segment to avoid stack overflow 
    int *data = (int *)malloc(NUM_INTS * sizeof(int));
    if (data == NULL) {
        printf("Heap allocation failed!\n");
        return;
    }

    FILE *in = fopen("input.txt", "r");
    if (!in) { free(data); return; }
    
    // Read all data into Primary Storage in one bulk operation [cite: 684]
    for (int i = 0; i < NUM_INTS; i++) {
        fscanf(in, "%d", &data[i]);
    }
    fclose(in);

    // Process data directly in RAM where the CPU can access it at high speed [cite: 242]
    for (int i = 0; i < NUM_INTS; i++) {
        data[i] *= 5;
    }

    // Write results back to Secondary Storage [cite: 687]
    FILE *out = fopen("output_bulk.txt", "w");
    if (out) {
        for (int i = 0; i < NUM_INTS; i++) {
            fprintf(out, "%d\n", data[i]);
        }
        fclose(out);
    }

    free(data); // Return memory to the heap
}

int main() {
    clock_t start, end;

    // Measure Bulk (RAM-focused)
    printf("Starting Bulk Process...\n");
    start = clock();
    bulk_process();
    end = clock();
    printf("Bulk Process Time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}