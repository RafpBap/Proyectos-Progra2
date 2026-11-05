#include <iostream>

// Definición del Nodo para construir la pila manualmente
struct Nodo {
    int dato;
    Nodo* siguiente;
};

// Función para insertar un elemento en la pila (Push)
void push(Nodo*& tope, int valor) {
    Nodo* nuevoNodo = new Nodo();
    nuevoNodo->dato = valor;
    nuevoNodo->siguiente = tope;
    tope = nuevoNodo;
}

// Función para sacar un elemento de la pila (Pop)
int pop(Nodo*& tope) {
    if (tope == nullptr) {
        return -1; // Pila vacía
    }
    Nodo* temp = tope;
    int valor = temp->dato;
    tope = tope->siguiente;
    delete temp;
    return valor;
}

// Función para ver el elemento del tope sin sacarlo
int verTope(Nodo* tope) {
    if (tope == nullptr) {
        return -1;
    }
    return tope->dato;
}

// Verificar si la pila está vacía
bool estaVacia(Nodo* tope) {
    return tope == nullptr;
}

// Algoritmo de ordenamiento usando EXCLUSIVAMENTE pilas hechas a mano con nodos
void ordenarPila(Nodo*& pilaOriginal) {
    Nodo* pilaAux = nullptr; // Pila auxiliar también construida con nodos

    while (!estaVacia(pilaOriginal)) {
        int temp = pop(pilaOriginal);

        // Mientras la pila auxiliar no esté vacía y su tope sea mayor que el elemento actual,
        // regresamos los elementos a la pila original.
        while (!estaVacia(pilaAux) && verTope(pilaAux) > temp) {
            push(pilaOriginal, pop(pilaAux));
        }

        push(pilaAux, temp);
    }

    // Pasamos los elementos de vuelta a la pila original 
    // para que el menor quede en el tope y el mayor en el fondo.
    while (!estaVacia(pilaAux)) {
        push(pilaOriginal, pop(pilaAux));
    }
}

// Función auxiliar para imprimir la pila de tope a fondo
void imprimirPila(Nodo* tope) {
    std::cout << "[Tope] ";
    Nodo* actual = tope;
    while (actual != nullptr) {
        std::cout << actual->dato << " ";
        actual = actual->siguiente;
    }
    std::cout << "[Fondo]" << std::endl;
}

int main() {
    Nodo* miPila = nullptr; // Inicializamos la pila vacía
    int cantidad, valor;

    std::cout << "=== ORDENAR PILA DE NODOS (INTERACTIVO) ===" << std::endl;
    std::cout << "¿Cuantos elementos deseas ingresar a la pila?: ";
    std::cin >> cantidad;

    for (int i = 0; i < cantidad; ++i) {
        std::cout << "Ingresa el valor para el elemento " << (i + 1) << ": ";
        std::cin >> valor;
        push(miPila, valor);
    }

    std::cout << "\nPila ingresada (desordenada):\n";
    imprimirPila(miPila);

    ordenarPila(miPila);

    std::cout << "\nPila ordenada (Menor en tope, Mayor en fondo):\n";
    imprimirPila(miPila);

    return 0;
}
