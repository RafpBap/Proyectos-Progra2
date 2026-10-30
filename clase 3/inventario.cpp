/*
 * EJERCICIO CLASE 3 - ARCHIVOS BINARIOS Y SISTEMAS COMPLETOS
 * ==========================================================
 * 
 * IMPLEMENTACIÓN COMPLETA
 */

#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
using namespace std;

// Estructura Producto
struct Producto {
    int codigo;
    char nombre[50];
    float precio;
    int stock;
    int stock_minimo;
};

// Prototipo necesario para validaciones previas
int buscarProducto(Producto* inventario, int cantidad, int codigo);

// Función para agregar producto
void agregarProducto(Producto* inventario, int& cantidad, int maxProductos) {
    if (cantidad >= maxProductos) {
        cout << "Error: El inventario está lleno." << endl;
        return;
    }

    Producto p;
    cout << "\n--- Agregar Nuevo Producto ---" << endl;
    
    cout << "Ingrese código (entero positivo): ";
    cin >> p.codigo;
    if (p.codigo <= 0) {
        cout << "Error: El código debe ser mayor a 0." << endl;
        return;
    }

    if (buscarProducto(inventario, cantidad, p.codigo) != -1) {
        cout << "Error: Ya existe un producto con ese código." << endl;
        return;
    }

    cout << "Ingrese nombre del producto: ";
    cin.ignore();
    cin.getline(p.nombre, 50);
    if (strlen(p.nombre) == 0) {
        cout << "Error: El nombre no puede estar vacío." << endl;
        return;
    }

    cout << "Ingrese precio unitario (> 0): ";
    cin >> p.precio;
    if (p.precio <= 0) {
        cout << "Error: El precio debe ser mayor a 0." << endl;
        return;
    }

    cout << "Ingrese stock actual (>= 0): ";
    cin >> p.stock;
    if (p.stock < 0) {
        cout << "Error: El stock no puede ser negativo." << endl;
        return;
    }

    cout << "Ingrese stock mínimo (>= 0): ";
    cin >> p.stock_minimo;
    if (p.stock_minimo < 0) {
        cout << "Error: El stock mínimo no puede ser negativo." << endl;
        return;
    }

    inventario[cantidad] = p;
    cantidad++;
    cout << "¡Producto agregado exitosamente!" << endl;
}

// Función para mostrar productos
void mostrarProductos(Producto* inventario, int cantidad) {
    if (cantidad == 0) {
        cout << "\nEl inventario está vacío." << endl;
        return;
    }

    cout << "\n================================ LISTA DE PRODUCTOS ================================" << endl;
    cout << left << setw(10) << "Código" << setw(25) << "Nombre" << setw(12) << "Precio" << setw(10) << "Stock" << setw(15) << "Stock Mínimo" << endl;
    cout << "----------------------------------------------------------------------------------" << endl;
    
    for (int i = 0; i < cantidad; i++) {
        cout << left << setw(10) << inventario[i].codigo
             << setw(25) << inventario[i].nombre
             << setw(12) << fixed << setprecision(2) << inventario[i].precio
             << setw(10) << inventario[i].stock
             << setw(15) << inventario[i].stock_minimo << endl;
    }
    cout << "==================================================================================" << endl;
}

// Función de búsqueda por código
int buscarProducto(Producto* inventario, int cantidad, int codigo) {
    for (int i = 0; i < cantidad; i++) {
        if (inventario[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

// Función para modificar stock
void modificarStock(Producto* inventario, int cantidad) {
    if (cantidad == 0) {
        cout << "\nEl inventario está vacío." << endl;
        return;
    }

    int codigo;
    cout << "\nIngrese el código del producto a modificar: ";
    cin >> codigo;

    int index = buscarProducto(inventario, cantidad, codigo);
    if (index == -1) {
        cout << "Error: Producto no encontrado." << endl;
        return;
    }

    cout << "Producto encontrado: " << inventario[index].nombre << " (Stock actual: " << inventario[index].stock << ")" << endl;
    int nuevoStock;
    cout << "Ingrese el nuevo stock (>= 0): ";
    cin >> nuevoStock;

    if (nuevoStock < 0) {
        cout << "Error: El stock no puede ser negativo." << endl;
        return;
    }

    inventario[index].stock = nuevoStock;
    cout << "¡Stock modificado exitosamente!" << endl;
}

// Función para guardar en archivo binario
void guardarInventario(Producto* inventario, int cantidad, const string& nombreArchivo) {
    ofstream archivo(nombreArchivo, ios::binary);
    if (!archivo) {
        cout << "Error: No se pudo abrir el archivo para escritura." << endl;
        return;
    }

    // Escribir cantidad de productos
    archivo.write(reinterpret_cast<char*>(&cantidad), sizeof(cantidad));

    // Escribir array de productos si hay elementos
    if (cantidad > 0) {
        archivo.write(reinterpret_cast<char*>(inventario), cantidad * sizeof(Producto));
    }

    archivo.close();
    cout << "Inventario guardado exitosamente en '" << nombreArchivo << "'." << endl;
}

// Función para cargar desde archivo binario
int cargarInventario(Producto* inventario, const string& nombreArchivo, int maxProductos) {
    ifstream archivo(nombreArchivo, ios::binary);
    if (!archivo) {
        // El archivo no existe aún (primera ejecución), se retorna 0 productos
        return 0;
    }

    int cantidad = 0;
    archivo.read(reinterpret_cast<char*>(&cantidad), sizeof(cantidad));

    if (cantidad > 0) {
        if (cantidad > maxProductos) {
            cout << "Advertencia: El archivo excede el tamaño máximo. Se cargarán solo los primeros " << maxProductos << "." << endl;
            cantidad = maxProductos;
        }
        archivo.read(reinterpret_cast<char*>(inventario), cantidad * sizeof(Producto));
    }

    archivo.close();
    cout << "Inventario cargado exitosamente (" << cantidad << " productos)." << endl;
    return cantidad;
}

// Función para reporte de stock bajo y estadísticas
void reporteStockBajo(Producto* inventario, int cantidad) {
    if (cantidad == 0) {
        cout << "\nEl inventario está vacío." << endl;
        return;
    }

    cout << "\n============================== REPORTE DE STOCK BAJO ==============================" << endl;
    cout << left << setw(10) << "Código" << setw(25) << "Nombre" << setw(10) << "Stock" << setw(15) << "Stock Mínimo" << endl;
    cout << "----------------------------------------------------------------------------------" << endl;

    int contadorStockBajo = 0;
    float valorTotalInventario = 0;

    for (int i = 0; i < cantidad; i++) {
        valorTotalInventario += inventario[i].precio * inventario[i].stock;
        if (inventario[i].stock <= inventario[i].stock_minimo) {
            cout << left << setw(10) << inventario[i].codigo
                 << setw(25) << inventario[i].nombre
                 << setw(10) << inventario[i].stock
                 << setw(15) << inventario[i].stock_minimo << endl;
            contadorStockBajo++;
        }
    }
    cout << "==================================================================================" << endl;
    cout << "Total de productos con stock bajo o crítico: " << contadorStockBajo << endl;
    cout << "Valor total del inventario: $" << fixed << setprecision(2) << valorTotalInventario << endl;
}

// Función del menú principal
void mostrarMenu() {
    cout << "\n--- MENÚ PRINCIPAL ---" << endl;
    cout << "1. Agregar producto" << endl;
    cout << "2. Mostrar todos los productos" << endl;
    cout << "3. Buscar un producto por código" << endl;
    cout << "4. Modificar el stock de un producto" << endl;
    cout << "5. Guardar el inventario en archivo binario" << endl;
    cout << "6. Cargar el inventario desde archivo binario" << endl;
    cout << "7. Generar reporte de productos con stock bajo" << endl;
    cout << "8. Salir" << endl;
    cout << "Seleccione una opción: ";
}

int main() {
    const int MAX_PRODUCTOS = 100;
    Producto* inventario = new Producto[MAX_PRODUCTOS];
    int cantidad = 0;
    string nombreArchivo = "inventario.bin";
    int opcion;
    
    cout << "=== SISTEMA DE GESTIÓN DE INVENTARIO ===" << endl;
    
    // Cargar datos automáticamente al iniciar si el archivo existe
    cantidad = cargarInventario(inventario, nombreArchivo, MAX_PRODUCTOS);
    
    do {
        mostrarMenu();
        if (!(cin >> opcion)) {
            cout << "Entrada inválida. Saliendo..." << endl;
            break;
        }
        
        switch (opcion) {
            case 1:
                agregarProducto(inventario, cantidad, MAX_PRODUCTOS);
                break;
            case 2:
                mostrarProductos(inventario, cantidad);
                break;
            case 3: {
                int codigoBusqueda;
                cout << "\nIngrese el código del producto a buscar: ";
                cin >> codigoBusqueda;
                int idx = buscarProducto(inventario, cantidad, codigoBusqueda);
                if (idx != -1) {
                    cout << "\n¡Producto encontrado!" << endl;
                    cout << "Código: " << inventario[idx].codigo << endl;
                    cout << "Nombre: " << inventario[idx].nombre << endl;
                    cout << "Precio: $" << fixed << setprecision(2) << inventario[idx].precio << endl;
                    cout << "Stock: " << inventario[idx].stock << endl;
                    cout << "Stock Mínimo: " << inventario[idx].stock_minimo << endl;
                } else {
                    cout << "Error: Producto con código " << codigoBusqueda << " no encontrado." << endl;
                }
                break;
            }
            case 4:
                modificarStock(inventario, cantidad);
                break;
            case 5:
                guardarInventario(inventario, cantidad, nombreArchivo);
                break;
            case 6:
                cantidad = cargarInventario(inventario, nombreArchivo, MAX_PRODUCTOS);
                break;
            case 7:
                reporteStockBajo(inventario, cantidad);
                break;
            case 8:
                cout << "Guardando inventario y saliendo del sistema..." << endl;
                guardarInventario(inventario, cantidad, nombreArchivo);
                break;
            default:
                cout << "Opción inválida. Intente de nuevo." << endl;
        }
    } while (opcion != 8);
    
    // Liberar memoria dinámica
    delete[] inventario;
    return 0;
}