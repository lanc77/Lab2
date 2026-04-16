#define _GNU_SOURCE   // avverte che usiamo le estensioni GNU 
#include <stdio.h>    // permette di usare scanf printf etc ...
#include <stdlib.h>   // conversioni stringa/numero exit() etc ...
#include <stdbool.h>  // gestisce tipo bool (per variabili booleane)
#include <assert.h>   // permette di usare la funzione assert
#include <string.h>   // funzioni di confronto/copia/etc di stringhe
#include <errno.h>    // necessaria per usare errno

/*crivere un programma reverse che stampa sullo schermo gli argomenti passati sulla linea di comando 
(escluso il nome del programma) con i caratteri in ordine inverso. Ad esempio, scrivendo
reverse sole azzurro 123
l'output dovrebbe essere

elos
orruzza
321*/

int main(int argc, char *argv[]){
    if(argc<2){ // se non ci sono almeno 2 argomenti
        fprintf(stderr, "Usage: %s <nomefile>\n", argv[0]); // messaggio di errore
        return 1;
    }

    for(int i =1; i<argc; i++){ // ciclo per ogni argomento (escluso il nome del programma)
        size_t len = strlen(argv[i]); // calcolo la lunghezza dell'argomento
        for(int j = len -1; j>=0; j--){ // ciclo all'indietro per stampare i caratteri in ordine inverso
            printf("%c", argv[i][j]); // stampo il carattere
        }
        printf("\n"); // vado a capo dopo ogni argomento
    }
    return 0;

    


}