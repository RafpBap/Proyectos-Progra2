#include <iostream>

using namespace std;

// Función propia para calcular el máximo
int obtenerMaximo(int a, int b) {
    return (a > b) ? a : b;
}

// Estructura del Nodo del Árbol AVL
struct Node {
    int key;
    Node* left;
    Node* right;
    int height;
};

// Función auxiliar para obtener la altura de un nodo
int height(Node* N) {
    if (N == NULL)
        return 0;
    return N->height;
}

// Calcular el factor de equilibrio de un nodo
int getBalanceFactor(Node* N) {
    if (N == NULL)
        return 0;
    return height(N->left) - height(N->right);
}

// Rotación simple a la derecha
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    // Realizar rotación
    x->right = y;
    y->left = T2;

    // Actualizar alturas usando nuestra función propia
    y->height = obtenerMaximo(height(y->left), height(y->right)) + 1;
    x->height = obtenerMaximo(height(x->left), height(x->right)) + 1;

    return x;
}

// Rotación simple a la izquierda
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    // Realizar rotación
    y->left = x;
    x->right = T2;

    // Actualizar alturas
    x->height = obtenerMaximo(height(x->left), height(x->right)) + 1;
    y->height = obtenerMaximo(height(y->left), height(y->right)) + 1;

    return y;
}

// Inserción de un nodo
Node* insert(Node* node, int key) {
    // 1. Inserción normal de un Árbol Binario de Búsqueda
    if (node == NULL) {
        Node* newNode = new Node();
        newNode->key = key;
        newNode->left = NULL;
        newNode->right = NULL;
        newNode->height = 1; // Nuevo nodo es hoja (altura 1)
        return newNode;
    }

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else { // No se permiten claves duplicadas
        return node;
    }

    // 2. Actualizar la altura del nodo actual
    node->height = 1 + obtenerMaximo(height(node->left), height(node->right));

    // 3. Obtener el factor de equilibrio
    int balance = getBalanceFactor(node);

    // 4. Casos de desbalanceo y rotaciones
    // Caso Izquierda-Izquierda
    if (balance > 1 && key < node->left->key)
        return rightRotate(node);

    // Caso Derecha-Derecha
    if (balance < -1 && key > node->right->key)
        return leftRotate(node);

    // Caso Izquierda-Derecha
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Caso Derecha-Izquierda
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// Encontrar el nodo con el valor mínimo
Node* minValueNode(Node* node) {
    Node* current = node;
    while (current->left != NULL)
        current = current->left;
    return current;
}

// Borrado de un nodo
Node* deleteNode(Node* root, int key) {
    if (root == NULL) {
        cout << "El valor " << key << " no se encuentra en el arbol.\n";
        return root;
    }

    if (key < root->key)
        root->left = deleteNode(root->left, key);
    else if (key > root->key)
        root->right = deleteNode(root->right, key);
    else {
        // Nodo con un solo hijo o sin hijos
        if ((root->left == NULL) || (root->right == NULL)) {
            Node* temp = root->left ? root->left : root->right;

            if (temp == NULL) { // Sin hijos
                temp = root;
                root = NULL;
            } else // Un hijo
                *root = *temp; 
            delete temp;
            cout << "Nodo " << key << " eliminado exitosamente.\n";
        } else {
            // Nodo con dos hijos: Sucesor in-order
            Node* temp = minValueNode(root->right);
            root->key = temp->key;
            root->right = deleteNode(root->right, temp->key);
            cout << "Nodo " << key << " eliminado exitosamente (reemplazado).\n";
        }
    }

    if (root == NULL)
        return root;

    // 2. Actualizar altura
    root->height = 1 + obtenerMaximo(height(root->left), height(root->right));

    // 3. Obtener factor de equilibrio
    int balance = getBalanceFactor(root);

    // 4. Rebalancear si es necesario
    // Izquierda-Izquierda
    if (balance > 1 && getBalanceFactor(root->left) >= 0)
        return rightRotate(root);

    // Izquierda-Derecha
    if (balance > 1 && getBalanceFactor(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // Derecha-Derecha
    if (balance < -1 && getBalanceFactor(root->right) <= 0)
        return leftRotate(root);

    // Derecha-Izquierda
    if (balance < -1 && getBalanceFactor(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Imprimir en orden
void printTree(Node* root) {
    if (root != NULL) {
        printTree(root->left);
        cout << "-> Nodo: " << root->key << " | Altura: " << root->height 
             << " | Factor de Equilibrio: " << getBalanceFactor(root) << endl;
        printTree(root->right);
    }
}

int main() {
    Node* root = NULL;
    int opcion, valor;

    do {
        cout << "\n=======================================\n";
        cout << "         MENU INTERACTIVO AVL          \n";
        cout << "=======================================\n";
        cout << "1. Insertar un valor personalizado\n";
        cout << "2. Borrar un valor\n";
        cout << "3. Mostrar arbol actual (In-Order)\n";
        cout << "4. Vaciar/Reiniciar el arbol\n";
        cout << "5. Cargar arbol de prueba ({10, 20, 30, 40, 50, 25})\n";
        cout << "6. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cout << "Ingrese el numero que desea insertar: ";
                cin >> valor;
                root = insert(root, valor);
                cout << "Valor " << valor << " procesado.\n";
                break;
                
            case 2:
                cout << "Ingrese el numero que desea borrar: ";
                cin >> valor;
                root = deleteNode(root, valor);
                break;
                
            case 3:
                cout << "\n--- ESTADO ACTUAL DEL ARBOL ---\n";
                if (root == NULL) {
                    cout << "(El arbol esta vacio)\n";
                } else {
                    printTree(root);
                }
                cout << "-------------------------------\n";
                break;
                
            case 4:
                root = NULL; // Al ser punteros simples, en un programa educativo basta con reiniciar la raiz
                cout << "El arbol ha sido vaciado.\n";
                break;

            case 5: {
                int keys[] = {10, 20, 30, 40, 50, 25};
                int totalKeys = sizeof(keys) / sizeof(keys[0]);
                for (int i = 0; i < totalKeys; i++) {
                    root = insert(root, keys[i]);
                }
                cout << "¡Arbol de prueba cargado con exito! (Valores: 10, 20, 30, 40, 50, 25)\n";
                break;
            }
                
            case 6:
                cout << "Saliendo del programa...\n";
                break;
                
            default:
                cout << "Opcion no valida. Intente de nuevo.\n";
        }
    } while (opcion != 6);

    return 0;
}
