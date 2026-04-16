#define _GNU_SOURCE   // avverte che usiamo le estensioni GNU 
#include <stdio.h>    // permette di usare scanf printf etc ...
#include <stdlib.h>   // conversioni stringa/numero exit() etc ...
#include <stdbool.h>  // gestisce tipo bool (per variabili booleane)
#include <assert.h>   // permette di usare la funzione assert
#include <string.h>   // funzioni di confronto/copia/etc di stringhe
#include <errno.h>    // necessaria per usare errno

void termina(char *messaggio)
{
  perror(messaggio);
  exit(1);
}


void merge(char **a, int na, char **c, int nc, char **b)
{
  assert(a!=NULL);
  assert(c!=NULL);
  assert(b!=NULL);
  assert(na>0);
  assert(nc>0);
  
  int i=0; // indice per a[]
  int j=0; // indice per c[]
  int k=0; // indice per b[]
  
  // scorro a[] e c[] e copio il minore in b[]
  while(i<na && j<nc) {
    
    if(strlen(a[i])<strlen(c[j])) {
      b[k] = a[i];
      i++;
    } else {
      b[k] = c[j];
      j++;
    }
    k++;
  }
  
  // copio il resto di a[] in b[]
  while(i<na) {
    b[k] = a[i];
    i++;
    k++;
  }
  
  // copio il resto di c[] in b[]
  while(j<nc) {
    b[k] = c[j];
    j++;
    k++;
  }
  // asserzioni aggiunte da GM perché non si sa mai
  assert(i==na);
  assert(j==nc);
  assert(k==na+nc); 
}

// funzione mergesort ricorsiva
void mergesort(char **a, int n) // al posto di a[] posso scrivere *a
{
  assert(a!=NULL);
  assert(n>0);
  
  // caso base
  if(n==1) return;
  
  int n1 = n/2;       // dimensione prima parte
  int n2 = n - n1 ;   // dimensione seconda parte
  assert(n1+n2==n);   // verifico che sto considerando tutti gli elementi
  
  // ordino a[0...n1-1]
  mergesort(a,n1);
  // ordino a[n1...n-1]
  mergesort(&a[n1],n2); // &a[n1] potevo scriverlo a+n1
  
  // ora ho le due metà ordinate devo fare il merge
  char **b = malloc(n*sizeof(*b));
  if(b==NULL) termina("malloc fallita nel merge");
  merge(a,n1,&a[n1],n2,b);  
  // copio il risultato da b[] ad a[]
  for(int i=0;i<n;i++)
    a[i] = b[i];
  
  free(b); // dealloco array temporaneao b[]
}



int main(int argc, char *argv[]){
    assert(argc>2); // almeno 2 argomenti oltre al nome del programma

    char **parole = NULL ;
    int n = 0; 

    for(int i = 1 ; i < argc ; i++){
        char **tmp = realloc(parole, (n + 1) * sizeof(char *));
        if(tmp == NULL){ // controllo che la realloc sia andata a buon fine
            fprintf(stderr, "Memoria insufficiente\n");
            free(parole);
            return 1;   
        }
        tmp[n] = argv[i];
        parole = tmp; // aggiorno il puntatore all'array di parole
        n++;
    }
    // a questo putno n contiene il numero di parole lette e parole[0] ... parole[n-1] contengono le parole lette

    printf("Parole lette dal comando:\n");
    for(int i = 0; i < n; i++){
        printf("%s\n", parole[i]);
    }

    mergesort(parole, n);
    printf("Parole ordinate per lunghezza:\n");
    for(int i = 0; i < n; i++){
        printf("%s\n", parole[i]);
    }   

    free(parole);
    return 0; 

}


