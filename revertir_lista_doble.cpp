#include <iostream>

using namespace std;

struct Nodo {
	int dato;
	Nodo* sig;
};

Nodo* invertirLista(Nodo* cabeza ){
	Nodo* anterior = NULL;
	Nodo* actual = cabeza;
	Nodo* siguiente = NULL;
	
	while (actual !=NULL){
		siguiente = actual->sig;
		actual->sig = anterior;
		anterior = actual;
		actual = siguiente;
	}
	
	return anterior;
}



