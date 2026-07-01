#include <iostream>
#include <string>
using namespace std;

#define MAX 100

typedef struct {
    char itens[MAX];
    int topo;
} pilha;

struct AutomatoPilha {
    string estados[5] = {"q0", "q1", "q2", "q3","qf"};
    char alfabetoEntrada[3] = {'a', 'b','c'};
    string estadoInicial = estados[0];
    string estadoFinail = estados[3];
    char alfabetoPilha[4] = {'A', 'B', 'C', 'Z'};
    char simboloInicialPilha = alfabetoPilha[3];
};

int cheiaPilha(pilha *p) {
    if(p->topo == MAX - 1 ) {
        cout << "Pilha cheia! " << endl << endl;
        return 1;
    }
    else {
        return 0;
    }
}

void push(pilha *p, char valorEmpilhar) {
    if(cheiaPilha(p)) {
        cout << "Pilha cheia! " << endl << endl;
    }
    else {
        p->itens[p->topo] = valorEmpilhar;
        p->topo++;  
    }
}

void iniciaPilha(pilha *p, AutomatoPilha t) {
	p->topo = 0;
    push(p, t.simboloInicialPilha);
}

int vaziaPilha(pilha *p, AutomatoPilha t) {
    if (p->topo == 1 && p->itens[0] == t.simboloInicialPilha){
        return(1); //pilha vazia
    }
    else {
        return(0);
    }
}


char pop (pilha *p, AutomatoPilha t) 
{
    if(vaziaPilha(p, t)){
        cout << "A pilha esta vazia, adicione elementos! " << endl << endl;
        return -1;
    }
    else {
        p->topo--;
        return (p->itens[p->topo]);
    }
}

void imprimePilha(pilha *p, AutomatoPilha t) {
    if (vaziaPilha(p, t)) {
        cout << "| Z |  " << endl << endl; 
        cout << " ___   ";
        return;
    }

	cout << "\nIMPRIME PILHA: " << endl;
    for (int i = p->topo - 1; i >= 0; i--) {
        cout << "|" << p->itens[i] << "|" << endl; 
    }
    cout << endl;
}

bool verificaAutomatoAPilha(string entrada, AutomatoPilha t) {
    pilha p;
    iniciaPilha(&p, t);

    string estado = t.estados[0]; // q0

    for (int i = 0; i < entrada.length(); i++) {

        char c = entrada[i];

        if (estado == t.estados[0]) {
            if (c == t.alfabetoEntrada[0]) {
                push(&p, t.alfabetoPilha[0]);
            }

            else if (c == t.alfabetoEntrada[2]) {
                estado = t.estados[1]; // só entra aqui se tiver pelo menos 1 c
            }

            else {
                return false;
            }
        }

        // q1 lendo 'c' (pelo menos um já foi lido)
        else if (estado == t.estados[1]) {
            if (c == t.alfabetoEntrada[2]) {
                // continua nos c
            }

            else if (c == t.alfabetoEntrada[1]) {
                if (!vaziaPilha(&p, t) && p.itens[p.topo - 1] == t.alfabetoPilha[0]) {
                    pop(&p, t);
                    estado = t.estados[2];
                }
                else {
                    return false;
                }
            }

            else {
                return false;
            }
        }

        // lendo 'b'
        else if (estado == t.estados[2]) {
            if (c == 'b') {
                if (!vaziaPilha(&p, t) && p.itens[p.topo - 1] == t.alfabetoPilha[0]) {
                    pop(&p, t);
                }
                else {
                    return false;
                }
            }

            else {
                return false;
            }
        }

        cout << "Lendo..." << c << endl;
        imprimePilha(&p, t);
    }

    //  aceita se passou por q1, teve pelo menos 1 c e pilha zerou
    if (estado == t.estados[2] && p.topo == 1 && p.itens[0] == t.simboloInicialPilha) {
        return true;
    }

    return false;

}
