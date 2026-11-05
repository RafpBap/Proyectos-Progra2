/*
================================================================================
PLANTILLA DE EXAMEN - PILAS Y COLAS (NODOS, PUNTEROS, ELIMINACIÓN Y PATRONES)
Estructuras dinámicas basadas en nodos dinámicos y punteros.
================================================================================
*/

#include <iostream>
#include <stdexcept>
#include <string>

// ============================================================================
// BLOQUE 1: DEFINICIÓN DE NODOS (SIMPLES Y DOBLES)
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
// BLOQUE 2: PILA DINÁMICA CON ELIMINACIÓN ESPECÍFICA Y POR SALTO (POSICIÓN / VALOR)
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

    // 1. ELIMINAR NODO POR POSICIÓN (1-indexed: 1 = tope, 2 = debajo del tope, etc.)
    // Conserva la estructura restando solo el nodo seleccionado.
    bool eliminarPorPosicion(int pos) {
        if (estaVacia() || pos < 1 || pos > (int)tam) return false;

        // Caso nodo tope
        if (pos == 1) {
            desapilar();
            return true;
        }

        NodoSimple<T>* actual = tope;
        for (int i = 1; i < pos - 1 && actual != nullptr; ++i) {
            actual = actual->siguiente;
        }

        if (actual != nullptr && actual->siguiente != nullptr) {
            NodoSimple<T>* aEliminar = actual->siguiente;
            actual->siguiente = aEliminar->siguiente;
            delete aEliminar;
            tam--;
            return true;
        }

        return false;
    }

    // 2. ELIMINAR NODO POR VALOR ESPECÍFICO
    bool eliminarPorValor(T valor) {
        if (estaVacia()) return false;

        if (tope->dato == valor) {
            desapilar();
            return true;
        }

        NodoSimple<T>* actual = tope;
        while (actual->siguiente != nullptr && actual->siguiente->dato != valor) {
            actual = actual->siguiente;
        }

        if (actual->siguiente != nullptr) {
            NodoSimple<T>* aEliminar = actual->siguiente;
            actual->siguiente = aEliminar->siguiente;
            delete aEliminar;
            tam--;
            return true;
        }

        return false;
    }

    // 3. ELIMINAR NODOS DE 2 EN 2 (EJ. ELIMINAR POSICIONES PARES: 2, 4, 6, 8...)
    void eliminarDeDosEnDos() {
        if (estaVacia()) return;

        NodoSimple<T>* actual = tope;
        int pos = 1;

        while (actual != nullptr && actual->siguiente != nullptr) {
            // actual->siguiente representa la posicion par (pos + 1)
            NodoSimple<T>* aEliminar = actual->siguiente;
            actual->siguiente = aEliminar->siguiente;
            delete aEliminar;
            tam--;

            // Avanzamos al siguiente nodo impar
            actual = actual->siguiente;
            pos += 2;
        }
    }

    void mostrar() const {
        if (estaVacia()) {
            std::cout << "[Pila Vacia]
";
            return;
        }
        NodoSimple<T>* actual = tope;
        std::cout << "TOPE -> ";
        while (actual != nullptr) {
            std::cout << "[" << actual->dato << "] ";
            actual = actual->siguiente;
        }
        std::cout << "
";
    }

    bool estaVacia() const { return tope == nullptr; }
    size_t tamano() const { return tam; }
};
// FIN BLOQUE 2


// ============================================================================
// BLOQUE 3: COLA DINÁMICA CON ELIMINACIÓN POR POSICIÓN, VALOR Y PATRÓN (2 EN 2)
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

    // 1. ELIMINAR NODO POR POSICIÓN (1 = Frente, 2, 3...)
    bool eliminarPorPosicion(int pos) {
        if (estaVacia() || pos < 1 || pos > (int)tam) return false;

        if (pos == 1) {
            desencolar();
            return true;
        }

        NodoSimple<T>* actual = frenteNodo;
        for (int i = 1; i < pos - 1 && actual != nullptr; ++i) {
            actual = actual->siguiente;
        }

        if (actual != nullptr && actual->siguiente != nullptr) {
            NodoSimple<T>* aEliminar = actual->siguiente;
            if (aEliminar == finNodo) {
                finNodo = actual;
            }
            actual->siguiente = aEliminar->siguiente;
            delete aEliminar;
            tam--;
            return true;
        }

        return false;
    }

    // 2. ELIMINAR NODOS DE 2 EN 2 (POSICIONES PARES 2, 4, 6...)
    void eliminarDeDosEnDos() {
        if (estaVacia()) return;

        NodoSimple<T>* actual = frenteNodo;

        while (actual != nullptr && actual->siguiente != nullptr) {
            NodoSimple<T>* aEliminar = actual->siguiente;

            if (aEliminar == finNodo) {
                finNodo = actual;
            }

            actual->siguiente = aEliminar->siguiente;
            delete aEliminar;
            tam--;

            actual = actual->siguiente;
        }
    }

    void mostrar() const {
        if (estaVacia()) {
            std::cout << "[Cola Vacia]
";
            return;
        }
        NodoSimple<T>* actual = frenteNodo;
        std::cout << "FRENTE -> ";
        while (actual != nullptr) {
            std::cout << "[" << actual->dato << "] ";
            actual = actual->siguiente;
        }
        std::cout << "<- FIN
";
    }

    bool estaVacia() const { return frenteNodo == nullptr; }
    size_t tamano() const { return tam; }
};
// FIN BLOQUE 3


// ============================================================================
// BLOQUE 4: COLA DOBLEMENTE ENLAZADA CON ELIMINACIÓN DE NODOS ESPECÍFICOS Y DE 2 EN 2
// ============================================================================
// INICIO BLOQUE 4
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

    // ELIMINAR NODO POR POSICIÓN EN DOBLE ENLACE
    bool eliminarPorPosicion(int pos) {
        if (estaVacia() || pos < 1 || pos > (int)tam) return false;

        if (pos == 1) {
            desencolar();
            return true;
        }

        NodoDoble<T>* actual = frenteNodo;
        for (int i = 1; i < pos && actual != nullptr; ++i) {
            actual = actual->siguiente;
        }

        if (actual == nullptr) return false;

        if (actual == finNodo) {
            finNodo = finNodo->anterior;
            finNodo->siguiente = nullptr;
            delete actual;
            tam--;
            return true;
        }

        // Reajuste de punteros anterior y siguiente
        actual->anterior->siguiente = actual->siguiente;
        actual->siguiente->anterior = actual->anterior;
        delete actual;
        tam--;
        return true;
    }

    // ELIMINAR NODOS DE 2 EN 2 (POSICIONES PARES)
    void eliminarDeDosEnDos() {
        if (estaVacia()) return;

        NodoDoble<T>* actual = frenteNodo;

        while (actual != nullptr && actual->siguiente != nullptr) {
            NodoDoble<T>* aEliminar = actual->siguiente;

            if (aEliminar == finNodo) {
                finNodo = actual;
                actual->siguiente = nullptr;
            } else {
                actual->siguiente = aEliminar->siguiente;
                aEliminar->siguiente->anterior = actual;
            }

            delete aEliminar;
            tam--;

            actual = actual->siguiente;
        }
    }

    void mostrarAdelante() const {
        if (estaVacia()) { std::cout << "[Cola Doble Vacia]
"; return; }
        NodoDoble<T>* actual = frenteNodo;
        std::cout << "FRENTE -> ";
        while (actual != nullptr) {
            std::cout << "[" << actual->dato << "] ";
            actual = actual->siguiente;
        }
        std::cout << "<- FIN
";
    }

    void mostrarAtras() const {
        if (estaVacia()) { std::cout << "[Cola Doble Vacia]
"; return; }
        NodoDoble<T>* actual = finNodo;
        std::cout << "FIN -> ";
        while (actual != nullptr) {
            std::cout << "[" << actual->dato << "] ";
            actual = actual->anterior;
        }
        std::cout << "<- FRENTE
";
    }

    bool estaVacia() const { return frenteNodo == nullptr; }
    size_t tamano() const { return tam; }
};
// FIN BLOQUE 4


// ============================================================================
// BLOQUE 5: EJERCICIO CONVERSIÓN PILA A COLA Y RETORNO
// ============================================================================
// INICIO BLOQUE 5
template <typename T>
ColaNodos<T> convertirPilaACola(PilaNodos<T>& pilaOrigen) {
    ColaNodos<T> colaDestino;
    PilaNodos<T> pilaAux;

    while (!pilaOrigen.estaVacia()) {
        pilaAux.apilar(pilaOrigen.desapilar());
    }

    while (!pilaAux.estaVacia()) {
        colaDestino.encolar(pilaAux.desapilar());
    }

    return colaDestino;
}
// FIN BLOQUE 5


// ============================================================================
// BLOQUE 6: MAIN INTERACTIVO CON OPCIONES DE ELIMINACIÓN
// ============================================================================
// INICIO BLOQUE 6
int main() {
    PilaNodos<int> miPila;
    ColaDobleEnlazada<int> miColaDoble;
    int cantidad, val, posEliminar;

    std::cout << "=======================================================
";
    std::cout << "  PLANTILLA EXAMEN: INGRESO Y ELIMINACIÓN DE NODOS      
";
    std::cout << "=======================================================

";

    // 1. INGRESO DINÁMICO POR EL USUARIO EN LA PILA
    std::cout << "Cuantos nodos deseas ingresar en la Pila?: ";
    std::cin >> cantidad;

    for (int i = 0; i < cantidad; ++i) {
        std::cout << "Valor para el nodo " << (i + 1) << ": ";
        std::cin >> val;
        miPila.apilar(val);
    }

    std::cout << "
Estado inicial de la Pila:
";
    miPila.mostrar();

    // 2. ELIMINAR UN NODO ESPECÍFICO CONSERVANDO LA PILA
    std::cout << "
--- EJERCICIO 1: ELIMINAR UN NODO ESPECÍFICO ---
";
    std::cout << "Indica el numero de nodo a eliminar (ej. 4 para el 4to nodo): ";
    std::cin >> posEliminar;

    if (miPila.eliminarPorPosicion(posEliminar)) {
        std::cout << "-> Se elimino exitosamente el nodo " << posEliminar << " conservando los demas.
";
    } else {
        std::cout << "-> Posicion no valida.
";
    }

    std::cout << "Pila resultante despues de eliminar el nodo " << posEliminar << ":
";
    miPila.mostrar();

    // 3. EJERCICIO: ELIMINAR NODOS DE 2 EN 2 (POSICIONES PARES)
    std::cout << "
--- EJERCICIO 2: ELIMINAR NODOS DE 2 EN 2 (PARES: 2, 4, 6...) ---
";
    std::cout << "Aplicando eliminacion de 2 en 2 en la Pila actual...
";
    miPila.eliminarDeDosEnDos();
    std::cout << "Pila tras eliminar de 2 en 2:
";
    miPila.mostrar();

    // 4. PRUEBA CON COLA DOBLEMENTE ENLAZADA INTERACTIVA
    std::cout << "
-------------------------------------------------------
";
    std::cout << "Cuantos nodos deseas ingresar en la Cola Doble?: ";
    std::cin >> cantidad;

    for (int i = 0; i < cantidad; ++i) {
        std::cout << "Valor para el nodo " << (i + 1) << ": ";
        std::cin >> val;
        miColaDoble.encolar(val);
    }

    std::cout << "
Cola Doble inicial:
";
    miColaDoble.mostrarAdelante();

    std::cout << "
Aplicando eliminacion de 2 en 2 en la Cola Doble...
";
    miColaDoble.eliminarDeDosEnDos();

    std::cout << "Cola Doble despues de eliminar de 2 en 2 (Vista Adelante):
";
    miColaDoble.mostrarAdelante();

    std::cout << "Cola Doble despues de eliminar de 2 en 2 (Vista Inversa por Puntero Anterior):
";
    miColaDoble.mostrarAtras();

    std::cout << "
=======================================================
";
    std::cout << "                 FIN DE LA PRUEBA                       
";
    std::cout << "=======================================================
";

    return 0;
}
// FIN BLOQUE 6
