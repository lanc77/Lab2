#include "xerrori.h"

// costruzione di una tabella di primi con thread multipli

// questo programma è stato ottenuto partendo da
// contaprimi.c aggiungendo la gestione di una tabella
// e l'uso di un mutex per garantire l'accesso
// esclusivo alla tabella da parte dei thread consumatori

// usare lo script numeri.py per generare un file di testo
// di cui sapete il numero e la somma dei primi


//Prototipi
bool primo(int n);

// struct che uso per passare argomenti ai thread
typedef struct {
  int start;            // intervallo dove cercare i primo 
  int end;              // parametri di input
  int somma_parziale;   // parametro di output
  int *tabella;         // tabella dei numeri primi da riempire
  int *pmessi;          // puntatore a indice in tabella
  pthread_mutex_t *pmutex; // mutex condiviso
} dati;

/* Quando crei un thread in C, la funzione che lo fa partire accetta un solo e unico argomento di tipo puntatore generico (void *).
 Dato che ogni thread ha bisogno di sapere molte cose (da dove partire, dove finire, ecc.), 
 impacchettiamo tutte queste variabili in una struct.
Rispetto a prima, qui abbiamo tre campi nuovi che sono puntatori. Questo è vitale: passando dei puntatori, 
non diamo a ogni thread una copia dell'array, 
ma diamo a tutti l'indirizzo dell'unico array centrale creato dal main. Tutti i thread scriveranno nello stesso posto.*/




// funzione passata a pthread_create
void *tbody(void *v) {
  dati *d = (dati *) v;
  int primi = 0;
  // cerco i primi nell'intervallo assegnato
  for(int j=d->start;j<d->end;j++)
      if(primo(j)) {
        primi++;
        xpthread_mutex_lock(d->pmutex,__LINE__, __FILE__);
        d->tabella[*(d->pmessi)] = j;
        *(d->pmessi) += 1; 
        xpthread_mutex_unlock(d->pmutex,__LINE__, __FILE__);
      }
  fprintf(stderr, "Il thread che partiva da %d ha terminato\n", d->start);
  d->somma_parziale = primi;
  pthread_exit(NULL);
}

int main(int argc,char *argv[])
{
  if(argc!=3) {
    fprintf(stderr,"Uso\n\t%s m num_threads\n", argv[0]);
    exit(1);
  }
  // conversione input
  int m= atoi(argv[1]);
  if(m<1) termina("limite primi non valido");
  int p= atoi(argv[2]);
  if(p<=0) termina("numero di thread non valido");

  // definizione mutex
  pthread_mutex_t mtabella; //crea una variabile di tipo mutex, che è un oggetto che serve a garantire l'accesso esclusivo a una risorsa condivisa
                            //(in questo caso la tabella dei primi e l'indice pmessi) da parte di più thread.

  xpthread_mutex_init(&mtabella,NULL,__LINE__, __FILE__);  //inizializza il mutex, rendendolo pronto per essere usato.
  // Il secondo argomento è NULL, il che significa che stiamo usando le impostazioni predefinite del mutex. 
  //Gli ultimi due argomenti (__LINE__ e __FILE__) sono usati per la gestione degli errori, 
  //fornendo informazioni sulla riga e sul file in cui si è verificato un eventuale errore durante l'inizializzazione del mutex.


  // creazione thread ausiliari
  pthread_t t[p];   // array di p indentificatori di thread 
  dati d[p];        // array di p struct che passerò allle p thread
  int *tabella = malloc(m*sizeof(int)); // tabella dei primi, allocata dinamicamente.
  if(tabella==NULL) xtermina("Allocazione fallita", __LINE__, __FILE__);
  int messi = 0;  //messi è un indice che tiene traccia di quanti primi sono stati inseriti nella tabella. Inizialmente è 0,7
                  // e viene incrementato ogni volta che un thread trova un numero primo e lo inserisce nella tabella. 
                  //È importante notare che l'accesso a questa variabile deve essere sincronizzato con il mutex mtabella,
                  //per evitare condizioni di gara quando più thread cercano di aggiornare messi contemporaneamente.
  for(int i=0; i<p; i++) {
    int n = m/p;  // quanti numeri verifica ogni figlio + o - 
    d[i].start = n*i; // inizio range figlio i
    d[i].end = (i==p-1) ? m : n*(i+1);
    d[i].tabella = tabella;
    d[i].pmessi = &messi;
    d[i].pmutex = &mtabella;
    xpthread_create(&t[i], NULL, &tbody, &d[i],__LINE__, __FILE__); 
  }
  // attendo che i thread abbiano finito
  int somma = 0;        // variabile dove accumulo il numero di primi
  for(int i=0;i<p;i++) {
    xpthread_join(t[i],NULL,__LINE__, __FILE__);
    somma += d[i].somma_parziale;
  }
  xpthread_mutex_destroy(&mtabella,__LINE__, __FILE__);
  // stampa tabella
  int somma_tabella = 0;
  for(int i=0;i<messi;i++) { 
    somma_tabella += tabella[i];
    // printf("%8d",tabella[i]);
  }
  printf("\nPrimi in tabella: %d\n",messi);
  // restituisce il numero di primi
  printf("Numero primi tra 1 e %d (escluso): %d\n",m,somma);
  return 0;
}




// restituisce true/false a seconda che n sia primo o composto
bool primo(int n)
{
  if(n<2) return false;
  if(n%2==0) {
    if(n==2)  return true;
    else return false; 
  }
  for (int i=3; i*i<=n; i += 2) 
    if(n%i==0) return false;
  return true;
}