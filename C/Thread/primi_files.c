/*
 * Esempio paradigma 1 produttore - p consumatori
 * Il produttore legge interi dai file sulla linea di
 * comando e li mette sul buffer. i consumatori calcolano 
 * il numero e la somma dei primi che hanno visto
 * 
 * Il produttore quando tutti i consumatori hanno
 * finito su di un certo file calcola e stampa
 * il numero totale e la somma totale dei primi 
 * nel file.
 * 
 * Viene usata una pthread_barrier per sincronizzare
 * produttori e consumatori alla fine di ogni file 
 * 
 * Vedere le pagine man di: 
 *    pthread_barrier_init
 *    pthread_barrier_wait
 * 
 * 
 * */
#include "xerrori.h"

// dimensione buffer prod/consumatore
#define Buf_size 10 //definisce la dimensione dell'array condiviso, quindi il numero massimo di elementi che possono essere presenti nel buffer in un dato momento.


// funzione per stabilire se n e' primo  
bool primo(int n)
{
  if(n<2) return false;
  if(n%2==0) return (n==2);
  for (int i=3; i*i<=n; i += 2)
      if(n%i==0) return false;
  return true;
}

// struct contenente i parametri di input e output di ogni thread 
typedef struct {
  int numfiles; // input 
  int quanti;   // output
  long somma;   // output
  int *buffer; // puntatore al buffer condiviso tra produttori e consumatori
  int *pcindex;  //puntatore all'indice che dice ai consumatori dove leggere dal buffer, condiviso tra tutti i consumatori.
  pthread_mutex_t *pmutex; // puntatore al mutex per proteggere l'accesso al buffer e all'indice pcindex, condiviso tra tutti i consumatori.
  sem_t *sem_free_slots;  // puntatore al semaforo che conta il numero di slot liberi nel buffer, condiviso tra tutti i consumatori.
  sem_t *sem_data_items;  // puntatore al semaforo che conta il numero di elementi presenti nel buffer, condiviso tra tutti i consumatori.
  pthread_barrier_t *fine_file;   //barriera per sincronizzare produttori e consumatori alla fine di ogni file, condivisa tra tutti i thread.
} dati;



// funzione eseguita dai thread consumer
void *tbody(void *arg) // arg e' un puntatore a una struct dati che contiene i parametri di input e output per il thread consumatore,
{  
  dati *a = (dati *)arg;  // cast del puntatore arg al tipo dati, in modo da poter accedere ai campi della struct dati che contiene i parametri di input e output per il thread consumatore.  
  fprintf(stderr,"[C] consumatore partito\n"); 
  for(int j=0;j<a->numfiles;j++) { // ciclo che itera su tutti i file da processare, usando il campo numfiles della struct dati per sapere quanti file devono essere processati prima di terminare. 
    int n, quanti = 0;
    long somma = 0;  
    do {
      xsem_wait(a->sem_data_items,__LINE__,__FILE__);  // aspetta che ci sia un elemento nel buffer, decrementando il semaforo sem_data_items per indicare che sta per consumare un elemento dal buffer.
      
      xpthread_mutex_lock(a->pmutex,__LINE__,__FILE__); // acquisisce il mutex per proteggere l'accesso al buffer e all'indice pcindex, 
             //assicurandosi che solo un thread consumatore alla volta possa accedere al buffer e all'indice pcindex per leggere i dati prodotti dal produttore.
      
      n = a->buffer[*(a->pcindex) % Buf_size]; // legge un numero dal buffer alla posizione indicata da pcindex,
                  // usando l'operatore modulo per assicurarsi di non superare la dimensione del buffer e leggere dati non ancora consumati.

      *(a->pcindex) +=1; // incrementa l'indice pcindex per indicare che ha consumato un elemento dal buffer, 
                  //in modo che il prossimo thread consumatore legga il prossimo elemento prodotto dal produttore.
      xpthread_mutex_unlock(a->pmutex,__LINE__,__FILE__);   // rilascia il mutex dopo aver letto dal buffer e aggiornato l'indice pcindex, 
                //permettendo ad altri thread consumatori di accedere al buffer e all'indice pcindex per leggere i dati prodotti dal produttore.
      xsem_post(a->sem_free_slots,__LINE__,__FILE__); //incrementa il semaforo sem_free_slots per indicare che c'è uno slot libero nel buffer, 
                //permettendo al produttore di produrre un nuovo elemento nel buffer se c'era un elemento in meno del buffer prima di questo consumo.
      if(n>0 && primo(n)) {
        quanti++;
        somma += n;
      }
    } while(n!= -1);



    fprintf(stderr,"[C] segnale fine file ricevuto\n");
    // copia i valori dove il produttore li puo leggere
    a->quanti = quanti; a->somma=somma;
    // attende prima di passare al prossimo file
    xpthread_barrier_wait(a->fine_file,__LINE__,__FILE__);
  } 
  return NULL;  // equivalente a pthread_exit(NULL); 
}     


int main(int argc, char *argv[])
{
  // leggi input
  if(argc<2) {  
    printf("Uso\n\t%s file1 [file2 file3 ....]\n", argv[0]);
    exit(1);
  }
  int p = 4;  // numero thread ausiliari (consumatori)
  assert(p>=0);   
  int tot_primi = 0;  // contatore totale dei primi trovati nei file, usato dal main per accumulare i risultati dei thread consumatori.
  long tot_somma = 0; // variabile per accumulare la somma totale dei primi trovati nei file, usata dal main per accumulare i risultati dei thread consumatori.
  int e,n,cindex=0;    //e : variabile per memorizzare il risultato della funzione fscanf, usata per verificare se la lettura dei numeri dai file è avvenuta correttamente. 
                      //n : variabile per memorizzare i numeri letti dai file, usata dai produttori per leggere i numeri dai file e metterli nel buffer.
                      //cindex : indice che dice ai consumatori dove leggere dal buffer, condiviso tra tutti i consumatori e protetto da un mutex per evitare condizioni di gara.

  // inizializzazione dei thread e dei loro argomenti
  int buffer[Buf_size]; // buffer condiviso tra produttori e consumatori, usato per scambiare i numeri letti dai file e i consumatori.


  // indice che dice al produttore dove scrivere nel buffer, condiviso tra tutti i produttori.
  //In questo caso, dato che c'è un solo produttore, non è necessario proteggerlo con un mutex, 
  //ma se ci fossero più produttori, sarebbe necessario sincronizzare l'accesso a pindex per evitare condizioni di gara.
  int pindex=0; 
  pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER;  //serve ai consumatori per non pescare lo stesso numero da buffer
  pthread_t t[p]; // array di p identificatori di thread, usato per creare e gestire i thread consumatori.

  dati a[p];  // array di struct dati, usato per passare i parametri di input e output a ciascun thread consumatore,
           // inclusi i puntatori al buffer condiviso, agli indici, ai mutex e alle semafori necessari per la sincronizzazione tra produttori e consumatori.

  sem_t sem_free_slots, sem_data_items; //sem_free_slots : semaforo che conta il numero di slot liberi nel buffer,
                                        // usato dai produttori per sincronizzare l'accesso al buffer e assicurarsi di non sovrascrivere dati non ancora consumati.
                                      //sem_data_items : semaforo che conta il numero di elementi presenti nel buffer,
                                      // usato dai consumatori per sincronizzare l'accesso al buffer e assicurarsi di non leggere dati non ancora prodotti.


  xsem_init(&sem_free_slots,0,Buf_size,__LINE__,__FILE__); //inizializza il semaforo sem_free_slots con un valore iniziale pari alla dimensione del buffer, 
                                                           //indicando che all'inizio tutti gli slot del buffer sono liberi.

  xsem_init(&sem_data_items,0,0,__LINE__,__FILE__); //inizializza il semaforo sem_data_items con un valore iniziale di 0, 
                                                     //indicando che all'inizio non ci sono elementi nel buffer da consumare.


  pthread_barrier_t bar_fine_file;   //barriera per sincronizzare produttori e consumatori alla fine di ogni file, 
                                     //usata per assicurarsi che tutti i thread consumatori abbiano finito di processare
                                     // un file prima che il produttore inizi a processare il successivo.


  xpthread_barrier_init(&bar_fine_file, NULL, p+1,__LINE__,__FILE__);  // inizializza la barriera con p+1 thread (p consumatori + 1 produttore), 
                                                                          // indicando che la barriera si attiverà quando tutti i thread (consumatori e produttore)
                                                                          // avranno raggiunto la barriera.

  for(int i=0;i<p;i++) {
    // faccio partire il thread i
    a[i].numfiles = argc-1;    // numero di file da processare, usato dai thread consumatori per sapere quanti file devono processare prima di terminare.
    a[i].buffer = buffer;     // puntatore al buffer condiviso, usato dai thread consumatori per accedere al buffer e leggere i numeri prodotti dal produttore.
    a[i].pcindex = &cindex;   // puntatore all'indice che dice ai consumatori dove leggere dal buffer, usato dai thread consumatori 
                              //per sapere da quale posizione del buffer leggere i numeri prodotti dal produttore.

    a[i].pmutex = &mu;   // puntatore al mutex per proteggere l'accesso al buffer e all'indice pcindex, usato dai thread consumatori per sincronizzare
                         // l'accesso al buffer e all'indice pcindex e evitare condizioni di gara.

    a[i].sem_data_items = &sem_data_items; // puntatore al semaforo che conta il numero di elementi presenti nel buffer,
                                           // usato dai thread consumatori per sincronizzare l'accesso al buffer e assicurarsi di non leggere dati non ancora prodotti.
                                           
    a[i].sem_free_slots = &sem_free_slots; // puntatore al semaforo che conta il numero di slot liberi nel buffer, usato dai thread consumatori per sincronizzare
                                           // l'accesso al buffer e assicurarsi di non sovrascrivere dati non ancora consumati.

    a[i].fine_file = &bar_fine_file;  // puntatore alla barriera per sincronizzare produttori e consumatori alla fine di ogni file, 
                                      //usato dai thread consumatori per sincronizzarsi con il produttore e assicurarsi che tutti 
                                      // i thread consumatori abbiano finito di processare un file prima che il produttore inizi a processare il successivo.

    xpthread_create(&t[i],NULL,tbody,&a[i],__LINE__,__FILE__); //istruzione per far partire il thread i:
                                                              //xpthread_create : funzione per creare un nuovo thread, 
                                                              //&t[i] : puntatore alla variabile che conterrà l'identificatore del thread creato,
                                                              //NULL : attributi del thread (in questo caso, nessun attributo specificato),
                                                              //tbody : funzione che il thread eseguirà (la funzione del thread consumatore),
                                                              //&a[i] : argomento passato alla funzione del thread (puntatore alla struct dati che contiene i parametri di input e output per il thread consumatore),
                                                              //__LINE__ e __FILE__ : macro predefinite che passano rispettivamente il numero di linea e il nome del file sorgente, usate per la gestione degli errori nelle funzioni di sincronizzazione.
  }

  fprintf(stderr, "[P] %d thread ausiliari creati\n",p);  
  // considero tutti i file sulla linea di comando
  for(int j=1;j<argc;j++) {  // ciclo che intera su tutti i file passati da linea di comando, 
    fprintf(stderr,"[P] Lavoro su %s\n", argv[j]);    
    FILE *f = xfopen(argv[j],"r",__LINE__,__FILE__); //apro il file argv[j] in mod lettura
    // leggo i dati del file  

    while(true) {
      e = fscanf(f,"%d", &n);  //legge un numero intero dal file, lo memorizza nella variabile n
      if(e!=1) break; // se il valore e' letto correttamente e==1
      assert(n>0);    // i valori del file devono essere positivi
      xsem_wait(&sem_free_slots,__LINE__,__FILE__);   // aspetta che ci sia uno slot libero nel buffer, 
                                                      //decrementando il semaforo sem_free_slots per indicare che sta per occupare uno slot del buffer.

      buffer[pindex++ % Buf_size]= n;       // scrive il numero n nel buffer alla posizione indicata da pindex, 
                                        //usando l'operatore modulo per assicurarsi di non superare la dimensione del buffer e sovrascrivere dati non ancora consumati.
      xsem_post(&sem_data_items,__LINE__,__FILE__);  //incrementa il semaforo sem_data_items per indicare che c'è un nuovo elemento nel buffer da consumare.
    }
    fclose(f);
    fprintf(stderr,"[P] Dati del file %s scritti\n",argv[j]); 
    // scrivo p copie del valore di terminazione file
    for(int i=0;i<p;i++) {   // ciclo per scrivere p copie del valore di terminazione file (-1) nel buffer, 
                            //in modo che ogni thread consumatore riceva un segnale di fine file e possa terminare correttamente.

      xsem_wait(&sem_free_slots,__LINE__,__FILE__);  // aspetta che ci sia uno slot libero nel buffer, decrementando il semaforo sem_free_slots per indicare che sta per occupare uno slot del buffer.
      buffer[pindex++ % Buf_size]= -1;  // scrive il valore di terminazione file (-1) nel buffer alla posizione indicata da pindex, 
                                        //usando l'operatore modulo per assicurarsi di non superare la dimensione del buffer e sovrascrivere dati non ancora consumati.
      xsem_post(&sem_data_items,__LINE__,__FILE__); //incrementa il semaforo sem_data_items per indicare che c'è un nuovo elemento nel buffer da consumare (in questo caso, il segnale di fine file).
    }
    // attendo che tutti i consumatori abbiano terminato
    // con il file corrente
    xpthread_barrier_wait(&bar_fine_file,__LINE__,__FILE__);   //attende che tutti i thread (consumatori e produttore) abbiano raggiunto la barriera, 
                                                              //assicurandosi che tutti i thread consumatori abbiano finito di processare il file corrente prima che il produttore inizi a processare il successivo.
    // calcolo a visualizzo il risultato per il file argv[j]  
    tot_primi = tot_somma = 0;  // variabili per accumulare il numero totale e la somma totale dei primi trovati nel file corrente, usate dal main per accumulare i risultati dei thread consumatori.
    for(int i=0;i<p;i++) {
      tot_primi += a[i].quanti;
      tot_somma += a[i].somma;
    }
    printf("File: %s: %d primi, somma %ld\n",argv[j],tot_primi,tot_somma); //stampa su standard output il numero totale di primi e la somma totale dei primi trovati nel file corrente, usando i risultati accumulati dai thread consumatori.
  }


  // file terminati: join dei thread e uscita
  for(int i=0;i<p;i++) {
    xpthread_join(t[i],NULL,__LINE__,__FILE__);  //attende la terminazione del thread i, assicurandosi che tutti i thread consumatori abbiano finito di eseguire prima di procedere con la pulizia delle risorse e l'uscita del programma.
  }
  pthread_mutex_destroy(&mu);  // distrugge il mutex mu, liberando le risorse associate al mutex e rendendolo inutilizzabile per ulteriori operazioni di sincronizzazione.
  xsem_destroy(&sem_data_items,__LINE__,__FILE__); 
  xsem_destroy(&sem_free_slots,__LINE__,__FILE__);
  xpthread_barrier_destroy(&bar_fine_file,__LINE__,__FILE__);
  return 0;
}