#include <iostream>

using namespace std;

struct Nodo {
	int dato;
	Nodo* sig;
	Nodo* ant;
};

void insertar(Nodo*& cabeza, int valor){
	Nodo* nuevo = new Nodo();
	nuevo->dato = valor;


	if (cabeza == NULL){
		cabeza= nuevo;
		cabeza->sig=cabeza;
		cabeza->ant = cabeza;
	}
	else {
		Nodo* ultimo = cabeza->ant;
		ultimo->sig = nuevo;
		nuevo->ant= ultimo;
		nuevo->sig = cabeza;
		cabeza->ant = nuevo;
	
	}
}

void mostrar(Nodo* cabeza){
	if (cabeza == NULL ){
		cout << "La lista esta vacía."<< endl;
		return;
	}
	Nodo* temp=cabeza;
	
	do {
		cout << temp->dato << "<->";
		
		temp = temp->sig;
	}
	while (temp!=cabeza);
	cout << "(inicio)"<< endl;
}

void eliminarCadaN(Nodo*& cabeza, int N){
	if (cabeza == NULL || N<=1) return;
	
	int totalNodos= 0;
	Nodo* temp = cabeza;
	do{
		totalNodos++;
		temp = temp->sig;
		
	} while (temp!= cabeza);
	
	Nodo* actual = cabeza;
	int pasos = 1;
	int evaluados = 0;
	
	while (evaluados < totalNodos){
		if (pasos == N){
			Nodo* aEliminar = actual;
			actual = actual->sig;
			
			aEliminar->ant->sig =aEliminar->sig;
			aEliminar->sig->ant= aEliminar->ant;
			
			if(aEliminar == cabeza){
				cabeza=actual;
			}
		
			delete aEliminar;
			pasos = 1;
		}
		else{
			actual = actual->sig;
			pasos++;
		
		}
		evaluados++;
	}
}

int main(){
	Nodo* cabeza = NULL;
	int n;
	
	for (int i = 1; i<=5; i++){
		insertar(cabeza, i);
	}
	
	cout << "lista inicial: ";
	mostrar (cabeza);
	
	cout<<"ingrese valor de n para eliminar de N en N pasos";
	cin>> n;
	
	eliminarCadaN(cabeza, n);
	
	cout<<"lista despues de la eliminación:";
	mostrar(cabeza);
	
	return 0;
}
