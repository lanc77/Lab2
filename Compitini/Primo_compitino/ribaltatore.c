#define _GNU_SOURCE   // avverte che usiamo le estensioni GNU 
#include <stdio.h>    // permette di usare scanf printf etc ...
#include <stdlib.h>   // conversioni stringa/numero exit() etc ...
#include <stdbool.h>  // gestisce tipo bool (per variabili booleane)
#include <assert.h>   // permette di usare la funzione assert
#include <string.h>   // funzioni di confronto/copia/etc di stringhe
#include <errno.h>    // necessaria per usare errno
/* Scrivere un programma che invocato dalla linea di comando scrivendo

main infile outfile
legge tutte le stringhe dal file di testo infile e le riscrive su outfile in ordine inverso. Ad esempio, se infile contiene

Mattarella
Napolitano
Ciampi
Scalfaro
Cossiga
Pertini
il file outfile deve contenere

Pertini
Cossiga
Scalfaro
Ciampi
Napolitano
Mattarella */

int main(int argc, char *argv[]){
    if(argc!=3){ // se non ci sono esattamente 3 argomenti
        fprintf(stderr, "Usage: %s <nomefile>\n", argv[0]); // messaggio di errore
        return 1;
    }

    char **parole = NULL;  // array dinamico di stringhe

    FILE *f = fopen(argv[1], "r"); // apro il file in lettura (r sta per read)
    assert(f != NULL); // controllo che il file sia stato aperto correttamente

    int n; // numero di parole lette

    for(n = 0; !feof(f); n++){ // ciclo fino a fine file
        char **tmp = realloc(parole, (n + 1) * sizeof(char *)); // rialloco memoria per una parola in più
        if(tmp == NULL){ // controllo che la realloc sia andata a buon fine
            fprintf(stderr, "Memoria insufficiente\n");
            free(parole);
            fclose(f);
            return 1;   
        }
        parole = tmp; // aggiorno il puntatore all'array di parole
        fscanf(f, "%ms", &parole[n]);  // leggo una parola dal file e la salvo nell'array
        
    }
    fclose(f); // chiudo il file dopo la lettura

    // a questo putno n contiene il numero di parole lette e parole[0] ... parole[n-1] contengono le parole lette

    assert(n > 0); // controllo che sia stata letta almeno una parola
    assert(parole != NULL); // controllo che l'array di parole non sia NULL

    f = fopen(argv[2], "w"); // apro il file in scrittura
    assert(f != NULL); // controllo che il file sia stato aperto correttamente

    for(int i = n-1; i>=0; i--){
        fprintf(f, "%s", parole[i]); 
        fprintf(f, "\n");
    }

    for(int i = 0; i < n; i++){ // ciclo per deallocare ogni parola
        free(parole[i]); // dealloco la singola parola
    }
    free(parole); // dealloco l'array di parole
    fclose(f); // chiudo il file

    return 0; 

}