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

    string estado = t.estados[0];  //0 = q0, 1 = q1

    for (int i = 0; i < entrada.length(); i++) {

        char c = entrada[i];

        if(estado == t.estados[0]) {
            if(c == t.alfabetoEntrada[0]) {
                push(&p, t.alfabetoPilha[0]); //empilhando A
            }
            else if (c == t.alfabetoEntrada[1]) {
                if(!vaziaPilha(&p, t) && p.itens[p.topo - 1] == t.alfabetoPilha[0]) { //verifica se no topo da pilha, se existe um A alí, so pode remover se tiver um a alí
                    pop(&p, t);
                    estado = t.estados[1];
                } 
                else {
                    return false;
                }
            }
            else {
                return false;
            }
        }

        else if (estado == t.estados[1]) {
            if(c == t.alfabetoEntrada[1]) {
                if(!vaziaPilha(&p, t) && p.itens[p.topo - 1] == t.alfabetoPilha[0]) {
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
        cout << "Lendo: " << c << endl;
        imprimePilha(&p, t);
    }

    //aceita so se sobrou o Z
    if(p.topo == 1 && p.itens[0] == t.simboloInicialPilha) {
        return true;
    }

    return false;

}
