import os, sys

class Stringa:
  # crea la stringa inizialmente senza occorenze 
  def __init__(self,s):
    self.stringa = s
    self.occorrenze = 0
    self.numfiles = 0
    self.file_contenenti = [] # lista dei file che contengono la stringa

  def __str__(self):
    return f"{self.stringa:<20} {self.occorrenze:>4} {self.numfiles:>4}"



def visita(dir, stringhe):
    #visita la directory dir e tutte le sue sottodirectory e aggiorna i campi occorrenze e numfiles di ogni oggetto Stringa in stringhe
    for f in os.listdir(dir):
        nomecompleto = os.path.join(dir, f)
        if os.path.isdir(nomecompleto):
            visita(nomecompleto, stringhe)
        else:
            with open(nomecompleto, 'r') as file:
                linee = file.readlines()
                for s in stringhe:
                    occorrenze_file = 0
                    for linea in linee:
                        occorrenze_file += linea.count(s.stringa)
                    if occorrenze_file > 0:
                        s.occorrenze += occorrenze_file
                        s.numfiles += 1
                        s.file_contenenti.append(nomecompleto) #aggiungo il file alla lista dei file che contengono la stringa



def main(src, dest, stringhe):
    assert os.path.isdir(src), f"{src} non è una directory"
    # creo oggetto Stringa per ogni stringa passata sulla linea di comando
    stringhe_obj = []
    for s in stringhe:
        stringhe_obj.append(Stringa(s))
    # visita tutti i file in src e sottodirectory
    visita(src, stringhe_obj)
    #a questo punto stringhe_obj contiene tutte le stringhe con il numero di occorrenze, il numero di file in cui appaiono e i file che le contenfono

    #ora ordino le stringhe
    stringhe_obj.sort(key=lambda s: (-s.occorrenze, -s.numfiles, s.stringa))
    #stampo le stringhe su stdout
    for s in stringhe_obj:
        print(s)

    #parte 2
    #creo la directory dest se non esiste
    if os.path.exists(dest):
        print(f"Errore: {dest} esiste già", file=sys.stderr)
        sys.exit(1)
    os.mkdir(dest)
        
    #per ogni stringa creo una directory e i link simbolici ai file che la contengono
    for s in stringhe_obj:
        dir_s = os.path.join(dest, s.stringa)
        if not os.path.exists(dir_s):
            os.mkdir(dir_s)
        #creo i link simbolici ai file che contengono la stringa
        i = 0
        for file in s.file_contenenti:
            nome_link = os.path.join(dir_s, f"{i:>04}")
            os.symlink(os.path.abspath(file), nome_link)
            i += 1


if len(sys.argv)>2:
  main(sys.argv[1], sys.argv[2], sys.argv[3:])
else:
  print(f"Uso:\n\t{sys.argv[0]} src dest s1 s2 s3 ...", file=sys.stderr)