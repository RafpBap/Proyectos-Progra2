/*
================================================================================
PLANTILLA DE EXAMEN - PILAS Y COLAS CON NODOS Y PUNTEROS (C++)
Estructuras dinámicas basadas estrictamente en nodos (Node) y punteros (*).
================================================================================
*/

#include <iostream>
#include <stdexcept>
#include <string>



// ============================================================================
// BLOQUE 1: DEFINICIÓN DE NODOS
// ============================================================================
// INICIO BLOQUE 1
template <typename T>
struct NodoSimple {
    T dato;
    NodoSimple<T>* siguiente;

    NodoSimple(T val) : dato(val), siguiente(nullptr) {}
};

template <typename T>
struct NodoDoble {
    T dato;
    NodoDoble<T>* siguiente;
    NodoDoble<T>* anterior;

    NodoDoble(T val) : dato(val), siguiente(nullptr), anterior(nullptr) {}
};
// FIN BLOQUE 1





// ============================================================================
// BLOQUE 2: PILA DINÁMICA SIMPLE (LIFO - PUNTERO A TOPE)
// ============================================================================
// INICIO BLOQUE 2
template <typename T>
class PilaNodos {
private:
    NodoSimple<T>* tope;
    size_t tam;

public:
    PilaNodos() : tope(nullptr), tam(0) {}

    ~PilaNodos() {
        while (!estaVacia()) {
            desapilar();
        }
    }

    void apilar(T valor) {
        NodoSimple<T>* nuevo = new NodoSimple<T>(valor);
        nuevo->siguiente = tope;
        tope = nuevo;
        tam++;
    }

    T desapilar() {
        if (estaVacia()) throw std::underflow_error("Pila vacia.");
        NodoSimple<T>* aux = tope;
        T valor = aux->dato;
        tope = tope->siguiente;
        delete aux;
        tam--;
        return valor;
    }

    T cima() const {
        if (estaVacia()) throw std::underflow_error("Pila vacia.");
        return tope->dato;
    }

    bool estaVacia() const { return tope == nullptr; }
    size_t tamano() const { return tam; }
};
// FIN BLOQUE 2





// ============================================================================
// BLOQUE 3: COLA DINÁMICA SIMPLE (FIFO - PUNTEROS FRENTE Y FIN)
// ============================================================================
// INICIO BLOQUE 3
template <typename T>
class ColaNodos {
private:
    NodoSimple<T>* frenteNodo;
    NodoSimple<T>* finNodo;
    size_t tam;

public:
    ColaNodos() : frenteNodo(nullptr), finNodo(nullptr), tam(0) {}

    ~ColaNodos() {
        while (!estaVacia()) {
            desencolar();
        }
    }

    void encolar(T valor) {
        NodoSimple<T>* nuevo = new NodoSimple<T>(valor);
        if (estaVacia()) {
            frenteNodo = finNodo = nuevo;
        } else {
            finNodo->siguiente = nuevo;
            finNodo = nuevo;
        }
        tam++;
    }

    T desencolar() {
        if (estaVacia()) throw std::underflow_error("Cola vacia.");
        NodoSimple<T>* aux = frenteNodo;
        T valor = aux->dato;
        frenteNodo = frenteNodo->siguiente;
        if (frenteNodo == nullptr) {
            finNodo = nullptr;
        }
        delete aux;
        tam--;
        return valor;
    }

    T frente() const {
        if (estaVacia()) throw std::underflow_error("Cola vacia.");
        return frenteNodo->dato;
    }

    bool estaVacia() const { return frenteNodo == nullptr; }
    size_t tamano() const { return tam; }
};
// FIN BLOQUE 3





// ============================================================================
// BLOQUE 4: EJERCICIO 1 - PASAR ELEMENTOS DE PILA A COLA Y RETORNAR COLA (CON NODOS)
// ============================================================================
// INICIO EJERCICIO 1
template <typename T>
ColaNodos<T> convertirPilaACola(PilaNodos<T>& pilaOrigen) {
    ColaNodos<T> colaDestino;
    PilaNodos<T> pilaAux;

    // Para mantener el orden FIFO original, volteamos con una pila auxiliar
    while (!pilaOrigen.estaVacia()) {
        pilaAux.apilar(pilaOrigen.desapilar());
    }

    while (!pilaAux.estaVacia()) {
        colaDestino.encolar(pilaAux.desapilar());
    }

    return colaDestino;
}
// FIN EJERCICIO 1




// ============================================================================
// BLOQUE 5: EJERCICIO 2 - COLA DOBLEMENTE ENLAZADA (CON PUNTEROS SIGUIENTE Y ANTERIOR)
// ============================================================================
// INICIO EJERCICIO 2
template <typename T>
class ColaDobleEnlazada {
private:
    NodoDoble<T>* frenteNodo;
    NodoDoble<T>* finNodo;
    size_t tam;

public:
    ColaDobleEnlazada() : frenteNodo(nullptr), finNodo(nullptr), tam(0) {}

    ~ColaDobleEnlazada() {
        while (!estaVacia()) {
            desencolar();
        }
    }

    void encolar(T valor) {
        NodoDoble<T>* nuevo = new NodoDoble<T>(valor);
        if (estaVacia()) {
            frenteNodo = finNodo = nuevo;
        } else {
            finNodo->siguiente = nuevo;
            nuevo->anterior = finNodo;
            finNodo = nuevo;
        }
        tam++;
    }

    T desencolar() {
        if (estaVacia()) throw std::underflow_error("Cola doble vacia.");
        NodoDoble<T>* aux = frenteNodo;
        T valor = aux->dato;

        frenteNodo = frenteNodo->siguiente;
        if (frenteNodo != nullptr) {
            frenteNodo->anterior = nullptr;
        } else {
            finNodo = nullptr;
        }

        delete aux;
        tam--;
        return valor;
    }

    bool estaVacia() const { return frenteNodo == nullptr; }
    size_t tamano() const { return tam; }

    void mostrarAdelanteAatras() const {
        NodoDoble<T>* actual = frenteNodo;
        std::cout << "Frente -> Fin: ";
        while (actual != nullptr) {
            std::cout << actual->dato << " ";
            actual = actual->siguiente;
        }
        std::cout << std::endl;
    }

    void mostrarAtrasAadelante() const {
        NodoDoble<T>* actual = finNodo;
        std::cout << "Fin -> Frente: ";
        while (actual != nullptr) {
            std::cout << actual->dato << " ";
            actual = actual->anterior;
        }
        std::cout << std::endl;
    }
};
// FIN EJERCICIO 2




// ============================================================================
// BLOQUE 6: EJERCICIO 3 - PILA DOBLEMENTE ENLAZADA (CON PUNTEROS SIGUIENTE Y ANTERIOR)
// ============================================================================
// INICIO EJERCICIO 3
template <typename T>
class PilaDobleEnlazada {
private:
    NodoDoble<T>* tope;
    size_t tam;

public:
    PilaDobleEnlazada() : tope(nullptr), tam(0) {}

    ~PilaDobleEnlazada() {
        while (!estaVacia()) {
            desapilar();
        }
    }

    void apilar(T valor) {
        NodoDoble<T>* nuevo = new NodoDoble<T>(valor);
        if (tope != nullptr) {
            tope->siguiente = nuevo;
            nuevo->anterior = tope;
        }
        tope = nuevo;
        tam++;
    }

    T desapilar() {
        if (estaVacia()) throw std::underflow_error("Pila doble vacia.");
        NodoDoble<T>* aux = tope;
        T valor = aux->dato;

        tope = tope->anterior;
        if (tope != nullptr) {
            tope->siguiente = nullptr;
        }

        delete aux;
        tam--;
        return valor;
    }

    bool estaVacia() const { return tope == nullptr; }
    size_t tamano() const { return tam; }
};
// FIN EJERCICIO 3




// ============================================================================
// BLOQUE 7: MAIN (PRUEBAS Y EJECUCIÓN COMPLETA)
// ============================================================================
// INICIO BLOQUE 7
int main() {
    std::cout << "===========================================
";
    std::cout << " PRUEBAS: PILAS Y COLAS CON NODOS / PUNTEROS 
";
    std::cout << "===========================================

";

    // 1. Prueba Pila a Cola con Nodos
    std::cout << "--- 1. Paso de Pila a Cola (Nodos Simples) ---
";
    PilaNodos<int> miPila;
    miPila.apilar(10);
    miPila.apilar(20);
    miPila.apilar(30);

    ColaNodos<int> miCola = convertirPilaACola(miPila);
    std::cout << "Desencolando resultado: ";
    while (!miCola.estaVacia()) {
        std::cout << miCola.desencolar() << " ";
    }
    std::cout << "

";

    // 2. Prueba Cola Doblemente Enlazada
    std::cout << "--- 2. Cola Doblemente Enlazada ---
";
    ColaDobleEnlazada<int> cDoble;
    cDoble.encolar(100);
    cDoble.encolar(200);
    cDoble.encolar(300);

    cDoble.mostrarAdelanteAatras();
    cDoble.mostrarAtrasAadelante();
    std::cout << "
";

    // 3. Prueba Pila Doblemente Enlazada
    std::cout << "--- 3. Pila Doblemente Enlazada ---
";
    PilaDobleEnlazada<std::string> pDoble;
    pDoble.apilar("Nodo1");
    pDoble.apilar("Nodo2");
    pDoble.apilar("Nodo3");

    std::cout << "Desapilando de Pila Doble: ";
    while (!pDoble.estaVacia()) {
        std::cout << pDoble.desapilar() << " ";
    }
    std::cout << "

";

    return 0;
}
// FIN BLOQUE 7
