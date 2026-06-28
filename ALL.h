#include <iostream>
using namespace std;

struct AutomatoLinearmenteLimitado {
    string estados[5] = {"q0", "q1", "q2", "q3","qf"};
    char alfabetoEntrada[3] = {'a', 'b','c'};
    string estadoInicial = estados[0];
    string estadoFinal = estados[3];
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
    a.cabecote = 1;

}

void imprimirFita (AutomatoLinearmenteLimitado &a) {
    cout << "Fita:  ";
    for (int i = 0; i < a.tamanhofita; i++) {
        cout << "| " << a.fita[i] << " ";
    }
    cout << "|" << endl;

    cout << "Cabecote: ";
    for (int i = 0; i < a.tamanhofita; i++) {
        if (i == a.cabecote) {
            cout << "  ^  ";
        } 
        else {
            cout << "     ";
        }

    }
    cout << endl;
}


bool verificaAutomatoLinearmenteLimitado (AutomatoLinearmenteLimitado &a, string entrada) {
    montarFita(a, entrada);
    string estado = a.estadoInicial;

    while (true) {
        imprimirFita(a);

        char simbolo = a.fita[a.cabecote];

        if (a.cabecote <= 0 or a.cabecote >= a.tamanhofita - 1){
            cout << "Cabecote esta fora dos limites! Rejeitado " << endl;
            return false;
        }

        if (estado == a.estadoInicial){ //q0 
            if (simbolo == a.alfabetoEntrada[0]) { // 'a'
                a.fita[a.cabecote] = a.marcado;
                a.cabecote++;
                estado = a.estados[1]; // q1
            }
            else if (simbolo == a.marcado) { // X
                a.cabecote++;
            }
            else if (simbolo == a.bordaDir) {
                estado = a.estadoFinal;
            }
            else {
                cout << "REJEITADO " << endl;
                return false;
            }
        } 

        else if (estado == a.estados[1]) { //q1
            if (simbolo == a.alfabetoEntrada[0] or simbolo == a.marcado) { // 'a' ou X
                a.cabecote++;
            }
            //    string estados[5] = {"q0", "q1", "q2", "q3","qf"};
            else if (simbolo == a.alfabetoEntrada[1]) { // 'b'
                a.fita[a.cabecote] = a.marcado;
                a.cabecote++;
                estado = a.estados[2];
            }
            else {
                cout << "REJEITADO " << endl;
                return false;
            }
        }

        //    char alfabetoEntrada[3] = {'a', 'b','c'};

        else if (estado == a.estados[2]) {
            if (simbolo == a.alfabetoEntrada[1] or simbolo == a.marcado) {
                a.cabecote++;
            }
            else if (simbolo == a.alfabetoEntrada[2]) {
                a.fita[a.cabecote] = a.marcado;
                a.cabecote--;
                estado = a.estados[3];
            }
            else {
                cout << " REJEITADA " << endl;
                return false;
            }
        }

        else if (estado == a.estados[3]) {
            if (simbolo == a.marcado or simbolo == a.alfabetoEntrada[1]) {
                a.cabecote--;
            }

            else if (simbolo == a.alfabetoEntrada[0]) {
                a.cabecote++;
                estado = a.estadoInicial;
            }
            else {
                cout << "REJEITA " << endl;
                return false;
            }
        }

        if (estado == a.estadoFinal) {
            return true ;
        }
    }
}
