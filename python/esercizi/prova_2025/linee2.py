r"""scrivere uno script python linee.py (deve chiamarsi così) che prende in input sulla linea di comando il nome di una directory dir, 
un intero positivo num, e una stringa pattern.

Lo script deve visitare tutti i file presenti nella directory dir e sue sottodirectory mettendoli in una lista di nome TUTTI utilizzando
 la metodologia vista a lezione. Per ogni file lo script deve memorizzare almeno il nome del file e le prime num linee di testo del file, 
 dove num è il parametro intero positivo passato sulla linea di comando. Attenzione che il file potrebbe avere meno di num linee di testo, 
 in tal caso memorizzate quelle che ci sono; il file potrebbe anche essere vuoto, in tal caso non deve essere memorizzata nessuna linea.

Successivamente, lo script deve creare una nuova lista di nome POCHI contenente solamente i file tali che una delle righe memorizzate contiene
 la stringa pattern. Si noti che per verificare se una stringa è contenuta in un altra, si può usare la keyword in, ad esempio:

>>> "remo" in "saremo felici" 
True
>>> "ramo" in "saremo felici"
False
Infine lo script deve stampare i file della lista pochi ordinati con il seguente criterio:

lessicograficamente rispetto alla linea contenente la stringa pattern; se ci sono più linee che contengono pattern si consideri quella 
che si trova prima nel file
a parità di linea contente la stringa pattern si consideri l'ordine lessicografico dei nomi
La stampa di ogni file deve consistere in almeno:
il nome del file
le massimo num linee memorizzate insieme al file
Obbligatorio:
chiamare lo script linee.py
memorizzare il nome del file e le linee di testo in una classe definita ad hoc
effettuare l'ordinamento della lista pochi definendo in maniera opportuna il metodo __lt__ dentro tale classe
effettuare la stampa dei file definendo in maniera opportuna il metodo __str__ dentro tale classe. """


import os, sys

class File:
    def __init__(self, nome, linee):
        self.nome = nome
        self.linee = linee
    def __lt__(self, other):
        # confronto le linee che contengono pattern
        self_linea = next((linea for linea in self.linee if pattern in linea), None)
        other_linea = next((linea for linea in other.linee if pattern in linea), None)
        if self_linea != other_linea:
            return self_linea < other_linea
        # se le linee sono uguali confronto i nomi dei file
        return self.nome < other.nome

def main(dir, num, pattern):
    if not os.path.isdir(dir):
        print(f"Errore: {dir} non è una directory", file=sys.stderr)
        sys.exit(1)
        return
    tutti =  elenco_file(dir, set()) #tutti contiene una lista di oggetti File
    for i in tutti:
        for linea in i.linee:
            if pattern in linea:
                pochi.append(i)
                break
    pochi.sort() # ordino la lista pochi usando il metodo __lt__ definito nella classe File



def elenco_file(nome, dir_esplorate):
    """restituisce una lista di oggetti File per ogni 
     file dentro la directory nome e le sue
     sottodirectory"""
    assert os.path.isdir(nome), "Argomento deve essere una directory"
    if nome in dir_esplorate:
        return [] # evito di esplorare la stessa directory più volte
    dir_esplorate.add(nome) # aggiungo la directory alla lista di quelle esplorate
    lista = []
    for f in os.listdir(nome): # per ogni file o directory dentro nome
        path = os.path.join(nome, f)# costruisco il path completo
        if os.path.isdir(path): # se è una directory esploro ricorsivamente
            lista.append(elenco_file(path, dir_esplorate)) # aggiungo alla lista i file trovati dentro la directory path
        else:# se è un file lo apro e leggo le prime num linee
            with open(path) as file:
                linee = [line.strip() for line in file.readlines()[:num]] # leggo le prime num linee del file e le memorizzo in una lista, rimuovendo eventuali spazi bianchi
                lista.append(File(path, linee)) # creo un oggetto File con il nome del file e le linee lette e lo aggiungo alla lista
    return lista




if len(sys.argv)==4:
  main(sys.argv[1], sys.argv[2], sys.argv[3])
else:
  print(f"Uso:\n\t{sys.argv[0]} nomefile_risultati")