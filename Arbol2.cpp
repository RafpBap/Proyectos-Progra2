#include <iostream>

using namespace std;

struct Nodo {
    int valor;
    Nodo* izquierda;
    Nodo* derecha;
};

int contarNodos(Nodo* raiz) {
    if (raiz == nullptr) {
        return 0;
    }
    return 1 + contarNodos(raiz->izquierda) + contarNodos(raiz->derecha);
}

void extraerValores(Nodo* raiz, int* arreglo, int& posicion) {
    if (raiz == nullptr) {
        return;
    }
    arreglo[posicion] = raiz->valor;
    posicion++;
    extraerValores(raiz->izquierda, arreglo, posicion);
    extraerValores(raiz->derecha, arreglo, posicion);
}

void liberarArbol(Nodo* raiz) {
    if (raiz == nullptr) {
        return;
    }
    liberarArbol(raiz->izquierda);
    liberarArbol(raiz->derecha);
    delete raiz;
}

void ordenarDescendente(int* arreglo, int total) {
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - i - 1; j++) {
            if (arreglo[j] < arreglo[j + 1]) {
                int auxiliar = arreglo[j];
                arreglo[j] = arreglo[j + 1];
                arreglo[j + 1] = auxiliar;
            }
        }
    }
}

void ordenarAscendente(int* arreglo, int total) {
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - i - 1; j++) {
            if (arreglo[j] > arreglo[j + 1]) {
                int auxiliar = arreglo[j];
                arreglo[j] = arreglo[j + 1];
                arreglo[j + 1] = auxiliar;
            }
        }
    }
}

Nodo* construirArbol(int* arreglo, int indice, int total) {
    if (indice >= total) {
        return nullptr;
    }
    Nodo* nuevo = new Nodo;
    nuevo->valor = arreglo[indice];
    nuevo->izquierda = construirArbol(arreglo, 2 * indice + 1, total);
    nuevo->derecha = construirArbol(arreglo, 2 * indice + 2, total);
    return nuevo;
}

Nodo* construirBalanceado(int* arreglo, int inicio, int fin) {
    if (inicio > fin) {
        return nullptr;
    }
    int medio = (inicio + fin) / 2;
    Nodo* nuevo = new Nodo;
    nuevo->valor = arreglo[medio];
    nuevo->izquierda = construirBalanceado(arreglo, inicio, medio - 1);
    nuevo->derecha = construirBalanceado(arreglo, medio + 1, fin);
    return nuevo;
}

void agregarValor(Nodo*& raiz, int nuevoValor) {
    int cantidad = contarNodos(raiz);
    int* datos = new int[cantidad + 1];
    int posicion = 0;

    extraerValores(raiz, datos, posicion);
    datos[cantidad] = nuevoValor;
    cantidad++;

    ordenarDescendente(datos, cantidad);
    liberarArbol(raiz);
    raiz = construirArbol(datos, 0, cantidad);

    delete[] datos;
}

void eliminarValor(Nodo*& raiz, int valorEliminar) {
    int cantidad = contarNodos(raiz);
    if (cantidad == 0) {
        cout << "El arbol esta vacio." << endl;
        return;
    }

    int* datos = new int[cantidad];
    int posicion = 0;
    extraerValores(raiz, datos, posicion);

    int encontrado = -1;
    for (int i = 0; i < cantidad; i++) {
        if (datos[i] == valorEliminar) {
            encontrado = i;
            break;
        }
    }

    if (encontrado == -1) {
        cout << "Valor no encontrado en el arbol." << endl;
        delete[] datos;
        return;
    }

    for (int i = encontrado; i < cantidad - 1; i++) {
        datos[i] = datos[i + 1];
    }
    cantidad--;

    ordenarDescendente(datos, cantidad);
    liberarArbol(raiz);
    raiz = construirArbol(datos, 0, cantidad);

    delete[] datos;
    cout << "Valor eliminado y arbol reajustado." << endl;
}

int obtenerAltura(Nodo* raiz) {
    if (raiz == nullptr) {
        return 0;
    }
    int alturaIzq = obtenerAltura(raiz->izquierda);
    int alturaDer = obtenerAltura(raiz->derecha);
    if (alturaIzq > alturaDer) {
        return alturaIzq + 1;
    } else {
        return alturaDer + 1;
    }
}

void mostrarNivel(Nodo* raiz, int nivel) {
    if (raiz == nullptr) {
        return;
    }
    if (nivel == 1) {
        cout << raiz->valor << " ";
    } else if (nivel > 1) {
        mostrarNivel(raiz->izquierda, nivel - 1);
        mostrarNivel(raiz->derecha, nivel - 1);
    }
}

void mostrarPorNiveles(Nodo* raiz) {
    if (raiz == nullptr) {
        cout << "El arbol esta vacio." << endl;
        return;
    }
    int altura = obtenerAltura(raiz);
    for (int i = 1; i <= altura; i++) {
        cout << "Nivel " << i - 1 << ": ";
        mostrarNivel(raiz, i);
        cout << endl;
    }
}

void buscarRamaMenor(Nodo* actual, int* caminoActual, int profundidad, int sumaActual, int* mejorCamino, int& tamanoMejor, int& sumaMinima, bool& hayCamino) {
    if (actual == nullptr) {
        return;
    }

    caminoActual[profundidad] = actual->valor;
    sumaActual = sumaActual + actual->valor;

    if (actual->izquierda == nullptr && actual->derecha == nullptr) {
        if (!hayCamino || sumaActual < sumaMinima) {
            hayCamino = true;
            sumaMinima = sumaActual;
            tamanoMejor = profundidad + 1;
            for (int i = 0; i < tamanoMejor; i++) {
                mejorCamino[i] = caminoActual[i];
            }
        }
    } else {
        buscarRamaMenor(actual->izquierda, caminoActual, profundidad + 1, sumaActual, mejorCamino, tamanoMejor, sumaMinima, hayCamino);
        buscarRamaMenor(actual->derecha, caminoActual, profundidad + 1, sumaActual, mejorCamino, tamanoMejor, sumaMinima, hayCamino);
    }
}

void procesarRamaMenor(Nodo* raiz, Nodo*& raizBalanceada) {
    if (raiz == nullptr) {
        cout << "El arbol esta vacio." << endl;
        return;
    }

    int altura = obtenerAltura(raiz);
    int* caminoActual = new int[altura];
    int* mejorCamino = new int[altura];
    int tamanoMejor = 0;
    int sumaMinima = 0;
    bool hayCamino = false;

    buscarRamaMenor(raiz, caminoActual, 0, 0, mejorCamino, tamanoMejor, sumaMinima, hayCamino);

    cout << "\nRama con menor suma: ";
    for (int i = 0; i < tamanoMejor; i++) {
        cout << mejorCamino[i];
        if (i < tamanoMejor - 1) {
            cout << " -> ";
        }
    }
    cout << endl;
    cout << "Suma total: " << sumaMinima << endl;

    ordenarAscendente(mejorCamino, tamanoMejor);
    liberarArbol(raizBalanceada);
    raizBalanceada = construirBalanceado(mejorCamino, 0, tamanoMejor - 1);

    cout << "\nArbol binario normal balanceado:" << endl;
    mostrarPorNiveles(raizBalanceada);

    delete[] caminoActual;
    delete[] mejorCamino;
}

int main() {
    Nodo* raiz = nullptr;
    Nodo* raizBalanceada = nullptr;
    int opcion = 0;
    int numero = 0;

    do {
        cout << "\n1. Agregar valor" << endl;
        cout << "2. Eliminar valor" << endl;
        cout << "3. Mostrar arbol por niveles" << endl;
        cout << "4. Calcular rama menor y crear arbol balanceado" << endl;
        cout << "5. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            cout << "Ingrese el valor: ";
            cin >> numero;
            agregarValor(raiz, numero);
        } else if (opcion == 2) {
            cout << "Ingrese el valor a eliminar: ";
            cin >> numero;
            eliminarValor(raiz, numero);
        } else if (opcion == 3) {
            mostrarPorNiveles(raiz);
        } else if (opcion == 4) {
            procesarRamaMenor(raiz, raizBalanceada);
        }
    } while (opcion != 5);

    liberarArbol(raiz);
    liberarArbol(raizBalanceada);
    return 0;
}
