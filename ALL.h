#include <iostream>
using namespace std;

struct AutomatoLinearmenteLimitado {
    string estados[6] = {"q0", "q1", "q2", "q3", "q4", "qf"};
    char alfabetoEntrada[3] = {'a', 'b','c'};
    string estadoInicial = estados[0];
    string estadoFinal = estados[5];
    char fita[102];
    int tamanhofita;
    int cabecote;
    char bordaEsq  = '<';
    char bordaDir  = '>'; 
    char branco    = '_';   
    char marcado   = 'X';
};


void montarFita (AutomatoLinearmenteLimitado &a, string entrada) {

    a.fita[0] = a.bordaEsq;
    
    for (int i = 0; i < entrada.length(); i++) {
        a.fita[i + 1] = entrada[i];
    }

    a.fita[entrada.length() + 1] = a.bordaDir;
    a.tamanhofita = entrada.length() + 2;
    a.cabecote = 0;

}

void imprimirFita (AutomatoLinearmenteLimitado &a) {
    cout << "Fita:     ";
    for (int i = 0; i < a.tamanhofita; i++) {
        cout << "| " << a.fita[i] << " ";
    }
    cout << "|" << endl;

    cout << "Cabecote: ";
    for (int i = 0; i < a.tamanhofita; i++) {
        if (i == a.cabecote) {
            cout << "  ^ ";
        } 
        else {
            cout << "    ";
        }
    }
    cout << endl;
}


bool verificaAutomatoLinearmenteLimitado (AutomatoLinearmenteLimitado &a, string entrada) {
    montarFita(a, entrada);
    string estado = a.estadoInicial;
    int passo = 1;

    while (true) {
        cout << "---------------------------------------------------" << endl;
        cout << "Passo " << passo++ << " | Estado: " << estado << endl;
        imprimirFita(a);

        if (estado == a.estadoFinal) {
            return true;
        }   

        
        if (a.cabecote < 0 or a.cabecote >= a.tamanhofita){
            cout << "Cabecote esta fora dos limites! Rejeitado " << endl;
            return false;
        }        
        
        char simbolo = a.fita[a.cabecote];

        if (estado == a.estadoInicial) {
            if (simbolo == a.bordaEsq) {
                cout << "Transicao: (q0 , <) -> (q1, direita)" << endl;
                a.cabecote++;
                estado = a.estados[1];//q1
            } else {
                cout << "REJEITADO" << endl;
                return false;
            }
        }

        //    char alfabetoEntrada[3] = {'a', 'b','c'};

        else if (estado == a.estados[1]) { //q1
            if (simbolo == a.alfabetoEntrada[0]) {
                cout << "Transicao: (q1, a) -> (q2, marca X, direita) " << endl;
                a.fita[a.cabecote] = a.marcado;
                a.cabecote++;
                estado = a.estados[2];//q2
            }
            else if (simbolo == a.marcado) {
                cout << "Transicao: (q1, X) -> (q1, direita) " << endl;
                a.cabecote++;
            }
            else if ( simbolo == a.bordaDir) {
                cout << "Transicao: (q1, >) -> (qf, aceita) " << endl;
                estado = a.estadoFinal;  
            } 
            else {
                cout << "REJEITADA " << endl;
                return false;
            }
        }

        else if (estado == a.estados[2]) { //q2
            if (simbolo == a.alfabetoEntrada[1]) {
                cout << "Transicao: (q2, b) -> (q3, marca X, direita)" << endl;
                a.fita[a.cabecote] = a.marcado;
                a.cabecote++;
                estado = a.estados[3]; //q3
            }
            else if (simbolo == a.marcado) {
                cout << "Transicao: (q2, X) -> (q2, direita)" << endl;
                a.cabecote++;
            }
            else if (simbolo == a.alfabetoEntrada[0]) { 
                cout << "Transicao: (q2, a) -> (q2, direita)" << endl;
                a.cabecote++;
            }
            else {
                cout << "REJEITADA " << endl;
                return false;
            }
        }

        else if (estado == a.estados[3]) {
            if (simbolo == a.alfabetoEntrada[2]) {
                cout << "Transicao: (q3, c) -> (q4, marca X, esquerda) " << endl;
                a.fita[a.cabecote] = a.marcado;
                a.cabecote--;
                estado = a.estados[4];//q4
            }
            else if (simbolo == a.marcado) {
                cout << "Transicao: (q3, X) -> (q3, direita) " << endl;
                a.cabecote++;
            }
            else if (simbolo == a.alfabetoEntrada[0] || simbolo == a.alfabetoEntrada[1]) { // 'a' e 'b'
                cout << "Transicao: (q3, " << simbolo << ") -> (q3, direita)" << endl;
                a.cabecote++;
            }
            else {
                cout << "REJEITADA" << endl;
                return false;
            }
        }

        else if (estado == a.estados[4]) {
            if (simbolo == a.alfabetoEntrada[0] or simbolo == a.alfabetoEntrada[1] or simbolo == a.marcado) {
                cout << "Transicao: (q4, " << simbolo << ") -> (q4, esquerda) "  << endl;
                a.cabecote--;
            }
            else if ( simbolo == a.bordaEsq) {
                cout << "Transicao: (q4, <) -> (q1, direita) " << endl;
                a.cabecote++;
                estado = a.estados[1];
            }
            else {
                cout << "REJEITADA" << endl;
                return false;
            }
        }

        if (estado == a.estadoFinal) {
            return true; 
        }

    }
}
