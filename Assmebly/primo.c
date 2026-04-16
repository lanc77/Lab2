#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>
#include <errno.h>

int primo(int n);

int main(int argc, char *argv[]){

    // 1. Controllo se l'utente ha fornito un argomento
    if (argc != 2) {
        // Stampiamo l'errore su stderr (lo stream di errore standard)
        fprintf(stderr, "Errore: Devi fornire esattamente un numero.\n");
        fprintf(stderr, "Uso: %s <numero>\n", argv[0]);
        return 1; // Usciamo con un codice di errore
    }

    // 2. Convertiamo l'argomento (stringa) in un intero
    int n = atoi(argv[1]);

    // 3. Ora possiamo chiamare la funzione 'primo' con un intero
    printf(primo(n) ? "Primo\n" : "Non primo\n");
    
    return 0; // Uscita corretta
}