/* La trasformazione di Collatz dato un intero positivo n restituisce il valore n/2 se n è pari oppure 3*n+1 se n è dispari.
 E' stato osservato sperimentalmente che applicando ripetutamente questa trasformazione partendo da un qualsiasi intero positivo si 
 finisce per ottenere sempre il valore 1. Ad esempio partendo da 13 raggiungiamo il valore 1 in 9 passi:
13 -> 40 -> 20 -> 10 -> 5 -> 16 -> 8 -> 4 -> 2 -> 1

Scrivere un sorgente colla.c che generi l'eseguibile colla.out che invocato dalla linea di comando scrivendo:

colla.out nomefile soglia numt

legga gli interi positivi presenti nel file di testo nomefile e per ognuno di questi interi n generi un file di testo di nome 
n.txt contenente la sequenza di Collatz ottenuta partendo dal valore n e arrivando al valore 1. Se ad esempio si fornisce in input il file 
piccoli contenente i valori

La costruzione di questi file deve essere effettuata con il seguente procedimento: 
il thread principale deve creare numt (passato in argv[3]) thread secondari con i quali comunicherà con la tecnica produttore/consumatori 
utilizzando un buffer di dimensione 5. Il thread principale svolge il ruolo di unico produttore, mentre i thread secondari quello di consumatori.

Successivamente, il thread principale deve leggere gli interi positivi da nomefile (passato in argv[1]) e li deve mettere sul buffer
(ricordate di leggerli come long con %ld). Ogni intero rappresenta una unità di lavoro per i consumatori.


Ogni thread consumatore deve ripetutamente:

leggere dal buffer un intero n

creare il relativo file n.txt con la corrispondente sequenza di Collatz come visto sopra.

Si può assumere che gli interi di nomefile siano tutti distinti e di conseguenza i file creati dai consumatori abbiano tutti nomi diversi.

In parallelo alla creazione dei file ogni thread consumatore deve contare quanti valori scritti nei file sono maggiori di soglia 
(passato in argv[2]) e al termine della computazione il thread principale deve sommare i parziali e scrivere su stdout il numero 
totale complessivo di valori maggiori di soglia. Su stdout non deve essere scritto altro, utilizzare eventualmente stderr per i messaggi di debug.


*/

/*
Il programma deve creare un thread gestore di segnali che gestisca l'eventuale arrivo del segnale SIGINT utilizzando sigwait(3)
 (quindi non utilizzando un handler). All'arrivo di SIGINT il thread principale deve comportarsi come se il file di input non contenesse altri interi o
 ltre a quelli già letti, deve far terminare normalmente i thread consumatori, stampare il messaggio che riporta il numero di valori maggiori di soglia 
 (ovviamente contando solo quelli effettivamente scritti) e terminare lui stesso in maniera normale.

Ad esempio se viene eseguito il comandoIl programma deve creare un thread gestore di segnali che gestisca l'eventuale arrivo del segnale SIGINT 
utilizzando sigwait(3) (quindi non utilizzando un handler). All'arrivo di SIGINT il thread principale deve comportarsi come se il file di input non 
contenesse altri interi oltre a quelli già letti, deve far terminare normalmente i thread consumatori, stampare il messaggio che riporta il numero di valori
 maggiori di soglia (ovviamente contando solo quelli effettivamente scritti) e terminare lui stesso in maniera normale.

Ad esempio se viene eseguito il comando
colla.out piccoli 8 2
ma viene ricevuto SIGINT prima che il thread principale abbia letto il valore 16 dal file piccoli, devono essere creati solamente i file 3.txt e 5.txt e
 deve essere stampato su stdout:
Numero di valori maggiori di 8: 3


Per testare il funzionamento della gestione del segnale potete scrivere sulla linea di comando:
colla.out numeri & (sleep 0.5; pkill -INT colla.out)
dove al posto di 0.5 potete mettere un tempo di attesa (in secondi) a vostra scelta. 
Questo comando esegue colla.out in background e contemporaneamente esegue i comandi tra parentesi: 
quindi attende 0.5 secondi e poi invia il segnale SIGINT a colla.out.

colla.out piccoli 8 2
ma viene ricevuto SIGINT prima che il thread principale abbia letto il valore 16 dal file piccoli, 
devono essere creati solamente i file 3.txt e 5.txt e deve essere stampato su stdout:
Numero di valori maggiori di 8: 3
Per testare il funzionamento della gestione del segnale potete scrivere sulla linea di comando:
colla.out numeri & (sleep 0.5; pkill -INT colla.out)
dove al posto di 0.5 potete mettere un tempo di attesa (in secondi) a vostra scelta. Questo comando esegue colla.out in background e contemporaneamente esegue i comandi tra parentesi: quindi attende 0.5 secondi e poi invia il segnale SIGINT a colla.out.
*/

#include "xerrori.h"
#define Buf_size 5
#define QUI __LINE__,__FILE__


typedef struct {
    int quanti;   // quanti numeri inseriti nel file sono sopra la soglia
    long soglia;  //la soglia passata come arg da riga di comando


    long *buffer; // puntatore al buffer condiviso tra produttori e consumatori
    int *pcindex;  //puntatore all'indice che dice ai consumatori dove leggere dal buffer, condiviso tra tutti i consumatori.
    pthread_mutex_t *pmutex; // puntatore al mutex per proteggere l'accesso al buffer e all'indice pcindex, condiviso tra tutti i consumatori.
    sem_t *sem_free_slots;  // puntatore al semaforo che conta il numero di slot liberi nel buffer, condiviso tra tutti i consumatori.
    sem_t *sem_data_items;  // puntatore al semaforo che conta il numero di elementi presenti nel buffer, condiviso tra tutti i consumatori.
} dati;

typedef struct {
    sigset_t mask; // insieme dei segnali da gestire, usato dal thread gestore di segnali per specificare quali segnali deve attendere e gestire.
    volatile int stop_lettura; //puntatore a una variabile nel main che dice quando il thread gestore di segnali deve far smettere al main di leggere nuovi interi dal file,
}args_segnali; 

void *tgestore(void *arg){
    args_segnali *s = (args_segnali *)arg; 
    int sig; 
    while(1){
        int e = sigwait(&s->mask, &sig);  
        if(e!=0) xtermina("Errore sigwait", QUI);
        if(sig==SIGINT){
            s->stop_lettura = 1; // se viene ricevuto SIGINT, imposto stop_lettura a 1, in modo che il main smetta di leggere nuovi interi dal file e faccia terminare i thread consumatori dopo aver processato quelli già letti.
            break; 
        }
    }
    return NULL;
}


void *tbody(void *arg){
    dati *a = (dati *)arg;
    fprintf(stderr,"[C] consumatore partito\n");
    long n = 0;
    int quanti = 0; 
    do{
        xsem_wait(a->sem_data_items,__LINE__,__FILE__);  
      
        xpthread_mutex_lock(a->pmutex,__LINE__,__FILE__); 
            
        n = a->buffer[*(a->pcindex) % Buf_size]; 

        *(a->pcindex) +=1; 

        xpthread_mutex_unlock(a->pmutex,__LINE__,__FILE__);   

        xsem_post(a->sem_free_slots,__LINE__,__FILE__);
        if(n == -1){
            break; 
        }

        char nomefile[20]; 
        sprintf(nomefile, "%ld.txt", n); 
        FILE *f = xfopen(nomefile,"w",__LINE__,__FILE__);
        
        while(n!=1){
            fprintf(f, "%ld\n", n);     
            if(n>a->soglia){
                quanti +=1; 
            }
            if(n%2 == 0){
                n = n/2; 
            } else {
                n = (n*3) +1; 
            }
        }
        fprintf(f, "%ld\n", n);
        if(n>a->soglia){
            quanti +=1; 
        }
        
        fclose(f); 

    }while(n!=-1); 

    a->quanti = quanti;

    
    fprintf(stderr,"[C] consumatore terminato\n");
    return NULL;

}

int main(int argc, char *argv[])
{
    if(argc!=4) {
        fprintf(stderr,"Uso\n\t%s nomefile soglia numt\n", argv[0]);
        exit(1);
    }


    int p = atoi(argv[3]); 
    assert(p>0);


    //variabili per la gestione dei segnali
    sigset_t mask;  //inisieme dei segnali sa gestire
    sigemptyset(&mask); // inizializza l'insieme dei segnali mask a vuoto, rimuovendo tutti i segnali dall'insieme.
    sigaddset(&mask,SIGINT); // aggiunge il segnale SIGINT all
    int e=0; 
    e= pthread_sigmask(SIG_BLOCK, &mask, NULL);
    if (e != 0) xtermina("Errore pthread_sigmask", QUI); 
    args_segnali s;   //creazione di una variabile di tipo args_segnali
    s.stop_lettura = 0; //inizializza la variabile stop_lettura a 0, indicando che il main deve continuare a leggere nuovi interi dal file finché non viene ricevuto il segnale SIGINT.
    s.mask = mask; //assegno a set l'insieme dei segnali da gestire, che è stato precedentemente definito e popolato con sigfillset e sigdelset.
    pthread_t ts;  //creo un thread t, che sarà usato per eseguire la funzione tgestore, che gestisce i segnali specificati in a.set quando vengono ricevuti.
    xpthread_create(&ts,NULL,&tgestore,&s,QUI);
    pthread_detach(ts);  // non necessito di fare join su questo thread


    //variabili per la gestione dei thread produttore/consumatori
    long soglia = atol(argv[2]);
    long buffer[Buf_size]; // buffer condiviso tra produttori e consumatori, usato per scambiare gli interi letti dai file e i consumatori.
    int cindex=0; //indice che dice ai consumatori dove scrivere nel buffer

    int pcindex=0; //indice che dice al produttore dove scrivere nel buffer

    pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER;  //serve ai consumatori per non pescare lo stesso numero da buffer
    pthread_t t[p]; // array di p identificatori di thread, usato per creare e gestire i thread consumatori.
    dati a[p]; //array di struct 
    
    sem_t sem_free_slots, sem_data_items;
    xsem_init(&sem_free_slots,0,Buf_size,__LINE__,__FILE__); 
    xsem_init(&sem_data_items,0,0,__LINE__,__FILE__);

    for(int i=0; i<p; i++){
        a[i].quanti = 0; 
        a[i].soglia = soglia;
        a[i].buffer = buffer;
        a[i].pcindex = &cindex;
        a[i].pmutex = &mu;
        a[i].sem_free_slots = &sem_free_slots;
        a[i].sem_data_items = &sem_data_items;
        xpthread_create(&t[i],NULL,tbody,&a[i],__LINE__,__FILE__);
    }

    fprintf(stderr, "[P] %d thread ausiliari creati\n",p);  

    FILE *f = xfopen(argv[1],"r",__LINE__,__FILE__);
    long n;  

    while(!s.stop_lettura){ 
        e = fscanf(f,"%ld", &n); 
        if(e!=1) break; 
        assert(n>0);   

        xsem_wait(&sem_free_slots,__LINE__,__FILE__);
        buffer[pcindex++ % Buf_size] = n;
        xsem_post(&sem_data_items,__LINE__,__FILE__);
    }
    fclose(f);
    fprintf(stderr,"[P] Dati del file %s scritti\n",argv[1]);

    for(int i=0;i<p;i++) {   
        xsem_wait(&sem_free_slots,__LINE__,__FILE__);  
        buffer[pcindex++ % Buf_size]= -1;      
        xsem_post(&sem_data_items,__LINE__,__FILE__); 
    }

    int tot_quanti = 0;
    for(int i=0; i<p; i++){
        xpthread_join(t[i],NULL,__LINE__,__FILE__);
        tot_quanti += a[i].quanti; 
    }

    pthread_mutex_destroy(&mu);  // distrugge il mutex mu, liberando le risorse associate al mutex e rendendolo inutilizzabile per ulteriori operazioni di sincronizzazione.
    xsem_destroy(&sem_data_items,__LINE__,__FILE__); //
    xsem_destroy(&sem_free_slots,__LINE__,__FILE__);

    printf("numeri maggiori di %ld: %d\n", soglia, tot_quanti);
    return 0;
}











