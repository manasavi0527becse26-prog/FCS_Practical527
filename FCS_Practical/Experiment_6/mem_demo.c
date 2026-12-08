#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    void *initial_break = sbrk(0);
    printf("Initial program break : %p\n", initial_break);

    /* Extend heap break by 4096 bytes */
    if (sbrk(4096) == (void *)-1) {
        perror("sbrk failed");
        return EXIT_FAILURE;
    }
    printf("Break after sbrk(4096): %p\n", sbrk(0));

    /* Dynamic heap allocation using malloc */
    int size = 250;
    int *numbers = (int *)malloc(size * sizeof(int));
    if (numbers == NULL) {
        perror("malloc failed");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < size; i++) {
        numbers[i] = (i + 1) * 10;
    }

    printf("Allocated %zu bytes at : %p\n", size * sizeof(int), (void *)numbers);
    printf("Value at numbers[50]  : %d\n", numbers[50]);
    printf("Break after malloc()  : %p\n", sbrk(0));

    free(numbers);
    printf("Allocated memory freed.\n");
    return EXIT_SUCCESS;
}
