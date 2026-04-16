import sys
def rovescia_linee(f):
    c = []
    for linea in f:
        c.append(linea.rstrip("\n")) # rstrip("\n") per togliere il carattere di a capo
    c.reverse()
    return c


def main(nomefile):
    with open(nomefile,"r") as f:
        c = rovescia_linee(f)

    nuovo_nome = nomefile + ".rev"
    with open(nuovo_nome,"w") as f2:
        for l in c:
            print(l, file=f2) # end="" per evitare di aggiungere un ulteriore a capo

if len(sys.argv)==2:
  main(sys.argv[1])
else:
  print(f"Uso:\n\t{sys.argv[0]} nomefile_risultati")