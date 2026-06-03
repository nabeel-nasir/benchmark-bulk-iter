#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 100 million integers (~400MB) - exceeds standard stack limits
#define NUM_INTS 100000000

// Helper function to create the data file if it doesn't exist
void generate_input_file() {
    FILE *fp = fopen("input.txt", "w");
    if (!fp) return;
    for (int i = 0; i < NUM_INTS; i++) {
        fprintf(fp, "%d\n", i);
    }
    fclose(fp);
}

int main() {
    clock_t start, end;

    printf("Generating %d integers in input.txt...\n", NUM_INTS);
    generate_input_file();

    return 0;
}