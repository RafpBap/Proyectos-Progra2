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

int main() {
    Nodo* raiz = nullptr;
    int opcion = 0;
    int numero = 0;

    do {
        cout << "\n1. Agregar valor" << endl;
        cout << "2. Eliminar valor" << endl;
        cout << "3. Mostrar arbol por niveles" << endl;
        cout << "4. Salir" << endl;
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
        }
    } while (opcion != 4);

    liberarArbol(raiz);
    return 0;
}
