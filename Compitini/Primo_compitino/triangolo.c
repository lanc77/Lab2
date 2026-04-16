#define _GNU_SOURCE   // avverte che usiamo le estensioni GNU 
#include <stdio.h>    // permette di usare scanf printf etc ...
#include <stdlib.h>   // conversioni stringa/numero exit() etc ...
#include <stdbool.h>  // gestisce tipo bool (per variabili booleane)
#include <assert.h>   // permette di usare la funzione assert
#include <string.h>   // funzioni di confronto/copia/etc di stringhe
#include <errno.h>    // necessaria per usare errno
/*
Esercizio 2
Scrivere un programma triangolo che invocato scrivendo:

triangolo nomefile
legge da nomefile le stringhe contenute in esso e le salva in un array. Successivamente crea un file nomefile.triangolo
contenente nella riga i-esima le parole dalla i-esima alla prima in ordine inverso. Ad esempio, se il file di input si
chiama moria e contiene le parole dite amici ed entrate il file di output deve chiamarsi moria.triangolo e contentere le 4 righe:

dite
amici dite
ed amici dite
entrate ed amici dite
L'esercizio verrà considerato corretto solamente se la memoria verrà gestita in maniera dinamica e correttamente
deallocata (verrà utilizzato valgrind per la verifica).
*/

/*
int *leggi_file(FILE *f, int *num_elementi)
{
  assert(f!=NULL); // il file deve essere valido
  int capacita=10; // dimensione attuale dell'array
  int messi=0; // numero di elementi attualmente nell'array
  int *a = malloc(capacita*sizeof(int));
  if(a==NULL)
    termina("Memoria insufficiente");
    
  while(true){
    int n;
    int e = fscanf(f,"%d",&n);
    if(e==EOF) break;
    if(e!=1) termina("Contenuto illegale nel file");
    // ho letto un intero dal file ed è stato messo in n
    // questa parte di reallocazione dell'array
    // è la stessa che abbiamo già visto in scrivi_primi.c
    if(messi==capacita) {
        // ingrandisco l'array
        capacita = capacita*2;
        a = realloc(a,capacita*sizeof(int));
        if(a==NULL)
          termina("realloc fallita");
    }
    assert(capacita>messi);
    a[messi] = n;
    messi += 1;
  }
  // ho letto tutti gli elementi
  capacita = messi;
  a = realloc(a,capacita*sizeof(int));
  if(a==NULL)
    termina("realloc fallita");  
  // salvo il numero di elementi e restituisco l'array  
  *num_elementi = messi;
  return a;  
} 

*/

int main(int argc, char *argv[]){
    if(argc!=2){ // se non ci sono esattamente 2 argomenti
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

    const size_t size_nomefile = strlen(argv[1]) + strlen(".triangolo") + 1; // calcolo la dimensione del nuovo nome file
    char *nomefile_nuovo = malloc(size_nomefile * sizeof(char)); // alloco memoria per il nuovo nome file
    assert(nomefile_nuovo != NULL); // controllo che l'allocazione sia andata a buon fine
    snprintf(nomefile_nuovo, size_nomefile, "%s.triangolo", argv[1]); // creo il nuovo nome file

    f = fopen(nomefile_nuovo, "w"); // apro il file in scrittura
    assert(f != NULL); // controllo che il file sia stato aperto correttamente

    for(int i = 0; i < n; i++){ // ciclo per ogni parola
        for(int j = i; j>= 0; j--){ // ciclo all'indietro dalla i-esima parola alla prima
            fprintf(f, "%s", parole[j]); // scrivo la parola nel file
            if(j > 0){
                fprintf(f, " "); // aggiungo uno spazio tra le parole
            }
        }
        fprintf(f, "\n"); // vado a capo dopo ogni riga
    }

    for(int i = 0; i < n; i++){ // ciclo per deallocare ogni parola
        free(parole[i]); // dealloco la singola parola
    }
    free(parole); // dealloco l'array di parole
    free(nomefile_nuovo); // dealloco il nome del file
    fclose(f); // chiudo il file
}