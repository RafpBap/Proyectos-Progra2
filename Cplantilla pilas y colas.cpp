#include <iostream>
#include <vector>
#include <stdexcept>

template <typename T>
class Pila {
private:
    std::vector<T> elementos;
public:
    void apilar(const T& valor) { elementos.push_back(valor); }
    T desapilar() {
        if (estaVacia()) throw std::underflow_error("La pila esta vacia.");
        T valor = elementos.back();
        elementos.pop_back();
        return valor;
    }
    T cima() const {
        if (estaVacia()) throw std::underflow_error("La pila esta vacia.");
        return elementos.back();
    }
    bool estaVacia() const { return elementos.empty(); }
    size_t tamano() const { return elementos.size(); }
};

template <typename T>
class Cola {
private:
    std::vector<T> elementos;
public:
    void encolar(const T& valor) { elementos.push_back(valor); }
    T desencolar() {
        if (estaVacia()) throw std::underflow_error("La cola esta vacia.");
        T valor = elementos.front();
        elementos.erase(elementos.begin());
        return valor;
    }
    T frente() const {
        if (estaVacia()) throw std::underflow_error("La cola esta vacia.");
        return elementos.front();
    }
    bool estaVacia() const { return elementos.empty(); }
    size_t tamano() const { return elementos.size(); }
};

int main() {
    Pila<int> miPila;
    Cola<int> miCola;
    int cantidad, valor;

    std::cout << "Cuantos elementos deseas ingresar en la pila?: ";
    std::cin >> cantidad;

    std::cout << "\n--- Ingresando valores en la Pila ---\n";
    for (int i = 0; i < cantidad; ++i) {
        std::cout << "Elemento " << (i + 1) << ": ";
        std::cin >> valor;
        miPila.apilar(valor);
    }

    std::cout << "\n--- Transfiriendo elementos de la Pila a la Cola ---\n";
    while (!miPila.estaVacia()) {
        int elem = miPila.desapilar();
        miCola.encolar(elem);
        std::cout << "Se desapilo " << elem << " y se encolo.\n";
    }

    std::cout << "\n--- Contenido extraido de la Cola (Orden FIFO) ---\n";
    while (!miCola.estaVacia()) {
        std::cout << miCola.desencolar() << " ";
    }
    std::cout << std::endl;

    return 0;
}
