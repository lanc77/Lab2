//Riscrivere il programma heap.c in modo che gestisca l'heap utilizzando le funzioni zem_up e zem_down invece delle funzioni libera e richiedi.

#include "xerrori.h"
// abbreviamo la chiamata alle funzioni x...
#define QUI __LINE__,__FILE__   

//----------------------------------------------------------------

//incollo il codice del programma zem.c


// struttura rappresentante il semaforo
typedef struct {
  int tot;  // valore del semaforo, non deve mai diventare negativo
  pthread_cond_t cond;   // condition variable
  pthread_mutex_t mutex; // mutex associato alla condition variable
} zem;


// inzializza semaforo al valore q
// deve essere chiamata (una volta sola!) prima di up e down
void zem_init(zem *z, int q)
{
  assert(q>=0);
  z->tot = q;
  xpthread_cond_init(&z->cond,NULL,QUI);
  xpthread_mutex_init(&z->mutex,NULL,QUI);
}

// analoga alla sem_wait (operazione P di Dijkstra)
void zem_down(zem *z, int q)
{
  assert(q>0);
  pthread_mutex_lock(&z->mutex);
  while(z->tot-q<0)
    pthread_cond_wait(&z->cond,&z->mutex);
  z->tot -= q;
  pthread_mutex_unlock(&z->mutex);
}

// analoga alla sem_post (operazione V di Dijkstra)
void zem_up(zem *z, int q)
{
  assert(q>0);
  pthread_mutex_lock(&z->mutex);
  z->tot+=q;
  pthread_cond_broadcast(&z->cond);
  pthread_mutex_unlock(&z->mutex);
}

// ----------------------------------------------------


// gestione di heap mediante zem


// codice thread tipo 1, chiede 10,20,...,50
void *tipo1(void *v) {
  zem *h = (zem *) v;
  for(int i=1;i<=5;i++) {
    int m = 10*i;
    zem_down(h,m);
    sleep(1);
    zem_up(h,m);
  }
  return NULL;
}

// codice thread tipo 2, chiede 15,25,...,55
void *tipo2(void *v) {
  zem *h = (zem *) v;
  for(int i=1;i<=5;i++) {
    int m = 10*i+5;
    zem_down(h,m);
    sleep(1);
    zem_up(h,m);
  }
  return NULL;
}




int main(int argc, char *argv[]){
    if(argc!=3) {
        fprintf(stderr,"Uso: %s <MB>\n",argv[0]);
        exit(1);
    }

    int mem = atoi(argv[1]);  //mem: quantità di mem totale disponibile, usata per inizializzare la variabile MB nella struct heap, che tiene traccia della memoria disponibile.
    int nt = atoi(argv[2]);  //nt: numero di thread da creare, usato per creare e gestire i thread che eseguono le funzioni tipo1 e tipo2, che simulano l'allocazione e la deallocazione di memoria usando la struct heap.
    assert(nt>1);

    // inizializza heap 
    zem h;  //crea una variabile di tipo heap, che è una struct che tiene traccia della memoria disponibile e contiene le variabili cond/mutex per regolarne l'utilizzo.
    zem_init(&h,mem);  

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
    xpthread_cond_destroy(&h.cond,QUI);
    xpthread_mutex_destroy(&h.mutex,QUI);
  
    fprintf(stderr,"Terminato con memoria: %d\n",h.tot);
    return 0;
}





