#define _GNU_SOURCE   // avverte che usiamo le estensioni GNU 
#include <stdio.h>    // permette di usare scanf printf etc ...
#include <stdlib.h>   // conversioni stringa/numero exit() etc ...
#include <stdbool.h>  // gestisce tipo bool (per variabili booleane)
#include <assert.h>   // permette di usare la funzione assert
#include <string.h>   // funzioni di confronto/copia/etc di stringhe
#include <errno.h>    // necessaria per usare errno


typedef struct {
    int primo;
    int secondo;
} coppia;


void termina(char *messaggio)
{
  perror(messaggio);
  exit(1);
}


void merge(char **a, int na, char **c, int nc, char **b) // merge fatta a lezione ma di stringhe
{
  assert(a!=NULL);
  assert(c!=NULL);
  assert(b!=NULL);
  assert(na>0);
  assert(nc>0);
  
  int i=0; 
  int j=0;
  int k=0; 
  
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
  
  while(i<na) {
    b[k] = a[i];
    i++;
    k++;
  }
  
  while(j<nc) {
    b[k] = c[j];
    j++;
    k++;
  }

  assert(i==na);
  assert(j==nc);
  assert(k==na+nc); 
}


void mergesort(char **a, int n) 
{
  assert(a!=NULL);
  assert(n>0);
  
  if(n==1) return;
  
  int n1 = n/2;       
  int n2 = n - n1 ;   
  assert(n1+n2==n);   
  
  
  mergesort(a,n1);
  mergesort(&a[n1],n2); 
  
  char **b = malloc(n*sizeof(*b));
  if(b==NULL) termina("malloc fallita nel merge");
  merge(a,n1,&a[n1],n2,b);  
  for(int i=0;i<n;i++)
    a[i] = b[i];
  
  free(b);
}


void merge_coppie(coppia *a, int na, coppia *c, int nc, coppia *b) // merge fatta a lezione ma di coppie
{
  assert(a!=NULL);
  assert(c!=NULL);
  assert(b!=NULL);
  assert(na>0);
  assert(nc>0);
  
  int i=0; 
  int j=0;
  int k=0; 
  
  while(i<na && j<nc) {
    if(a[i].primo == c[j].primo){
      if(a[i].secondo < c[j].secondo){
        b[k] = a[i];
        i++;
      } else {
        b[k] = c[j];
        j++;
      }
    } else if(a[i].primo<c[j].primo){
      b[k] = a[i];
      i++;
    } else {
      b[k] = c[j];
      j++;
    }
    k++;
  }
  
  while(i<na) {
    b[k] = a[i];
    i++;
    k++;
  }
  
  while(j<nc) {
    b[k] = c[j];
    j++;
    k++;
  }

  assert(i==na);
  assert(j==nc);
  assert(k==na+nc); 
}


void mergesort_coppie(coppia *a, int n) 
{
  assert(a!=NULL);
  assert(n>0);
  
  if(n==1) return;
  
  int n1 = n/2;       
  int n2 = n - n1 ;   
  assert(n1+n2==n);   
  
  
  mergesort_coppie(a,n1);
  mergesort_coppie(&a[n1],n2); 
  
  coppia *b = malloc(n*sizeof(*b));
  if(b==NULL) termina("malloc fallita nel merge");
  merge_coppie(a,n1,&a[n1],n2,b);  
  for(int i=0;i<n;i++)
    a[i] = b[i];
  
  free(b);
}

int main(int argc, char* argv[]){
    if(argc!=2){ // se non ci sono esattamente 2 argomenti
        fprintf(stderr, "Usage: %s <nomefile>\n", argv[0]);
        return 1;
    }

    char **parole = NULL;
    int n;
    FILE *f = fopen(argv[1], "r");
    assert(f != NULL);

    //inserisco dentro all'array parole le parole lette dal file e dentro n il numero
    for(n = 0; !feof(f); n++){    
        char **tmp = realloc(parole, (n + 1) * sizeof(char *)); 
        if(tmp == NULL){ 
            fprintf(stderr, "Memoria insufficiente\n");
            free(parole);
            fclose(f);
            return 1;   
        }
        parole = tmp; 
        fscanf(f, "%ms", &parole[n]); 
    
    }
    fclose(f);

    assert(n>0); 
    assert(parole!=NULL);

    const size_t size_nomefile = strlen(argv[1]) + strlen(".ordinato") + 1; 
    char *nomefile_nuovo = malloc(size_nomefile * sizeof(char)); 
    assert(nomefile_nuovo != NULL); 
    snprintf(nomefile_nuovo, size_nomefile, "%s.ordinato", argv[1]); 

    f = fopen(nomefile_nuovo, "w"); 
    assert(f != NULL);

    mergesort(parole, n);

    for(int i = 0; i<n; i++){
        fprintf(f, "%s\n", parole[i]);
    }
    fclose(f);
    free(nomefile_nuovo);

    //seconda parte del compito

    coppia *coppie = malloc((n) * sizeof(coppia));
    assert(coppie != NULL);

    const size_t size_nomefile2 = strlen(argv[1]) + strlen(".prima") + 1; 
    char *nomefile_nuovo2 = malloc(size_nomefile2 * sizeof(char)); 
    assert(nomefile_nuovo2 != NULL); 
    snprintf(nomefile_nuovo2, size_nomefile2, "%s.prima", argv[1]); 

    f = fopen(nomefile_nuovo2, "w"); 
    assert(f != NULL);

    for(int i = 0; i < n; i++){
        int c1 = 0; //conto i caratteri # di ogni parola
        for(int j = 0; j < strlen(parole[i]); j++){
            if(parole[i][j] == '#'){
                c1++;
            }
        }
        coppie[i].primo = c1; 
        coppie[i].secondo = strlen(parole[i]); 
        fprintf(f, "%d %d\n", coppie[i].primo, coppie[i].secondo);
    }
    fclose(f);
    free(nomefile_nuovo2);

    const size_t size_nomefile3 = strlen(argv[1]) + strlen(".dopo") + 1; 
    char *nomefile_nuovo3 = malloc(size_nomefile3 * sizeof(char)); 
    assert(nomefile_nuovo3 != NULL); 
    snprintf(nomefile_nuovo3, size_nomefile3, "%s.dopo", argv[1]); 

    f = fopen(nomefile_nuovo3, "w"); 
    assert(f != NULL);
    mergesort_coppie(coppie, n);
    for(int i = 0; i < n; i++){ 
        fprintf(f, "%d %d\n", coppie[i].primo, coppie[i].secondo);
    }
    fclose(f);
    free(nomefile_nuovo3);

    free(coppie);



    for(int i = 0; i < n; i++){ 
        free(parole[i]); 
    }
    free(parole);
    return 0;





}