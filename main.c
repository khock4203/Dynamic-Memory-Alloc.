#include "hmalloc.h"
#include <stdio.h>

int main() {
    printf("Example 2\n");

    void *a = hmalloc(32);
    printf("Allocated a (32 bytes) @ %p\n", a);
    
    void *b = hmalloc(8);
    printf("Allocated b (8 bytes  @ %p\n", b);

			 
    hfree(a);
    hfree(b);

    printf("\nAfter freeing a and b:\n");
    traverse();

    return 0;
}
