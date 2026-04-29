#include "xerrori.h"
// abbreviamo la chiamata alle funzioni x...
#define QUI __LINE__,__FILE__


// gestione di heap mediante condition variable
// per fare si che le stampe riflettano l'effettivo ordine
// delle operazioni queste sono effettuate quando il 
// mutex è sempre bloccato 

// struct che tiene traccia della memoria disponibile e 
// contiene le variabili cond/mutex per regolarne l'utilizzo
typedef struct {
  pthread_cond_t  *cv; // condition variable
  pthread_mutex_t *mu; // mutex
  int MB;       // memoria attualmente disponibile
} heap;

// simula allocazione con spazio limitato
void richiedi(heap *h, int n) {
  xpthread_mutex_lock(h->mu,QUI);      //acquisisco il mutex per proteggere l'accesso alla variabile MB, che tiene traccia della memoria disponibile, 
                                       //e garantire che solo un thread alla volta possa accedere a questa variabile per evitare condizioni di gara.

  fprintf(stderr,"[%2d] Richiesti: %3d\n", gettid()%100, n);  //stamp su stderr mostrare che un thread ha richiesto una certa quantità di mem.


  while(n>h->MB) {  //controllo se la quantità di mem richiesta sia maggiore della mem attualmente disponibile. se è vero devo attendere che ci sia abbastanza mem disponibile   
    fprintf(stderr,"[%2d] Negati: %3d\n", gettid()%100, n);
    xpthread_cond_wait(h->cv,h->mu,QUI);  //mette il thread in attesa sulla c.v. e rilascia il mutex permettendo.

  }
  h->MB -= n;    // se invece la quantità e disponibile la sottraggo indicando che è stata allocata
  fprintf(stderr,"[%2d] Assegnati: %3d. Rimanenti: %4d\n\n", gettid()%100,
          n,h->MB);
  xpthread_mutex_unlock(h->mu,QUI);  //rilascio il mutex dopo aver allocato la memoria, permettendo ad altri thread di accedere alla variabile MB per allocare o liberare memoria.
}

// deallocazione di n unità di memeoria
void libera(heap *h, int n) {
  xpthread_mutex_lock(h->mu,QUI);   //acquisisco il mutex per proteggere l'accesso alla var MB
  h->MB += n;   // incremento la memoria disponibile indicando che è stata liberata

  xpthread_cond_broadcast(h->cv,QUI);   //segnalo a tutti i thread in attesa sulla c.v. che potrebbe esserci abbastanza memoria disponibile per soddisfare le loro richieste, 
                                        //in modo che possano svegliarsi e verificare nuovamente se la quantità di memoria richiesta è ora disponibile.


  fprintf(stderr,"[%2d] Restituiti: %3d. Rimanenti: %4d\n\n", gettid()%100,  //stampo 
          n,h->MB);
  xpthread_mutex_unlock(h->mu,QUI);   //rilascio la mutex
}


// codice thread tipo 1, chiede 10,20,...,50
void *tipo1(void *v) {
  heap *h = (heap *) v;
  for(int i=1;i<=5;i++) {
    int m = 10*i;
    richiedi(h,m);
    sleep(1);
    libera(h,m);
  }
  return NULL;
}

// codice thread tipo 2, chiede 15,25,...,55
void *tipo2(void *v) {
  heap *h = (heap *) v;
  for(int i=1;i<=5;i++) {
    int m = 10*i+5;
    richiedi(h,m);
    sleep(1);
    libera(h,m);
  }
  return NULL;
}


int main(int argc, char *argv[])
{
  // controlla numero argomenti
  if(argc!=3) {
      printf("Uso: %s mem numT\n",argv[0]);
      return 1;
  }
  int mem = atoi(argv[1]);  //mem: quantità di mem totale disponibile, usata per inizializzare la variabile MB nella struct heap, che tiene traccia della memoria disponibile.
  int nt = atoi(argv[2]);  //nt: numero di thread da creare, usato per creare e gestire i thread che eseguono le funzioni tipo1 e tipo2, che simulano l'allocazione e la deallocazione di memoria usando la struct heap.
  assert(nt>1);

  // inizializza heap 
  pthread_cond_t c = PTHREAD_COND_INITIALIZER;  // inizializza la condition variable c, che viene usata per mettere i thread in attesa quando la quantità di memoria richiesta non è disponibile e per svegliare i thread quando la memoria viene liberata.
  pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;  // inizializza il mutex m, che viene usato per proteggere l'accesso alla variabile MB nella struct heap, garantendo che solo un thread alla volta possa accedere a questa variabile per evitare condizioni di gara.
  heap h;  //crea una variabile di tipo heap, che è una struct che tiene traccia della memoria disponibile e contiene le variabili cond/mutex per regolarne l'utilizzo.
  h.cv = &c; h.mu = &m;  // inizializza i campi della struct heap, assegnando la condition variable c al campo cv e il mutex m al campo mu,
                        // in modo che la struct heap possa utilizzare queste variabili per gestire la sincronizzazione tra i thread che accedono alla memoria.
  h.MB = mem;  //inizalizzo il campo MB di heap con la mem passata come argomento
  
  // esegue i thread
  pthread_t t[nt]; // array di identificatori di thread, usato per creare e gestire i thread che eseguono le funzioni tipo1 e tipo2, che simulano l'allocazione e la deallocazione di memoria usando la struct heap.
  // esegue un thread tipo1
  xpthread_create(&t[0],NULL,&tipo1,&h,QUI);  //creo un thread che esegue il codice della funzione tipo1
  for(int i=1;i<nt;i++)
    // esegue nt-1 thread di tipo 2
    xpthread_create(&t[i],NULL,&tipo2,&h,QUI); // creeo nt -1 thread che eseguono il codice della funzione tipo2

  // attende terminazione thread e termina
  for(int i=0;i<nt;i++)
    xpthread_join(t[i],NULL,QUI);  //la join permette al main di non proseguire con le istruzioni fino a quando tutti i thread non hanno finito di eseguire il loro codice

   //termino il programma deallocando lo spazio dela cd e del mutex 
  xpthread_cond_destroy(&c,QUI);
  xpthread_mutex_destroy(&m,QUI);
  
  fprintf(stderr,"Terminato con memoria: %d\n",h.MB);
  return 0;
}