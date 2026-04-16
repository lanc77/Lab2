#include <stdio.h>
#include <stdlib.h>

int main() {
    for (int i = 0; i < 5; i++) {
        printf("Iteration %d\n", i);
    }

    char * buffer = "ciao";
    char buffer2[10] = "hello";
    printf("%s", buffer2);


    int *p = malloc(10 * sizeof(int));
    for(int i = 0; i < 10; i++){
        p[i] = i;
    }

    for(int i = 0; i < 10; i++){
        printf("%d ", p[i]);
    }
    printf("\n");
    printf("%d", p[0]);
    free(p);
    return 0;

    
}