#define _GNU_SOURCE   // avverte che usiamo le estensioni GNU 
#include <stdio.h>    // permette di usare scanf printf etc ...
#include <stdlib.h>   // conversioni stringa/numero exit() etc ...
#include <stdbool.h>  // gestisce tipo bool (per variabili booleane)
#include <assert.h>   // permette di usare la funzione assert
#include <string.h>   // funzioni di confronto/copia/etc di stringhe
#include <errno.h>    // necessaria per usare errno

int main(int argc, char *argv[]){
  assert(argc>=3); // almeno 2 argomenti oltre al nome del programma

  for(int i=2;i<argc;i++) {
    FILE *f = fopen(argv[1], "r"); // apro il file in lettura (r sta per read)
    assert(f != NULL); // controllo che il file sia stato aperto correttamente
    int m = atoi(argv[i]); // converto l'argomento in intero
    assert(m>0); // m deve essere positivo

    const size_t size_nomefile = strlen(argv[1]) + strlen(argv[i]) + strlen(".") + 1; // calcolo la dimensione del nuovo nome file
    char *nomefile_nuovo = malloc(size_nomefile * sizeof(char)); // alloco memoria per il nuovo nome file
    assert(nomefile_nuovo != NULL); // controllo che l'allocazione sia andata a buon fine
    snprintf(nomefile_nuovo, size_nomefile, "%s.%s", argv[1], argv[i]); // creo il nuovo nome file
    FILE *f2 = fopen(nomefile_nuovo, "w"); // apro il file in scrittura
    assert(f2 != NULL); // controllo che il file sia stato aperto correttamente

    for(int j = 0; !feof(f); j++){
      int num; 
      int e = fscanf(f,"%d",&num);
      if(e==EOF) break;
      if(e!=1) {
        fprintf(stderr, "Contenuto illegale nel file\n");
        free(nomefile_nuovo);
        fclose(f);
        return 1; 

    }
      if(num % m == 0) {
        fprintf(f2, "%d ", num); // scrivo il numero nel file se è multiplo di m
      }
    }

    fclose(f); // chiudo il file dopo la lettura
    fclose(f2); // chiudo il file dopo la scrittura
    free(nomefile_nuovo); // libero la memoria allocata per il nome del file
  }


}