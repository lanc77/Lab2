
#include "xerrori.h"
#define QUI __LINE__,__FILE__


// Possibile soluzione al problema lettori/scrittori
// Questa soluzione senza l'uso di wpending è unfair per gli scrittori 
// che potrebbero essere messi in attesa indefinitaa
// se continuano ad arrivare lettori

// questo programma mostra come usare una condition variable per sincronizzare thread che accedono a una risorsa condivisa in modo diverso (lettori e scrittori),
// garantendo che i lettori possano accedere alla risorsa contemporaneamente, ma i scrittori abbiano accesso esclusivo alla risorsa, evitando condizioni di
// gara e garantendo l'equità tra lettori e scrittori. La struct rw contiene i dati necessari per gestire la sincronizzazione tra i thread lettori e scrittori,
// inclusi il numero di lettori attivi, lo stato di scrittura, il numero di scrittori in attesa, la condition variable e il mutex associato alla condition variable.

typedef struct {
  int readers; // numero di lettori attivi
  bool writing;  // stato di scrittura, true se c'è uno scrittore attivo, false altrimenti
  int wpending;  // numero di scrittori in attesa, usato per garantire l'equità tra lettori e scrittori, 
                 //evitando che i scrittori vengano messi in attesa indefinita se continuano ad arrivare lettori.
    
  pthread_cond_t cond;   // condition variable 
  pthread_mutex_t mutex; // mutex associato alla condition variable
} rw;


// inizializza rw, ne scrittori ne lettori 
void rw_init(rw *z)  
{
  z->readers = z->wpending = 0; 
  z->writing = false;
  xpthread_cond_init(&z->cond,NULL,QUI);
  xpthread_mutex_init(&z->mutex,NULL,QUI);
}

// inizio uso da parte di un reader
void read_lock(rw *z)
{
  fprintf(stderr,"%2d read request\n", gettid()%100);  
  pthread_mutex_lock(&z->mutex);
  // se si elimina il test su z->wpending si ha la soluzione unfair per gli scrittori 
  while(z->writing==true || z->wpending>0)
    pthread_cond_wait(&z->cond, &z->mutex);   // attende fine scrittura
  z->readers++;
  pthread_mutex_unlock(&z->mutex);
}

// fine uso da parte di un reader
void read_unlock(rw *z)
{
  fprintf(stderr,"%2d read completed\n", gettid()%100);
  pthread_mutex_lock(&z->mutex);
  assert(z->readers>0);     // ci deve essere almeno un reader (me stesso)
  assert(!z->writing);      // non ci devono essere writer 
  z->readers--;             // cambio di stato       
  if(z->readers==0) 
    pthread_cond_signal(&z->cond); // da segnalare ad un solo writer
  pthread_mutex_unlock(&z->mutex);
}
  
// inizio uso da parte di un writer  
void write_lock(rw *z)
{
  fprintf(stderr,"%2d write request\n", gettid()%100);
  pthread_mutex_lock(&z->mutex);
  z->wpending += 1;
  while(z->writing || z->readers>0)
    // attende fine scrittura o lettura
    pthread_cond_wait(&z->cond, &z->mutex);   
  z->writing = true;
  z->wpending -= 1;
  pthread_mutex_unlock(&z->mutex);
}

// fine uso da parte di un writer
void write_unlock(rw *z)
{
  fprintf(stderr,"%2d write completed\n", gettid()%100);
  pthread_mutex_lock(&z->mutex);
  assert(z->writing);
  z->writing=false;               // cambio stato
  // segnala a tutti quelli in attesa 
  pthread_cond_broadcast(&z->cond);  
  pthread_mutex_unlock(&z->mutex);
}


void *lettore(void *arg)
{
  rw *z = (rw *)arg;  // cast del puntatore arg al tipo rw, in modo da poter accedere ai campi della struct rw che contiene i dati necessari per gestire la sincronizzazione tra i thread lettori e scrittori.
  read_lock(z);  
  sleep(1);
  read_unlock(z);
  return NULL;
}

void *scrittore(void *arg)
{
  rw *z = (rw *)arg;   
  write_lock(z);
  sleep(1);
  write_unlock(z);
  return NULL;
}



int main(int argc, char *argv[])
{
  rw z;   // variabile condivisa tra i thread lettori e scrittori, che contiene i dati necessari per gestire la sincronizzazione tra i thread lettori e scrittori, 
          //inclusi il numero di lettori attivi, lo stato di scrittura, il numero di scrittori in attesa, la condition variable e il mutex associato alla condition variable.
  rw_init(&z);  // chiammo la funzione rw_init per inizializzare la variabile rw

  // thread che usano la rw
  pthread_t t[20];   // array di identificatori di thread, usato per creare e gestire i thread lettori e scrittori che accedono alla variabile rw condivisa.
  int i=0;

  // creo 20 thread, alcuni lettori e alcuni scrittori, che accedono alla variabile rw condivisa per testare la sincronizzazione tra i thread lettori e scrittori,
  xpthread_create(&t[i++],NULL, &lettore, &z, QUI);
  xpthread_create(&t[i++],NULL, &lettore, &z, QUI);
  xpthread_create(&t[i++],NULL, &scrittore, &z, QUI);
  xpthread_create(&t[i++],NULL, &lettore, &z, QUI);
  xpthread_create(&t[i++],NULL, &lettore, &z, QUI);
  xpthread_create(&t[i++],NULL, &lettore, &z, QUI);
  xpthread_create(&t[i++],NULL, &lettore, &z, QUI);
  xpthread_create(&t[i++],NULL, &lettore, &z, QUI);
  xpthread_create(&t[i++],NULL, &lettore, &z, QUI);
  xpthread_create(&t[i++],NULL, &scrittore, &z, QUI);
  xpthread_create(&t[i++],NULL, &lettore, &z, QUI);
  xpthread_create(&t[i++],NULL, &lettore, &z, QUI);
  xpthread_create(&t[i++],NULL, &lettore, &z, QUI);
  xpthread_create(&t[i++],NULL, &lettore, &z, QUI);



  // attendo tutti i thread altrimenti terminano tutti
  for(int j=0; j<i; j++)
    xpthread_join(t[j],NULL,QUI);
  assert(z.wpending==0);
  assert(z.writing==false);
  assert(z.readers==0);
  return 0;
}
