r""" 
Scrivere uno script python che prende in input sulla linea di comando il nome di due directory src e dest e crea in dest una serie di link simbolici 
che puntano a tutte le directory e sottodirectory presenti in src (i file regolari che si trovano in src sono sostanzialmente ignorati).

Più in dettaglio:

la directory dest deve essere creata dal vostro script: se esiste già un file o una directory con quel nome, il vostro script deve terminare 
con exit code 1, invocando exit(1)

Per creare una directory consiglio di usare os.mkdir(), per creare un link usare os.link()

lo script deve ignorare tutti i link simbolici presenti nella directory src e sottodirectory

il nome di ogni link simbolici deve essere ottenuto concatenando i nomi che appaiono nel path della directory target separati dal carattere _. 
Ad esempio, se la directory sorgente è la directory mini (disponibile in mini.zip) con la seguente struttura (ottenuta con il comando tree -d):

mini
├── prima
│   ├── a
│   └── prima
├── seconda
├── terza
│   ├── aa
│   │   └── vuoto
│   ├── bb
│   │   ├── prima
│   │   └── seconda
│   └── cc
└── zero
    └── zero
nella directory destinazione devono essere creati i seguenti link

mini
mini_prima
mini_prima_a
mini_prima_prima
mini_seconda
mini_terza
mini_terza_aa
mini_terza_aa_vuoto
mini_terza_bb
...
si noti che l'ordine dei link all'interno della directory destinazione non e importante, basta che ci siano tutti e con il nome corretto.
"""

import os
import sys


def main(src, dest):
    if os.path.exists(dest):
        print(f"Errore: {dest} esiste già", file=sys.stderr)
        sys.exit(1)
    if not os.path.isdir(src):
        print(f"Errore: {src} non è una directory", file=sys.stderr)
        sys.exit(1)
    os.mkdir(dest)

    nome_radice = src.rstrip("/")  #rimuovo eventuali / finali per evitare di avere nomi con _ alla fine
    nome_nuovo_radice = os.path.join(dest, nome_radice.replace("/", "_")) #la join è necessaria per ottenere il nome completo del link simbolico, altrimenti avrei solo il nome del link simbolico senza il percorso completo
    os.symlink(os.path.abspath(src), nome_nuovo_radice) #creo il link simbolico per la directory radice, è importante usare os.path.abspath(src) per ottenere il percorso completo della directory radice, altrimenti il link simbolico non funzionerebbe se la directory radice non si trova nella stessa directory del link simbolico


    scansione(src, dest)


def scansione(src, dest):
    for entry in os.listdir(src):   #scansiono la directory src, per ogni entry ottengo il nome completo con os.path.join(src, entry)
        path = os.path.join(src, entry)   #ottengo nella prima iterazione mini/prima
        if os.path.isdir(path) and not os.path.islink(path):  #controllo se è una directory e non è un link simbolico
            nome_link = path.replace("/", "_")  #sostituisco i caratteri / con _ per ottenere il nome del link simbolico
            nome_nuovo = os.path.join(dest, nome_link)  #ottengo il nome completo del link simbolico con os.path.join(dest, nome_link)
            os.symlink(path, nome_nuovo)  #creo il link simbolico con os.symlink 
            #os.symlink

            scansione(path, dest)  #chiamo ricorsivamente la funzione scansione per scansionare la directory path
    







# verifico argomenti sulla linea di comando
# e faccio partire la ricerca
if len(sys.argv) == 3:
    main(sys.argv[1], sys.argv[2])
else:
    print("Uso:", sys.argv[0], "src dest")

    
