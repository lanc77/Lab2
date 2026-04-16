#define _GNU_SOURCE 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct nodo {
  char *chiave;
  char *linea;
  struct nodo *left, *right;
} nodo;

nodo *nodo_crea(char *s1, char *s2)
{
  nodo *a  = malloc(sizeof(*a));
  a->chiave = strdup(s1); 
  a->linea = strdup(s2); 
  a->left = a->right = NULL;
  return a;
}

void nodo_stampa(const nodo *a, FILE *f) {
  fprintf(f,"<%-14s> <%s>\n",a->chiave,a->linea);
}

void nodo_distruggi_singolo(nodo *a) {
    if (a) {
        free(a->chiave);
        free(a->linea);
        free(a);
    }
}

void albero_distruggi(nodo *a) {
    if (a == NULL) return;
    albero_distruggi(a->left);
    albero_distruggi(a->right);
    nodo_distruggi_singolo(a);
}

void visita(const nodo *a) {
    if (a == NULL) return;
    visita(a->left);
    nodo_stampa(a, stdout);
    visita(a->right);
}

nodo *inserisci(nodo *radice, nodo *nuovo) {
    if (radice == NULL) {
        return nuovo;
    }
    int cmp = strcmp(nuovo->chiave, radice->chiave);
    if (cmp == 0) {
        cmp = strcmp(nuovo->linea, radice->linea);
    }
    if (cmp < 0) {
        radice->left = inserisci(radice->left, nuovo);
    } else if (cmp > 0) {
        radice->right = inserisci(radice->right, nuovo);
    } else {          // Caso cmp == 0 quindi quando è duplicato
        fprintf(stderr, "Duplicato ignorato: <%s> <%s>\n", nuovo->chiave, nuovo->linea);
        nodo_distruggi_singolo(nuovo);  
    }
    return radice;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <nome_file>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (!f) {
        perror("Errore apertura file");
        return 1;
    }

    nodo *root = NULL;
    
    char *b = NULL;     
    char *z = NULL;    
    
    size_t len = 0;    
    ssize_t nread;    

    while ((nread = getline(&b, &len, f)) != -1) {
        if (nread > 0 && b[nread - 1] == '\n') {
            b[nread - 1] = '\0';
        }
        char *copia_per_token = strdup(b);
        if (!copia_per_token) {
            perror("Errore strdup");    
            exit(EXIT_FAILURE);
        }

        char *token = strtok(copia_per_token, " ");
        z = "MANCA";

        if (token != NULL) {
            char *secondo_token = strtok(NULL, " ");
            if (secondo_token != NULL) {
                z = secondo_token;
            }
        }
        nodo *n = nodo_crea(z, b);
        root = inserisci(root, n);
        free(copia_per_token);
    }
    fclose(f);  
    free(b);
    visita(root);
    albero_distruggi(root);
    return 0;
}