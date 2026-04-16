import sys
""" 
Si consideri la struttura

typedef struct nodo {
  char *chiave;
  char *linea;
  struct nodo *left, *right;
} nodo;
che rappresenta il nodo di un albero binario di ricerca (ABR) contenente i campi chiave e linea . 
All'interno dell'ABR i nodi sono ordinati secondo il campo chiave, se i campi chiave sono uguali l'ordinamento è basato sul campi linea;
 se entrambi sono uguali i nodi sono considerati uguali.

E' obbligatorio usare la funzione

nodo *nodo_crea(char *s1, char *s2)
{
  nodo *a  = malloc(sizeof(*a));
  a->chiave = strdup(s1); // creo una copia di s1 e l'assegno a chiave
  a->linea = strdup(s2); // creo una copia di s2 e l'assegno a linea
  a->left = a->right = NULL;
  return a;
}
per la creazione di un nodo date le due stringhe s1 e s2, e la funzione

void nodo_stampa(const nodo *a, FILE *f) {
  fprintf(f,"<%-14s> <%s>\n",a->chiave,a->linea);
}
per scrivere su f una rappresentazione del nodo a.

Scrivere un programma abr.c che legge dalla linea di comando il nome di un file di testo e partendo da un ABR vuoto esegue le seguenti operazioni 
su tutte le linee del file:

utilizzando la funzione getline legge la linea copiandola in un buffer b
esegue b[strlen(b)-1]='\0' per cancellare il carattere \n in fondo alla linea
utilizzando la funzione strtok tokenizza una copia della linea rispetto al separatore " " (spazio) e salva una copia del secondo token in una stringa z
aggiunge all'ABR un nuovo nodo n con z come campo chiave e b come campo linea
Casi particolari:

se il nuovo nodo è uguale ad un nodo già presente nell'albero non deve essere inserito ma semplicemente deallocato e il programma deve 
stampare un messaggio su stderr
se non esiste il secondo token. come campo chiave si deve usare la stringa "MANCA"
Dopo l'inserimento nell'ABR il programma deve stampare su stdout l'elenco dei nodi nell'ordine crescente dell'ABR, deallocare tutta la
 memoria utilizzata (verificare con valgrind) e terminare.

Esempio: se il file di input contiene

prima linea
seconda linea
altra linea
lineasenzasecondaparola
linea molto moooooooooooooooooooooooooooooooooooooolto lunga
linea ripetuta più volte
linea ripetuta più volte
linea ripetuta più volte
QUI RICORDA CHE LE MAIUSCOLE PRECEDONO LE MINUSCOLE
linea ripetuta più volte
linea ripetuta più volte
linea ripetuta più volte
la prossima linea è vuota

fine
l'output dovrebbe essere

<MANCA         > <>
<MANCA         > <fine>
<MANCA         > <lineasenzasecondaparola>
<RICORDA       > <QUI RICORDA CHE LE MAIUSCOLE PRECEDONO LE MINUSCOLE>
<linea         > <altra linea>
<linea         > <prima linea>
<linea         > <seconda linea>
<molto         > <linea molto moooooooooooooooooooooooooooooooooooooolto lunga>
<prossima      > <la prossima linea è vuota>
<ripetuta      > <linea ripetuta più volte>
in quanto la quarta e le ultime due righe non hanno il secondo token e quindi la loro chiave è MANCA. I caratteri < e > e gli spazi s
ono inseriti dalla funzione nodo_stampa() che dovete usare per visualizzare un nodo.

Questo esempio e altri 2 sono disponibili con la rispettiva soluzione nell'archivio esempi.zip"""

class Nodo:
    def __init__(self, chiave, linea):
        self.chiave = chiave
        self.linea = linea
        self.left = None
        self.right = None

def nodo_crea(s1, s2):
    return Nodo(s1, s2)

def nodo_stampa(a, f):
    # a è il nodo, f è l'oggetto file su cui scrivere (es. sys.stdout)
    print(f"<{a.chiave:<14}> <{a.linea}>", file=f)

def main(nomefile):
    nodi_visti = set()  # per tenere traccia dei nodi già inseriti
    lista_nodi = [] #per tenere traccia dei nodi in ordine di inserimento, poi li ordineremo per chiave e linea
    with open(nomefile, "r") as f:
        for linea in f:
            b = linea.rstrip("\n")  # rimuove il carattere di nuova linea
            tokens = b.split()  # divide la linea in due parti: chiave e resto tipo tokens[0] è la chiave e tokens[1] è il resto della linea
            if(len(tokens) < 2): #controllo se esiste il secondo token, se non esiste uso "MANCA" come chiave
                chiave = "MANCA"
            else:
                chiave = tokens[1] #la chiave è il secondo token
            nodo = nodo_crea(chiave, b) #crea un nodo con chiave e linea
            if (nodo.chiave, nodo.linea) in nodi_visti:  #controllo se il nodo è già stato visto, se sì stampo un messaggio su stderr e continuo con la prossima linea
                print(f"!! Nodo già presente: chiave='{nodo.chiave}', linea='{nodo.linea}'", file=sys.stderr)
                continue
            nodi_visti.add((nodo.chiave, nodo.linea))
            lista_nodi.append(nodo)
    #ordino i nodi prima per chiave e poi per linea
    lista_nodi.sort(key=lambda x: (x.chiave, x.linea)) #questo ordina prima per chiave e poi per linea
    for nodo in lista_nodi:
        nodo_stampa(nodo, sys.stdout) #stampa i nodi ordinati su stdout 
    
        


if len(sys.argv)==2:
  main(sys.argv[1])
else:
  print(f"Uso:\n\t{sys.argv[0]} nomefile_risultati")