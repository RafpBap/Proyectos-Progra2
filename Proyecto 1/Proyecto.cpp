#include <cctype>
#include <climits>
#include <clocale>
#include <cmath>
#include <cstring>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <new>
#include <sstream>
#include <string>
#include <utility>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

void copiarTexto(char* destino, size_t capacidad, const char* origen);

class Taller {
private:
    char nombre[100];
    char rif[20];
    char direccion[200];
    char telefono[20];

public:
    Taller() {
        nombre[0] = '\0';
        rif[0] = '\0';
        direccion[0] = '\0';
        telefono[0] = '\0';
    }

    const char* getNombre() const { return nombre; }
    const char* getRif() const { return rif; }
    const char* getDireccion() const { return direccion; }
    const char* getTelefono() const { return telefono; }
    void setNombre(const char* valor) { copiarTexto(nombre, sizeof(nombre), valor); }
    void setRif(const char* valor) { copiarTexto(rif, sizeof(rif), valor); }
    void setDireccion(const char* valor) { copiarTexto(direccion, sizeof(direccion), valor); }
    void setTelefono(const char* valor) { copiarTexto(telefono, sizeof(telefono), valor); }
};

class Registro {
protected:
    int id;

public:
    Registro() : id(0) {}
    int getId() const { return id; }
    void setId(int valor) { id = valor; }
};

class Vehiculo : public Registro {
private:
    int anio;
    int kilometraje;

    char placa[10];
    char marca[50];
    char modelo[50];


    char nombrePropietario[100];
    char cedulaPropietario[20];
    char telefonoPropietario[20];
    char fechaRegistro[11];

public:

    Vehiculo() : Registro() {
        placa[0] = '\0';
        marca[0] = '\0';
        modelo[0] = '\0';
        anio = 0;
        kilometraje = 0;
        nombrePropietario[0] = '\0';
        cedulaPropietario[0] = '\0';
        telefonoPropietario[0] = '\0';
        fechaRegistro[0] = '\0';
    }

    const char* getPlaca() const {
        return this->placa;
    }

    const char* getMarca() const {
        return this->marca;
    }

    const char* getModelo() const {
        return this->modelo;
    }

    int getAnio() const {
        return this->anio;
    }

    int getKilometraje() const {
        return this->kilometraje;
    }

    const char* getNombrePropietario() const {
        return this->nombrePropietario;
    }

    const char* getCedulaPropietario() const {
        return this->cedulaPropietario;
    }

    const char* getTelefonoPropietario() const {
        return this->telefonoPropietario;
    }

    const char* getFechaRegistro() const {
        return this->fechaRegistro;
    }

    void setPlaca(const char* valor) { copiarTexto(placa, sizeof(placa), valor); }
    void setMarca(const char* valor) { copiarTexto(marca, sizeof(marca), valor); }
    void setModelo(const char* valor) { copiarTexto(modelo, sizeof(modelo), valor); }
    void setAnio(int valor) { anio = valor; }
    void setKilometraje(int valor) { kilometraje = valor; }
    void setNombrePropietario(const char* valor) {
        copiarTexto(nombrePropietario, sizeof(nombrePropietario), valor);
    }
    void setCedulaPropietario(const char* valor) {
        copiarTexto(cedulaPropietario, sizeof(cedulaPropietario), valor);
    }
    void setTelefonoPropietario(const char* valor) {
        copiarTexto(telefonoPropietario, sizeof(telefonoPropietario), valor);
    }
    void setFechaRegistro(const char* valor) {
        copiarTexto(fechaRegistro, sizeof(fechaRegistro), valor);
    }
};

class Mecanico : public Registro {
private:
    char nombre[100];
    char cedula[20];
    char especialidad[20];
    char fechaIngreso[11];

public:
    Mecanico() : Registro() {
        nombre[0] = '\0';
        cedula[0] = '\0';
        especialidad[0] = '\0';
        fechaIngreso[0] = '\0';
    }

    const char* getNombre() const { return nombre; }
    const char* getCedula() const { return cedula; }
    const char* getEspecialidad() const { return especialidad; }
    const char* getFechaIngreso() const { return fechaIngreso; }
    void setNombre(const char* valor) { copiarTexto(nombre, sizeof(nombre), valor); }
    void setCedula(const char* valor) { copiarTexto(cedula, sizeof(cedula), valor); }
    void setEspecialidad(const char* valor) {
        copiarTexto(especialidad, sizeof(especialidad), valor);
    }
    void setFechaIngreso(const char* valor) {
        copiarTexto(fechaIngreso, sizeof(fechaIngreso), valor);
    }
};

class Repuesto : public Registro {
private:
    char codigo[20];
    char nombre[100];
    char marca[50];
    float precio;
    int stock;
    int stockMinimo;
    char fechaRegistro[11];

public:
    Repuesto() : Registro() {
        codigo[0] = '\0';
        nombre[0] = '\0';
        marca[0] = '\0';
        precio = 0.0f;
        stock = 0;
        stockMinimo = 0;
        fechaRegistro[0] = '\0';
    }

    const char* getCodigo() const { return codigo; }
    const char* getNombre() const { return nombre; }
    const char* getMarca() const { return marca; }
    float getPrecio() const { return precio; }
    int getStock() const { return stock; }
    int getStockMinimo() const { return stockMinimo; }
    const char* getFechaRegistro() const { return fechaRegistro; }
    void setCodigo(const char* valor) { copiarTexto(codigo, sizeof(codigo), valor); }
    void setNombre(const char* valor) { copiarTexto(nombre, sizeof(nombre), valor); }
    void setMarca(const char* valor) { copiarTexto(marca, sizeof(marca), valor); }
    void setPrecio(float valor) { precio = valor; }
    void setStock(int valor) { stock = valor; }
    void setStockMinimo(int valor) { stockMinimo = valor; }
    void setFechaRegistro(const char* valor) {
        copiarTexto(fechaRegistro, sizeof(fechaRegistro), valor);
    }
};

class DetalleOrden {
private:
    int idRepuesto;
    int cantidad;
    float precioUnitario;

public:
    DetalleOrden() {
        idRepuesto = 0;
        cantidad = 0;
        precioUnitario = 0.0f;
    }
    DetalleOrden(int id, int cantidad, float precio)
        : idRepuesto(id), cantidad(cantidad), precioUnitario(precio) {}

    int getIdRepuesto() const { return idRepuesto; }
    int getCantidad() const { return cantidad; }
    float getPrecioUnitario() const { return precioUnitario; }
    void setIdRepuesto(int valor) { idRepuesto = valor; }
    void setCantidad(int valor) { cantidad = valor; }
    void setPrecioUnitario(float valor) { precioUnitario = valor; }
};

class OrdenServicio : public Registro {
private:
    int idVehiculo;
    int idMecanico;
    char fechaApertura[11];
    char fechaCierre[11];
    char estado[12];
    char descripcionFalla[200];
    int kilometrajeIngreso;
    float manoObra;
    DetalleOrden* detalles;
    int numDetalles;
    int capacidadDetalles;

public:
    OrdenServicio() : Registro() {
        idVehiculo = 0;
        idMecanico = 0;
        fechaApertura[0] = '\0';
        fechaCierre[0] = '\0';
        estado[0] = '\0';
        descripcionFalla[0] = '\0';
        kilometrajeIngreso = 0;
        manoObra = 0.0f;
        detalles = nullptr;
        numDetalles = 0;
        capacidadDetalles = 0;
    }

    int getIdVehiculo() const { return idVehiculo; }
    int getIdMecanico() const { return idMecanico; }
    const char* getFechaApertura() const { return fechaApertura; }
    const char* getFechaCierre() const { return fechaCierre; }
    const char* getEstado() const { return estado; }
    const char* getDescripcionFalla() const { return descripcionFalla; }
    int getKilometrajeIngreso() const { return kilometrajeIngreso; }
    float getManoObra() const { return manoObra; }
    DetalleOrden* getDetalles() { return detalles; }
    const DetalleOrden* getDetalles() const { return detalles; }
    int getNumDetalles() const { return numDetalles; }
    int getCapacidadDetalles() const { return capacidadDetalles; }
    static size_t capacidadMaximaDescripcion() {
        return sizeof(OrdenServicio().descripcionFalla);
    }

    void setIdVehiculo(int valor) { idVehiculo = valor; }
    void setIdMecanico(int valor) { idMecanico = valor; }
    void setFechaApertura(const char* valor) {
        copiarTexto(fechaApertura, sizeof(fechaApertura), valor);
    }
    void setFechaCierre(const char* valor) {
        copiarTexto(fechaCierre, sizeof(fechaCierre), valor);
    }
    void setEstado(const char* valor) { copiarTexto(estado, sizeof(estado), valor); }
    void setDescripcionFalla(const char* valor) {
        copiarTexto(descripcionFalla, sizeof(descripcionFalla), valor);
    }
    void setKilometrajeIngreso(int valor) { kilometrajeIngreso = valor; }
    void setManoObra(float valor) { manoObra = valor; }
    void setDetalles(DetalleOrden* valor) { detalles = valor; }
    void setNumDetalles(int valor) { numDetalles = valor; }
    void setCapacidadDetalles(int valor) { capacidadDetalles = valor; }
};

struct SistemaTaller {
    Taller taller;
    Vehiculo* vehiculos;
    int numVehiculos;
    int capacidadVehiculos;
    Mecanico* mecanicos;
    int numMecanicos;
    int capacidadMecanicos;
    Repuesto* repuestos;
    int numRepuestos;
    int capacidadRepuestos;
    OrdenServicio* ordenes;
    int numOrdenes;
    int capacidadOrdenes;
    int siguienteIdVehiculo;
    int siguienteIdMecanico;
    int siguienteIdRepuesto;
    int siguienteIdOrden;

    public:
    SistemaTaller() {
        vehiculos = nullptr;
        numVehiculos = 0;
        capacidadVehiculos = 0;
        mecanicos = nullptr;
        numMecanicos = 0;
        capacidadMecanicos = 0;
        repuestos = nullptr;
        numRepuestos = 0;
        capacidadRepuestos = 0;
        ordenes = nullptr;
        numOrdenes = 0;
        capacidadOrdenes = 0;
        siguienteIdVehiculo = 1;
        siguienteIdMecanico = 1;
        siguienteIdRepuesto = 1;
        siguienteIdOrden = 1;
    }
};

enum Resultado {
    EXITO,
    NO_EXISTE,
    DATO_INVALIDO,
    DUPLICADO,
    TIENE_REFERENCIAS,
    LIMITE_ALCANZADO,
    STOCK_INSUFICIENTE,
    ESTADO_INVALIDO,
    ORDEN_VACIA,
    SIN_MEMORIA,
    DESBORDAMIENTO
};

// Utilidades internas: ninguna función de lógica usa cin o cout.
void copiarTexto(char* destino, size_t capacidad, const char* origen) {
    if (capacidad == 0) {
        return;
    }
    if (origen == nullptr) {
        destino[0] = '\0';
        return;
    }
    size_t i = 0;
    while (i + 1 < capacidad && origen[i] != '\0') {
        destino[i] = origen[i];
        ++i;
    }
    destino[i] = '\0';
}

string normalizarTexto(const char* texto) {
    string resultado = texto == nullptr ? "" : texto;
    const pair<const char*, const char*> sustituciones[] = {
        {"Á", "a"}, {"É", "e"}, {"Í", "i"}, {"Ó", "o"}, {"Ú", "u"},
        {"Ü", "u"}, {"Ñ", "n"}, {"á", "a"}, {"é", "e"}, {"í", "i"},
        {"ó", "o"}, {"ú", "u"}, {"ü", "u"}, {"ñ", "n"}
    };
    for (size_t i = 0; i < sizeof(sustituciones) / sizeof(sustituciones[0]); ++i) {
        size_t pos = 0;
        while ((pos = resultado.find(sustituciones[i].first, pos)) != string::npos) {
            resultado.replace(pos, string(sustituciones[i].first).size(),
                              sustituciones[i].second);
            ++pos;
        }
    }
    for (size_t i = 0; i < resultado.size(); ++i) {
        resultado[i] = static_cast<char>(
            tolower(static_cast<unsigned char>(resultado[i])));
    }
    return resultado;
}

string mayusculas(const char* texto) {
    string resultado = texto == nullptr ? "" : texto;
    for (size_t i = 0; i < resultado.size(); ++i) {
        resultado[i] = static_cast<char>(
            toupper(static_cast<unsigned char>(resultado[i])));
    }
    return resultado;
}

bool textoNoVacio(const char* texto) {
    return texto != nullptr && texto[0] != '\0';
}

bool placaValida(const char* placa) {
    if (placa == nullptr) {
        return false;
    }
    size_t longitud = 0;
    while (placa[longitud] != '\0') {
        if (!isalnum(static_cast<unsigned char>(placa[longitud]))) {
            return false;
        }
        ++longitud;
    }
    return longitud >= 6 && longitud <= 7;
}

bool cedulaValida(const char* cedula) {
    if (cedula == nullptr) {
        return false;
    }
    size_t inicio = 0;
    if ((cedula[0] == 'V' || cedula[0] == 'E' || cedula[0] == 'J') &&
        cedula[1] == '-') {
        inicio = 2;
    }
    if (cedula[inicio] == '\0') {
        return false;
    }
    for (size_t i = inicio; cedula[i] != '\0'; ++i) {
        if (!isdigit(static_cast<unsigned char>(cedula[i]))) {
            return false;
        }
    }
    return true;
}

bool especialidadValida(const char* especialidad) {
    if (especialidad == nullptr) {
        return false;
    }
    return strcmp(especialidad, "MOTOR") == 0 ||
           strcmp(especialidad, "FRENOS") == 0 ||
           strcmp(especialidad, "ELECTRICIDAD") == 0 ||
           strcmp(especialidad, "SUSPENSION") == 0 ||
           strcmp(especialidad, "GENERAL") == 0;
}

void fechaActual(char fecha[11]) {
    time_t ahora = time(nullptr);
    tm* local = localtime(&ahora);
    if (local == nullptr || strftime(fecha, 11, "%Y-%m-%d", local) == 0) {
        copiarTexto(fecha, 11, "1970-01-01");
    }
}

bool inicializarSistema(SistemaTaller* s, const Taller& taller) {
    if (s == nullptr) {
        return false;
    }
    s->taller = taller;
    s->vehiculos = nullptr;
    s->mecanicos = nullptr;
    s->repuestos = nullptr;
    s->ordenes = nullptr;
    s->numVehiculos = s->numMecanicos = s->numRepuestos = s->numOrdenes = 0;
    s->capacidadVehiculos = s->capacidadMecanicos = 0;
    s->capacidadRepuestos = s->capacidadOrdenes = 0;
    s->siguienteIdVehiculo = s->siguienteIdMecanico = 1;
    s->siguienteIdRepuesto = s->siguienteIdOrden = 1;

    s->vehiculos = new (nothrow) Vehiculo[4]();
    s->mecanicos = new (nothrow) Mecanico[4]();
    s->repuestos = new (nothrow) Repuesto[4]();
    s->ordenes = new (nothrow) OrdenServicio[4]();
    if (s->vehiculos == nullptr || s->mecanicos == nullptr ||
        s->repuestos == nullptr || s->ordenes == nullptr) {
        delete[] s->vehiculos;
        delete[] s->mecanicos;
        delete[] s->repuestos;
        delete[] s->ordenes;
        s->vehiculos = nullptr;
        s->mecanicos = nullptr;
        s->repuestos = nullptr;
        s->ordenes = nullptr;
        return false;
    }
    s->capacidadVehiculos = s->capacidadMecanicos = 4;
    s->capacidadRepuestos = s->capacidadOrdenes = 4;
    return true;
}

void liberarSistema(SistemaTaller* s) {
    if (s == nullptr) {
        return;
    }
    for (int i = 0; i < s->numOrdenes; ++i) {
        delete[] s->ordenes[i].getDetalles();
        s->ordenes[i].setDetalles(nullptr);
        s->ordenes[i].setNumDetalles(0);
        s->ordenes[i].setCapacidadDetalles(0);
    }
    delete[] s->vehiculos;
    delete[] s->mecanicos;
    delete[] s->repuestos;
    delete[] s->ordenes;
    s->vehiculos = nullptr;
    s->mecanicos = nullptr;
    s->repuestos = nullptr;
    s->ordenes = nullptr;
    s->numVehiculos = s->numMecanicos = s->numRepuestos = s->numOrdenes = 0;
    s->capacidadVehiculos = s->capacidadMecanicos = 0;
    s->capacidadRepuestos = s->capacidadOrdenes = 0;
}

bool ampliarVehiculos(SistemaTaller* s) {
    if (s->capacidadVehiculos > INT_MAX / 2) {
        return false;
    }
    int nuevaCapacidad = s->capacidadVehiculos * 2;
    Vehiculo* nuevos = new (nothrow) Vehiculo[nuevaCapacidad]();
    if (nuevos == nullptr) {
        return false;
    }
    for (int i = 0; i < s->numVehiculos; ++i) {
        nuevos[i] = s->vehiculos[i];
    }
    delete[] s->vehiculos;
    s->vehiculos = nuevos;
    s->capacidadVehiculos = nuevaCapacidad;
    return true;
}

bool ampliarMecanicos(SistemaTaller* s) {
    if (s->capacidadMecanicos > INT_MAX / 2) {
        return false;
    }
    int nuevaCapacidad = s->capacidadMecanicos * 2;
    Mecanico* nuevos = new (nothrow) Mecanico[nuevaCapacidad]();
    if (nuevos == nullptr) {
        return false;
    }
    for (int i = 0; i < s->numMecanicos; ++i) {
        nuevos[i] = s->mecanicos[i];
    }
    delete[] s->mecanicos;
    s->mecanicos = nuevos;
    s->capacidadMecanicos = nuevaCapacidad;
    return true;
}

bool ampliarRepuestos(SistemaTaller* s) {
    if (s->capacidadRepuestos > INT_MAX / 2) {
        return false;
    }
    int nuevaCapacidad = s->capacidadRepuestos * 2;
    Repuesto* nuevos = new (nothrow) Repuesto[nuevaCapacidad]();
    if (nuevos == nullptr) {
        return false;
    }
    for (int i = 0; i < s->numRepuestos; ++i) {
        nuevos[i] = s->repuestos[i];
    }
    delete[] s->repuestos;
    s->repuestos = nuevos;
    s->capacidadRepuestos = nuevaCapacidad;
    return true;
}

bool ampliarOrdenes(SistemaTaller* s) {
    if (s->capacidadOrdenes > INT_MAX / 2) {
        return false;
    }
    int nuevaCapacidad = s->capacidadOrdenes * 2;
    OrdenServicio* nuevos = new (nothrow) OrdenServicio[nuevaCapacidad]();
    if (nuevos == nullptr) {
        return false;
    }
    // La copia conserva la propiedad de cada arreglo de detalles en la orden.
    for (int i = 0; i < s->numOrdenes; ++i) {
        nuevos[i] = s->ordenes[i];
    }
    delete[] s->ordenes;
    s->ordenes = nuevos;
    s->capacidadOrdenes = nuevaCapacidad;
    return true;
}

bool ampliarDetalles(OrdenServicio* orden) {
    if (orden == nullptr || orden->getCapacidadDetalles() > INT_MAX / 2) {
        return false;
    }
    int nuevaCapacidad = orden->getCapacidadDetalles() * 2;
    DetalleOrden* nuevos = new (nothrow) DetalleOrden[nuevaCapacidad]();
    if (nuevos == nullptr) {
        return false;
    }
    for (int i = 0; i < orden->getNumDetalles(); ++i) {
        nuevos[i] = orden->getDetalles()[i];
    }
    delete[] orden->getDetalles();
    orden->setDetalles(nuevos);
    orden->setCapacidadDetalles(nuevaCapacidad);
    return true;
}

// ========================= LÓGICA: VEHÍCULOS =========================
Vehiculo* buscarVehiculoPorID(SistemaTaller* s, int id) {
    if (s == nullptr) {
        return nullptr;
    }
    for (int i = 0; i < s->numVehiculos; ++i) {
        if (s->vehiculos[i].getId() == id) {
            return &s->vehiculos[i];
        }
    }
    return nullptr;
}

Vehiculo* buscarVehiculoPorPlaca(SistemaTaller* s, const char* placa) {
    if (s == nullptr || placa == nullptr) {
        return nullptr;
    }
    for (int i = 0; i < s->numVehiculos; ++i) {
        if (strcmp(s->vehiculos[i].getPlaca(), placa) == 0) {
            return &s->vehiculos[i];
        }
    }
    return nullptr;
}

Vehiculo* agregarVehiculo(SistemaTaller* s, Vehiculo datos) {
    if (s == nullptr || !placaValida(datos.getPlaca()) ||
        !textoNoVacio(datos.getMarca()) || !textoNoVacio(datos.getModelo()) ||
        !textoNoVacio(datos.getNombrePropietario()) ||
        !cedulaValida(datos.getCedulaPropietario()) ||
        !textoNoVacio(datos.getTelefonoPropietario()) ||
        datos.getAnio() < 1950 || datos.getAnio() > 2027 ||
        datos.getKilometraje() < 0) {
        return nullptr;
    }
    if (buscarVehiculoPorPlaca(s, datos.getPlaca()) != nullptr) {
        return nullptr;
    }
    if (s->numVehiculos == s->capacidadVehiculos && !ampliarVehiculos(s)) {
        return nullptr;
    }
    datos.setId(s->siguienteIdVehiculo++);
    char fecha[11];
    fechaActual(fecha);
    datos.setFechaRegistro(fecha);
    s->vehiculos[s->numVehiculos] = datos;
    return &s->vehiculos[s->numVehiculos++];
}

Vehiculo** buscarVehiculosPorPropietario(SistemaTaller* s,
                                          const char* subcadena,
                                          int* cantidad) {
    if (cantidad == nullptr) {
        return nullptr;
    }
    *cantidad = 0;
    if (s == nullptr || subcadena == nullptr) {
        return nullptr;
    }
    string consulta = normalizarTexto(subcadena);
    for (int i = 0; i < s->numVehiculos; ++i) {
        if (normalizarTexto(s->vehiculos[i].getNombrePropietario()).find(consulta) !=
            string::npos) {
            ++(*cantidad);
        }
    }
    if (*cantidad == 0) {
        return nullptr;
    }
    Vehiculo** resultado = new (nothrow) Vehiculo*[*cantidad];
    if (resultado == nullptr) {
        return nullptr;
    }
    int posicion = 0;
    for (int i = 0; i < s->numVehiculos; ++i) {
        if (normalizarTexto(s->vehiculos[i].getNombrePropietario()).find(consulta) !=
            string::npos) {
            resultado[posicion++] = &s->vehiculos[i];
        }
    }
    return resultado;
}

Vehiculo** listarVehiculos(SistemaTaller* s, int* cantidad) {
    if (cantidad == nullptr) {
        return nullptr;
    }
    *cantidad = s == nullptr ? 0 : s->numVehiculos;
    if (*cantidad == 0) {
        return nullptr;
    }
    Vehiculo** resultado = new (nothrow) Vehiculo*[*cantidad];
    if (resultado == nullptr) {
        return nullptr;
    }
    for (int i = 0; i < *cantidad; ++i) {
        resultado[i] = &s->vehiculos[i];
    }
    return resultado;
}

bool actualizarVehiculo(SistemaTaller* s, int id, Vehiculo datos) {
    Vehiculo* vehiculo = buscarVehiculoPorID(s, id);
    if (vehiculo == nullptr || !textoNoVacio(datos.getMarca()) ||
        !textoNoVacio(datos.getModelo()) ||
        !textoNoVacio(datos.getNombrePropietario()) ||
        !cedulaValida(datos.getCedulaPropietario()) ||
        !textoNoVacio(datos.getTelefonoPropietario()) ||
        datos.getAnio() < 1950 || datos.getAnio() > 2027) {
        return false;
    }
    vehiculo->setMarca(datos.getMarca());
    vehiculo->setModelo(datos.getModelo());
    vehiculo->setAnio(datos.getAnio());
    vehiculo->setNombrePropietario(datos.getNombrePropietario());
    vehiculo->setCedulaPropietario(datos.getCedulaPropietario());
    vehiculo->setTelefonoPropietario(datos.getTelefonoPropietario());
    return true;
}

bool eliminarVehiculo(SistemaTaller* s, int id) {
    if (s == nullptr) {
        return false;
    }
    int posicion = -1;
    for (int i = 0; i < s->numVehiculos; ++i) {
        if (s->vehiculos[i].id == id) {
            posicion = i;
            break;
        }
    }
    if (posicion < 0) {
        return false;
    }
    for (int i = 0; i < s->numOrdenes; ++i) {
        if (s->ordenes[i].idVehiculo == id) {
            return false;
        }
    }
    for (int i = posicion; i + 1 < s->numVehiculos; ++i) {
        s->vehiculos[i] = s->vehiculos[i + 1];
    }
    s->vehiculos[--s->numVehiculos] = Vehiculo();
    return true;
}

// ========================= LÓGICA: MECÁNICOS =========================
Mecanico* buscarMecanicoPorID(SistemaTaller* s, int id) {
    if (s == nullptr) {
        return nullptr;
    }
    for (int i = 0; i < s->numMecanicos; ++i) {
        if (s->mecanicos[i].getId() == id) {
            return &s->mecanicos[i];
        }
    }
    return nullptr;
}

Mecanico* buscarMecanicoPorCedula(SistemaTaller* s, const char* cedula) {
    if (s == nullptr || cedula == nullptr) {
        return nullptr;
    }
    for (int i = 0; i < s->numMecanicos; ++i) {
        if (strcmp(s->mecanicos[i].getCedula(), cedula) == 0) {
            return &s->mecanicos[i];
        }
    }
    return nullptr;
}

Resultado agregarMecanico(SistemaTaller* s, Mecanico datos,
                          Mecanico** creado) {
    if (creado != nullptr) {
        *creado = nullptr;
    }
    if (s == nullptr || !textoNoVacio(datos.getNombre()) ||
        !cedulaValida(datos.getCedula()) ||
        !especialidadValida(datos.getEspecialidad())) {
        return DATO_INVALIDO;
    }
    if (buscarMecanicoPorCedula(s, datos.getCedula()) != nullptr) {
        return DUPLICADO;
    }
    if (s->numMecanicos == s->capacidadMecanicos && !ampliarMecanicos(s)) {
        return SIN_MEMORIA;
    }
    datos.setId(s->siguienteIdMecanico++);
    char fecha[11];
    fechaActual(fecha);
    datos.setFechaIngreso(fecha);
    s->mecanicos[s->numMecanicos] = datos;
    if (creado != nullptr) {
        *creado = &s->mecanicos[s->numMecanicos];
    }
    ++s->numMecanicos;
    return EXITO;
}

int contarOrdenesAbiertasMecanico(SistemaTaller* s, int idMecanico) {
    int cantidad = 0;
    if (s == nullptr) {
        return cantidad;
    }
    for (int i = 0; i < s->numOrdenes; ++i) {
        if (s->ordenes[i].getIdMecanico() == idMecanico &&
            strcmp(s->ordenes[i].getEstado(), "ABIERTA") == 0) {
            ++cantidad;
        }
    }
    return cantidad;
}

Mecanico** listarMecanicos(SistemaTaller* s, int* cantidad) {
    if (cantidad == nullptr) {
        return nullptr;
    }
    *cantidad = s == nullptr ? 0 : s->numMecanicos;
    if (*cantidad == 0) {
        return nullptr;
    }
    Mecanico** resultado = new (nothrow) Mecanico*[*cantidad];
        if (resultado == nullptr) {
            return nullptr;
    }
    for (int i = 0; i < *cantidad; ++i) {
        resultado[i] = &s->mecanicos[i];
    }
    return resultado;
}

// ========================= LÓGICA: REPUESTOS =========================
Repuesto* buscarRepuestoPorID(SistemaTaller* s, int id) {
    if (s == nullptr) {
        return nullptr;
    }
    for (int i = 0; i < s->numRepuestos; ++i) {
        if (s->repuestos[i].getId() == id) {
            return &s->repuestos[i];
        }
    }
    return nullptr;
}

Repuesto* buscarRepuestoPorCodigo(SistemaTaller* s, const char* codigo) {
    if (s == nullptr || codigo == nullptr) {
        return nullptr;
    }
    for (int i = 0; i < s->numRepuestos; ++i) {
        if (strcmp(s->repuestos[i].getCodigo(), codigo) == 0) {
            return &s->repuestos[i];
        }
    }
    return nullptr;
}

Repuesto** buscarRepuestosPorNombre(SistemaTaller* s, const char* subcadena,
                                    int* cantidad) {
    if (cantidad == nullptr) {
        return nullptr;
    }
    *cantidad = 0;
    if (s == nullptr || subcadena == nullptr) {
        return nullptr;
    }
    string consulta = normalizarTexto(subcadena);
    for (int i = 0; i < s->numRepuestos; ++i) {
        if (normalizarTexto(s->repuestos[i].getNombre()).find(consulta) !=
            string::npos) {
            ++(*cantidad);
        }
    }
    if (*cantidad == 0) {
        return nullptr;
    }
    Repuesto** resultado = new (nothrow) Repuesto*[*cantidad];
    if (resultado == nullptr) {
        return nullptr;
    }
    int posicion = 0;
    for (int i = 0; i < s->numRepuestos; ++i) {
        if (normalizarTexto(s->repuestos[i].getNombre()).find(consulta) !=
            string::npos) {
            resultado[posicion++] = &s->repuestos[i];
        }
    }
    return resultado;
}

Resultado agregarRepuesto(SistemaTaller* s, Repuesto datos,
                          Repuesto** creado) {
    if (creado != nullptr) {
        *creado = nullptr;
    }
    if (s == nullptr || !textoNoVacio(datos.getCodigo()) ||
        !textoNoVacio(datos.getNombre()) || !textoNoVacio(datos.getMarca()) ||
        !isfinite(datos.getPrecio()) || datos.getPrecio() <= 0 ||
        datos.getStock() < 0 || datos.getStockMinimo() < 0) {
        return DATO_INVALIDO;
    }
    if (buscarRepuestoPorCodigo(s, datos.getCodigo()) != nullptr) {
        return DUPLICADO;
    }
    if (s->numRepuestos == s->capacidadRepuestos && !ampliarRepuestos(s)) {
        return SIN_MEMORIA;
    }
    datos.setId(s->siguienteIdRepuesto++);
    char fecha[11];
    fechaActual(fecha);
    datos.setFechaRegistro(fecha);
    s->repuestos[s->numRepuestos] = datos;
    if (creado != nullptr) {
        *creado = &s->repuestos[s->numRepuestos];
    }
    ++s->numRepuestos;
    return EXITO;
}

Repuesto** listarRepuestos(SistemaTaller* s, int* cantidad) {
    if (cantidad == nullptr) {
        return nullptr;
    }
    *cantidad = s == nullptr ? 0 : s->numRepuestos;
    if (*cantidad == 0) {
        return nullptr;
    }
    Repuesto** resultado = new (nothrow) Repuesto*[*cantidad];
    if (resultado == nullptr) {
        return nullptr;
    }
    for (int i = 0; i < *cantidad; ++i) {
        resultado[i] = &s->repuestos[i];
    }
    return resultado;
}

Resultado registrarEntradaRepuesto(SistemaTaller* s, int id, int cantidad) {
    Repuesto* repuesto = buscarRepuestoPorID(s, id);
    if (repuesto == nullptr) {
        return NO_EXISTE;
    }
    if (cantidad <= 0) {
        return DATO_INVALIDO;
    }
    if (repuesto->getStock() > INT_MAX - cantidad) {
        return DESBORDAMIENTO;
    }
    repuesto->setStock(repuesto->getStock() + cantidad);
    return EXITO;
}

Resultado cambiarPrecioRepuesto(SistemaTaller* s, int id, float precio) {
    Repuesto* repuesto = buscarRepuestoPorID(s, id);
    if (repuesto == nullptr) {
        return NO_EXISTE;
    }
    if (!isfinite(precio) || precio <= 0) {
        return DATO_INVALIDO;
    }
    repuesto->setPrecio(precio);
    return EXITO;
}

Resultado eliminarRepuesto(SistemaTaller* s, int id) {
    if (s == nullptr) {
        return NO_EXISTE;
    }
    int posicion = -1;
    for (int i = 0; i < s->numRepuestos; ++i) {
        if (s->repuestos[i].getId() == id) {
            posicion = i;
            break;
        }
    }
    if (posicion < 0) {
        return NO_EXISTE;
    }
    for (int i = 0; i < s->numOrdenes; ++i) {
        for (int j = 0; j < s->ordenes[i].getNumDetalles(); ++j) {
            if (s->ordenes[i].getDetalles()[j].getIdRepuesto() == id) {
                return TIENE_REFERENCIAS;
            }
        }
    }
    for (int i = posicion; i + 1 < s->numRepuestos; ++i) {
        s->repuestos[i] = s->repuestos[i + 1];
    }
    s->repuestos[--s->numRepuestos] = Repuesto();
    return EXITO;
}

// ====================== LÓGICA: ÓRDENES DE SERVICIO ======================
OrdenServicio* buscarOrdenPorID(SistemaTaller* s, int id) {
    if (s == nullptr) {
        return nullptr;
    }
    for (int i = 0; i < s->numOrdenes; ++i) {
        if (s->ordenes[i].getId() == id) {
            return &s->ordenes[i];
        }
    }
    return nullptr;
}

OrdenServicio* buscarOrdenAbiertaPorVehiculo(SistemaTaller* s, int idVehiculo) {
    if (s == nullptr) {
        return nullptr;
    }
    for (int i = 0; i < s->numOrdenes; ++i) {
        if (s->ordenes[i].getIdVehiculo() == idVehiculo &&
            strcmp(s->ordenes[i].getEstado(), "ABIERTA") == 0) {
            return &s->ordenes[i];
        }
    }
    return nullptr;
}

Resultado abrirOrden(SistemaTaller* s, int idVehiculo, int idMecanico,
                     const char* falla, int kilometraje,
                     OrdenServicio** creada) {
    if (creada != nullptr) {
        *creada = nullptr;
    }
    if (s == nullptr || falla == nullptr || falla[0] == '\0' ||
        strlen(falla) >= OrdenServicio::capacidadMaximaDescripcion() ||
        kilometraje < 0) {
        return DATO_INVALIDO;
    }
    Vehiculo* vehiculo = buscarVehiculoPorID(s, idVehiculo);
    Mecanico* mecanico = buscarMecanicoPorID(s, idMecanico);
    if (vehiculo == nullptr || mecanico == nullptr) {
        return NO_EXISTE;
    }
    if (buscarOrdenAbiertaPorVehiculo(s, idVehiculo) != nullptr) {
        return ESTADO_INVALIDO;
    }
    if (contarOrdenesAbiertasMecanico(s, idMecanico) >= 3) {
        return LIMITE_ALCANZADO;
    }
    if (kilometraje < vehiculo->getKilometraje()) {
        return DATO_INVALIDO;
    }
    if (s->numOrdenes == s->capacidadOrdenes && !ampliarOrdenes(s)) {
        return SIN_MEMORIA;
    }
    DetalleOrden* detalles = new (nothrow) DetalleOrden[2]();
    if (detalles == nullptr) {
        return SIN_MEMORIA;
    }

    OrdenServicio orden = {};
    orden.setId(s->siguienteIdOrden++);
    orden.setIdVehiculo(idVehiculo);
    orden.setIdMecanico(idMecanico);
    char fecha[11];
    fechaActual(fecha);
    orden.setFechaApertura(fecha);
    orden.setFechaCierre("");
    orden.setEstado("ABIERTA");
    orden.setDescripcionFalla(falla);
    orden.setKilometrajeIngreso(kilometraje);
    orden.setManoObra(0);
    orden.setDetalles(detalles);
    orden.setNumDetalles(0);
    orden.setCapacidadDetalles(2);
    s->ordenes[s->numOrdenes] = orden;
    if (creada != nullptr) {
        *creada = &s->ordenes[s->numOrdenes];
    }
    ++s->numOrdenes;
    vehiculo->setKilometraje(kilometraje);
    return EXITO;
}

Resultado agregarRepuestoAOrden(SistemaTaller* s, int idOrden,
                                int idRepuesto, int cantidad) {
    OrdenServicio* orden = buscarOrdenPorID(s, idOrden);
    Repuesto* repuesto = buscarRepuestoPorID(s, idRepuesto);
    if (orden == nullptr || repuesto == nullptr) {
        return NO_EXISTE;
    }
    if (strcmp(orden->getEstado(), "ABIERTA") != 0) {
        return ESTADO_INVALIDO;
    }
    if (cantidad <= 0) {
        return DATO_INVALIDO;
    }
    if (repuesto->getStock() < cantidad) {
        return STOCK_INSUFICIENTE;
    }
    for (int i = 0; i < orden->getNumDetalles(); ++i) {
        if (orden->getDetalles()[i].getIdRepuesto() == idRepuesto) {
            if (orden->getDetalles()[i].getCantidad() > INT_MAX - cantidad) {
                return DESBORDAMIENTO;
            }
            orden->getDetalles()[i].setCantidad(
                orden->getDetalles()[i].getCantidad() + cantidad);
            repuesto->setStock(repuesto->getStock() - cantidad);
            return EXITO;
        }
    }
    if (orden->getNumDetalles() == orden->getCapacidadDetalles() &&
        !ampliarDetalles(orden)) {
        return SIN_MEMORIA;
    }
    DetalleOrden detalle(idRepuesto, cantidad, repuesto->getPrecio());
    orden->getDetalles()[orden->getNumDetalles()] = detalle;
    orden->setNumDetalles(orden->getNumDetalles() + 1);
    repuesto->setStock(repuesto->getStock() - cantidad);
    return EXITO;
}

Resultado quitarRepuestoDeOrden(SistemaTaller* s, int idOrden,
                                int idRepuesto) {
    OrdenServicio* orden = buscarOrdenPorID(s, idOrden);
    if (orden == nullptr) {
        return NO_EXISTE;
    }
    if (strcmp(orden->getEstado(), "ABIERTA") != 0) {
        return ESTADO_INVALIDO;
    }
    int posicion = -1;
    for (int i = 0; i < orden->getNumDetalles(); ++i) {
        if (orden->getDetalles()[i].getIdRepuesto() == idRepuesto) {
            posicion = i;
            break;
        }
    }
    if (posicion < 0) {
        return NO_EXISTE;
    }
    Repuesto* repuesto = buscarRepuestoPorID(s, idRepuesto);
    if (repuesto == nullptr ||
        repuesto->getStock() >
            INT_MAX - orden->getDetalles()[posicion].getCantidad()) {
        return DESBORDAMIENTO;
    }
    repuesto->setStock(repuesto->getStock() +
                       orden->getDetalles()[posicion].getCantidad());
    for (int i = posicion; i + 1 < orden->getNumDetalles(); ++i) {
        orden->getDetalles()[i] = orden->getDetalles()[i + 1];
    }
    orden->setNumDetalles(orden->getNumDetalles() - 1);
    orden->getDetalles()[orden->getNumDetalles()] = DetalleOrden();
    return EXITO;
}

Resultado cerrarOrden(SistemaTaller* s, int idOrden, float manoObra) {
    OrdenServicio* orden = buscarOrdenPorID(s, idOrden);
    if (orden == nullptr) {
        return NO_EXISTE;
    }
    if (strcmp(orden->getEstado(), "ABIERTA") != 0) {
        return ESTADO_INVALIDO;
    }
    if (!isfinite(manoObra) || manoObra < 0) {
        return DATO_INVALIDO;
    }
    if (orden->getNumDetalles() == 0 && manoObra == 0) {
        return ORDEN_VACIA;
    }
    orden->setManoObra(manoObra);
    char fecha[11];
    fechaActual(fecha);
    orden->setFechaCierre(fecha);
    orden->setEstado("CERRADA");
    return EXITO;
}

Resultado anularOrden(SistemaTaller* s, int idOrden) {
    OrdenServicio* orden = buscarOrdenPorID(s, idOrden);
    if (orden == nullptr) {
        return NO_EXISTE;
    }
    if (strcmp(orden->getEstado(), "ABIERTA") != 0 &&
        strcmp(orden->getEstado(), "CERRADA") != 0) {
        return ESTADO_INVALIDO;
    }
    for (int i = 0; i < orden->getNumDetalles(); ++i) {
        Repuesto* repuesto =
            buscarRepuestoPorID(s, orden->getDetalles()[i].getIdRepuesto());
        if (repuesto == nullptr || repuesto->getStock() >
            INT_MAX - orden->getDetalles()[i].getCantidad()) {
            return DESBORDAMIENTO;
        }
    }
    for (int i = 0; i < orden->getNumDetalles(); ++i) {
        Repuesto* repuesto =
            buscarRepuestoPorID(s, orden->getDetalles()[i].getIdRepuesto());
        repuesto->setStock(repuesto->getStock() +
                           orden->getDetalles()[i].getCantidad());
    }
    orden->setEstado("ANULADA");
    return EXITO;
}

float calcularTotalOrden(const OrdenServicio* orden) {
    if (orden == nullptr) {
        return 0;
    }
    float total = orden->getManoObra();
    for (int i = 0; i < orden->getNumDetalles(); ++i) {
        total += orden->getDetalles()[i].getCantidad() *
                 orden->getDetalles()[i].getPrecioUnitario();
    }
    return total;
}

OrdenServicio** listarOrdenesPorEstado(SistemaTaller* s, const char* estado,
                                        int* cantidad) {
    if (cantidad == nullptr) {
        return nullptr;
    }
    *cantidad = 0;
    if (s == nullptr || estado == nullptr) {
        return nullptr;
    }
    for (int i = 0; i < s->numOrdenes; ++i) {
        if (strcmp(s->ordenes[i].getEstado(), estado) == 0) {
            ++(*cantidad);
        }
    }
    if (*cantidad == 0) {
        return nullptr;
    }
    OrdenServicio** resultado = new (nothrow) OrdenServicio*[*cantidad];
    if (resultado == nullptr) {
        return nullptr;
    }
    int posicion = 0;
    for (int i = 0; i < s->numOrdenes; ++i) {
        if (strcmp(s->ordenes[i].getEstado(), estado) == 0) {
            resultado[posicion++] = &s->ordenes[i];
        }
    }
    return resultado;
}

OrdenServicio** listarOrdenesPorVehiculo(SistemaTaller* s, int idVehiculo,
                                          int* cantidad) {
    if (cantidad == nullptr) {
        return nullptr;
    }
    *cantidad = 0;
    if (s == nullptr) {
        return nullptr;
    }
    for (int i = 0; i < s->numOrdenes; ++i) {
        if (s->ordenes[i].idVehiculo == idVehiculo) {
            ++(*cantidad);
        }
    }
    if (*cantidad == 0) {
        return nullptr;
    }
    OrdenServicio** resultado = new (nothrow) OrdenServicio*[*cantidad];
    if (resultado == nullptr) {
        return nullptr;
    }
    int posicion = 0;
    for (int i = 0; i < s->numOrdenes; ++i) {
        if (s->ordenes[i].idVehiculo == idVehiculo) {
            resultado[posicion++] = &s->ordenes[i];
        }
    }
    return resultado;
}

// ===================== CAPA DE PRESENTACIÓN =====================
bool leerLinea(const string& mensaje, string& valor) {
    cout << mensaje;
    return static_cast<bool>(getline(cin, valor));
}

bool leerEntero(const string& mensaje, int& valor) {
    string linea;
    while (leerLinea(mensaje, linea)) {
        istringstream entrada(linea);
        char extra;
        if ((entrada >> valor) && !(entrada >> extra)) {
            return true;
        }
        cout << "Entrada inválida. Escriba un número entero.\n";
    }
    return false;
}

bool leerDecimal(const string& mensaje, float& valor) {
    string linea;
    while (leerLinea(mensaje, linea)) {
        istringstream entrada(linea);
        char extra;
        if ((entrada >> valor) && !(entrada >> extra) && isfinite(valor)) {
            return true;
        }
        cout << "Entrada inválida. Escriba un número válido.\n";
    }
    return false;
}

string recortar(const string& texto) {
    size_t inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == string::npos) {
        return "";
    }
    size_t fin = texto.find_last_not_of(" \t\r\n");
    return texto.substr(inicio, fin - inicio + 1);
}

bool leerCampoRegistro(const string& mensaje, char* destino, size_t capacidad,
                       bool& cancelado) {
    string valor;
    while (leerLinea(mensaje, valor)) {
        valor = recortar(valor);
        if (mayusculas(valor.c_str()) == "CANCELAR") {
            cancelado = true;
            return false;
        }
        if (valor.empty()) {
            cout << "El dato no puede quedar vacío. Escriba CANCELAR para salir.\n";
            continue;
        }
        if (valor.size() >= capacidad) {
            cout << "El dato supera el máximo de " << capacidad - 1
                 << " caracteres.\n";
            continue;
        }
        copiarTexto(destino, capacidad, valor.c_str());
        return true;
    }
    return false;
}

bool leerEnteroRegistro(const string& mensaje, int& valor, bool& cancelado) {
    string linea;
    while (leerLinea(mensaje, linea)) {
        linea = recortar(linea);
        if (mayusculas(linea.c_str()) == "CANCELAR") {
            cancelado = true;
            return false;
        }
        istringstream entrada(linea);
        char extra;
        if ((entrada >> valor) && !(entrada >> extra)) {
            return true;
        }
        cout << "Entrada inválida. Escriba un entero o CANCELAR.\n";
    }
    return false;
}

bool leerDecimalRegistro(const string& mensaje, float& valor,
                         bool& cancelado) {
    string linea;
    while (leerLinea(mensaje, linea)) {
        linea = recortar(linea);
        if (mayusculas(linea.c_str()) == "CANCELAR") {
            cancelado = true;
            return false;
        }
        istringstream entrada(linea);
        char extra;
        if ((entrada >> valor) && !(entrada >> extra) && isfinite(valor)) {
            return true;
        }
        cout << "Entrada inválida. Escriba un número o CANCELAR.\n";
    }
    return false;
}

bool confirmar(const string& accion) {
    string respuesta;
    while (leerLinea("¿Confirma " + accion + "? (S/N): ", respuesta)) {
        respuesta = mayusculas(recortar(respuesta).c_str());
        if (respuesta == "S" || respuesta == "SI" || respuesta == "SÍ") {
            return true;
        }
        if (respuesta == "N" || respuesta == "NO") {
            return false;
        }
        cout << "Responda S o N.\n";
    }
    return false;
}

bool leerId(const string& entidad, int& id) {
    return leerEntero("ID de " + entidad + ": ", id);
}

void mostrarVehiculo(Vehiculo* vehiculo) {
    if (vehiculo == nullptr) {
        cout << "No se encontró el vehículo solicitado.\n";
        return;
    }
    cout << "Vehículo #" << vehiculo->id << " | " << vehiculo->placa << " | "
         << vehiculo->marca << " " << vehiculo->modelo << " | Año "
         << vehiculo->anio << " | " << vehiculo->kilometraje << " km\n"
         << "  Propietario: " << vehiculo->nombrePropietario
         << " | Cédula/RIF: " << vehiculo->cedulaPropietario
         << " | Teléfono: " << vehiculo->telefonoPropietario
         << " | Registro: " << vehiculo->fechaRegistro << '\n';
}

void mostrarListaVehiculos(Vehiculo** vehiculos, int cantidad) {
    if (cantidad == 0) {
        cout << "No hay vehículos registrados.\n";
        return;
    }
    cout << left << setw(5) << "ID" << setw(10) << "Placa"
         << setw(25) << "Vehículo" << setw(7) << "Año"
         << setw(12) << "Km" << "Propietario\n";
    for (int i = 0; i < cantidad; ++i) {
        string nombre = string(vehiculos[i]->marca) + " " + vehiculos[i]->modelo;
        cout << left << setw(5) << vehiculos[i]->id << setw(10)
             << vehiculos[i]->placa << setw(25) << nombre << setw(7)
             << vehiculos[i]->anio << setw(12) << vehiculos[i]->kilometraje
             << vehiculos[i]->nombrePropietario << '\n';
    }
    cout << "Total de vehículos: " << cantidad << '\n';
}

bool leerDatosVehiculo(Vehiculo& datos, bool& cancelado, bool incluirPlaca) {
    datos = Vehiculo();
    if (incluirPlaca) {
        if (!leerCampoRegistro("Placa (6-7 caracteres): ", datos.placa,
                               sizeof(datos.placa), cancelado)) {
            return false;
        }
        string placa = mayusculas(datos.placa);
        copiarTexto(datos.placa, sizeof(datos.placa), placa.c_str());
        if (!placaValida(datos.placa)) {
            cout << "ERROR: La placa debe ser alfanumérica y tener 6 o 7 caracteres.\n";
            return false;
        }
    }
    if (!leerCampoRegistro("Marca: ", datos.marca, sizeof(datos.marca), cancelado) ||
        !leerCampoRegistro("Modelo: ", datos.modelo, sizeof(datos.modelo), cancelado) ||
        !leerEnteroRegistro("Año (1950-2027): ", datos.anio, cancelado) ||
        !leerCampoRegistro("Nombre del propietario: ", datos.nombrePropietario,
                           sizeof(datos.nombrePropietario), cancelado) ||
        !leerCampoRegistro("Cédula/RIF del propietario: ",
                           datos.cedulaPropietario,
                           sizeof(datos.cedulaPropietario), cancelado) ||
        !leerCampoRegistro("Teléfono del propietario: ",
                           datos.telefonoPropietario,
                           sizeof(datos.telefonoPropietario), cancelado)) {
        return false;
    }
    if (datos.anio < 1950 || datos.anio > 2027 ||
        !cedulaValida(datos.cedulaPropietario)) {
        cout << "ERROR: Verifique el año y la cédula/RIF ingresados.\n";
        return false;
    }
    return true;
}

void menuRegistrarVehiculo(SistemaTaller* s) {
    Vehiculo datos = {};
    bool cancelado = false;
    if (!leerDatosVehiculo(datos, cancelado, true)) {
        cout << (cancelado ? "Registro cancelado; no se creó el vehículo.\n"
                           : "No se pudo completar el registro.\n");
        return;
    }
    int kilometraje;
    if (!leerEnteroRegistro("Kilometraje inicial: ", kilometraje, cancelado) ||
        kilometraje < 0) {
        cout << (cancelado ? "Registro cancelado; no se creó el vehículo.\n"
                           : "ERROR: El kilometraje no puede ser negativo.\n");
        return;
    }
    datos.kilometraje = kilometraje;
    if (!confirmar("guardar el vehículo " + string(datos.placa))) {
        cout << "Registro cancelado; no se creó el vehículo.\n";
        return;
    }
    if (buscarVehiculoPorPlaca(s, datos.placa) != nullptr) {
        cout << "ERROR: La placa '" << datos.placa << "' ya está registrada.\n";
        return;
    }
    Vehiculo* creado = agregarVehiculo(s, datos);
    if (creado == nullptr) {
        cout << "ERROR: No se pudo registrar el vehículo. Revise los datos o la memoria disponible.\n";
        return;
    }
    cout << "Vehículo registrado correctamente.\n";
    mostrarVehiculo(creado);
}

void menuBuscarVehiculo(SistemaTaller* s) {
    cout << "Buscar vehículo por: 1) ID  2) Placa  3) Propietario\n";
    int opcion;
    if (!leerEntero("Opción: ", opcion)) {
        return;
    }
    if (opcion == 1) {
        int id;
        if (leerId("vehículo", id)) {
            mostrarVehiculo(buscarVehiculoPorID(s, id));
        }
    } else if (opcion == 2) {
        string placa;
        if (leerLinea("Placa exacta: ", placa)) {
            placa = mayusculas(recortar(placa).c_str());
            mostrarVehiculo(buscarVehiculoPorPlaca(s, placa.c_str()));
        }
    } else if (opcion == 3) {
        string subcadena;
        if (!leerLinea("Nombre o parte del nombre del propietario: ", subcadena)) {
            return;
        }
        int cantidad = 0;
        Vehiculo** encontrados =
            buscarVehiculosPorPropietario(s, recortar(subcadena).c_str(),
                                          &cantidad);
        if (cantidad == 0) {
            cout << "No se encontraron vehículos de ese propietario.\n";
        } else if (encontrados == nullptr) {
            cout << "ERROR: No hay memoria para mostrar los resultados.\n";
        } else {
            mostrarListaVehiculos(encontrados, cantidad);
            delete[] encontrados;
        }
    } else {
        cout << "Opción inválida.\n";
    }
}

void menuActualizarVehiculo(SistemaTaller* s) {
    int id;
    if (!leerId("vehículo a actualizar", id)) {
        return;
    }
    Vehiculo* existente = buscarVehiculoPorID(s, id);
    if (existente == nullptr) {
        cout << "ERROR: No existe un vehículo con ID " << id << ".\n";
        return;
    }
    cout << "Actualizando " << existente->placa << " - "
         << existente->marca << " " << existente->modelo << ".\n";
    Vehiculo datos = {};
    bool cancelado = false;
    if (!leerDatosVehiculo(datos, cancelado, false)) {
        cout << (cancelado ? "Actualización cancelada.\n"
                           : "No se pudo completar la actualización.\n");
        return;
    }
    if (!confirmar("actualizar el vehículo " + string(existente->placa))) {
        cout << "Actualización cancelada.\n";
        return;
    }
    if (!actualizarVehiculo(s, id, datos)) {
        cout << "ERROR: No se pudo actualizar el vehículo; revise los datos.\n";
        return;
    }
    cout << "Vehículo actualizado.\n";
    mostrarVehiculo(buscarVehiculoPorID(s, id));
}

void menuEliminarVehiculo(SistemaTaller* s) {
    int id;
    if (!leerId("vehículo a eliminar", id)) {
        return;
    }
    Vehiculo* vehiculo = buscarVehiculoPorID(s, id);
    if (vehiculo == nullptr) {
        cout << "ERROR: No existe un vehículo con ID " << id << ".\n";
        return;
    }
    string placa = vehiculo->placa;
    if (!confirmar("eliminar el vehículo " + placa)) {
        cout << "Eliminación cancelada.\n";
        return;
    }
    int cantidadOrdenes = 0;
    for (int i = 0; i < s->numOrdenes; ++i) {
        if (s->ordenes[i].idVehiculo == id) {
            ++cantidadOrdenes;
        }
    }
    if (cantidadOrdenes > 0) {
        cout << "ERROR: El vehículo '" << placa << "' tiene "
             << cantidadOrdenes
             << " órdenes registradas y no puede eliminarse.\n";
        return;
    }
    if (!eliminarVehiculo(s, id)) {
        cout << "ERROR: No se pudo eliminar el vehículo '" << placa << "'.\n";
        return;
    }
    cout << "Vehículo " << placa << " eliminado.\n";
}

void menuListarVehiculos(SistemaTaller* s) {
    int cantidad = 0;
    Vehiculo** lista = listarVehiculos(s, &cantidad);
    if (cantidad > 0 && lista == nullptr) {
        cout << "ERROR: No hay memoria para mostrar los vehículos.\n";
        return;
    }
    mostrarListaVehiculos(lista, cantidad);
    delete[] lista;
}

void menuVehiculos(SistemaTaller* s) {
    int opcion;
    do {
        cout << "\n--- GESTIÓN DE VEHÍCULOS ---\n"
             << "1. Registrar\n2. Buscar\n3. Actualizar\n"
             << "4. Eliminar\n5. Listar\n0. Volver\n";
        if (!leerEntero("Opción: ", opcion)) {
            return;
        }
        switch (opcion) {
            case 1: menuRegistrarVehiculo(s); break;
            case 2: menuBuscarVehiculo(s); break;
            case 3: menuActualizarVehiculo(s); break;
            case 4: menuEliminarVehiculo(s); break;
            case 5: menuListarVehiculos(s); break;
            case 0: break;
            default: cout << "Opción inválida.\n";
        }
    } while (opcion != 0);
}

void mostrarListaMecanicos(Mecanico** lista, int cantidad,
                           SistemaTaller* s) {
    if (cantidad == 0) {
        cout << "No hay mecánicos registrados.\n";
        return;
    }
    cout << left << setw(5) << "ID" << setw(24) << "Nombre"
         << setw(18) << "Cédula" << setw(16) << "Especialidad"
         << "Órdenes abiertas\n";
    for (int i = 0; i < cantidad; ++i) {
        cout << left << setw(5) << lista[i]->id << setw(24) << lista[i]->nombre
             << setw(18) << lista[i]->cedula << setw(16)
             << lista[i]->especialidad
             << contarOrdenesAbiertasMecanico(s, lista[i]->id) << '\n';
    }
}

void menuMecanicos(SistemaTaller* s) {
    int opcion;
    do {
        cout << "\n--- GESTIÓN DE MECÁNICOS ---\n"
             << "1. Registrar mecánico\n2. Buscar por ID\n3. Listar mecánicos\n"
             << "0. Volver\n";
        if (!leerEntero("Opción: ", opcion)) {
            return;
        }
        if (opcion == 1) {
            Mecanico datos = {};
            bool cancelado = false;
            if (!leerCampoRegistro("Nombre completo: ", datos.nombre,
                                   sizeof(datos.nombre), cancelado) ||
                !leerCampoRegistro("Cédula: ", datos.cedula,
                                   sizeof(datos.cedula), cancelado)) {
                cout << (cancelado ? "Registro cancelado.\n"
                                   : "No se pudo completar el registro.\n");
                continue;
            }
            string especialidad;
            if (!leerLinea("Especialidad (MOTOR, FRENOS, ELECTRICIDAD, SUSPENSION, GENERAL): ",
                           especialidad)) {
                return;
            }
            especialidad = mayusculas(recortar(especialidad).c_str());
            copiarTexto(datos.especialidad, sizeof(datos.especialidad),
                        especialidad.c_str());
            if (!especialidadValida(datos.especialidad) ||
                !cedulaValida(datos.cedula)) {
                cout << "ERROR: La cédula o especialidad no es válida.\n";
                continue;
            }
            if (!confirmar("guardar el registro del mecánico " +
                           string(datos.nombre))) {
                cout << "Registro cancelado.\n";
                continue;
            }
            Mecanico* creado = nullptr;
            Resultado r = agregarMecanico(s, datos, &creado);
            if (r == DUPLICADO) {
                cout << "ERROR: La cédula '" << datos.cedula
                     << "' ya está registrada.\n";
            } else if (r != EXITO) {
                cout << "ERROR: No se pudo registrar el mecánico.\n";
            } else {
                cout << "Mecánico #" << creado->id << " (" << creado->nombre
                     << ") registrado.\n";
            }
        } else if (opcion == 2) {
            int id;
            if (!leerId("mecánico", id)) {
                return;
            }
            Mecanico* m = buscarMecanicoPorID(s, id);
            if (m == nullptr) {
                cout << "No existe un mecánico con ID " << id << ".\n";
            } else {
                cout << "Mecánico #" << m->id << " - " << m->nombre << " | "
                     << m->cedula << " | " << m->especialidad
                     << " | Órdenes abiertas: "
                     << contarOrdenesAbiertasMecanico(s, m->id) << '\n';
            }
        } else if (opcion == 3) {
            int cantidad = 0;
            Mecanico** lista = listarMecanicos(s, &cantidad);
            if (cantidad > 0 && lista == nullptr) {
                cout << "ERROR: No hay memoria para mostrar los mecánicos.\n";
            } else {
                mostrarListaMecanicos(lista, cantidad, s);
            }
            delete[] lista;
        } else if (opcion != 0) {
            cout << "Opción inválida.\n";
        }
    } while (opcion != 0);
}

void mostrarRepuestos(Repuesto** lista, int cantidad) {
    if (cantidad == 0) {
        cout << "No hay repuestos registrados.\n";
        return;
    }
    cout << left << setw(5) << "ID" << setw(16) << "Código"
         << setw(32) << "Nombre" << setw(12) << "Precio"
         << setw(9) << "Stock" << "Estado\n";
    for (int i = 0; i < cantidad; ++i) {
        cout << left << setw(5) << lista[i]->id << setw(16) << lista[i]->codigo
             << setw(32) << lista[i]->nombre << fixed << setprecision(2)
             << setw(12) << lista[i]->precio << setw(9) << lista[i]->stock
             << (lista[i]->stock <= lista[i]->stockMinimo ? "BAJO STOCK" : "OK")
             << '\n';
    }
}

void menuInventario(SistemaTaller* s) {
    int opcion;
    do {
        cout << "\n--- INVENTARIO DE REPUESTOS ---\n"
             << "1. Registrar repuesto\n2. Buscar por ID, código o nombre\n"
             << "3. Registrar entrada de mercancía\n4. Listar repuestos\n"
             << "5. Cambiar precio\n6. Eliminar repuesto\n0. Volver\n";
        if (!leerEntero("Opción: ", opcion)) {
            return;
        }
        if (opcion == 1) {
            Repuesto datos = {};
            bool cancelado = false;
            if (!leerCampoRegistro("Código único: ", datos.codigo,
                                   sizeof(datos.codigo), cancelado) ||
                !leerCampoRegistro("Nombre: ", datos.nombre,
                                   sizeof(datos.nombre), cancelado) ||
                !leerCampoRegistro("Marca: ", datos.marca,
                                   sizeof(datos.marca), cancelado) ||
                !leerDecimalRegistro("Precio (> 0): ", datos.precio, cancelado) ||
                !leerEnteroRegistro("Stock inicial (>= 0): ", datos.stock,
                                    cancelado) ||
                !leerEnteroRegistro("Stock mínimo (>= 0): ", datos.stockMinimo,
                                    cancelado)) {
                cout << (cancelado ? "Registro cancelado.\n"
                                   : "No se pudo completar el registro.\n");
                continue;
            }
            if (datos.precio <= 0 || datos.stock < 0 || datos.stockMinimo < 0) {
                cout << "ERROR: Precio debe ser > 0 y stock/stock mínimo >= 0.\n";
                continue;
            }
            if (!confirmar("guardar el repuesto " + string(datos.codigo))) {
                cout << "Registro cancelado.\n";
                continue;
            }
            Repuesto* creado = nullptr;
            Resultado r = agregarRepuesto(s, datos, &creado);
            if (r == DUPLICADO) {
                cout << "ERROR: El código '" << datos.codigo
                     << "' ya está registrado.\n";
            } else if (r != EXITO) {
                cout << "ERROR: No se pudo registrar el repuesto.\n";
            } else {
                cout << "Repuesto #" << creado->id << " (" << creado->codigo
                     << " - " << creado->nombre << ") registrado.\n";
            }
        } else if (opcion == 2) {
            cout << "1) ID  2) Código  3) Nombre parcial\n";
            int tipo;
            if (!leerEntero("Buscar por: ", tipo)) {
                return;
            }
            if (tipo == 1) {
                int id;
                if (!leerId("repuesto", id)) {
                    return;
                }
                Repuesto* r = buscarRepuestoPorID(s, id);
                if (r == nullptr) {
                    cout << "No existe un repuesto con ID " << id << ".\n";
                } else {
                    Repuesto* uno[] = {r};
                    mostrarRepuestos(uno, 1);
                }
            } else if (tipo == 2) {
                string codigo;
                if (!leerLinea("Código exacto: ", codigo)) {
                    return;
                }
                Repuesto* r = buscarRepuestoPorCodigo(
                    s, recortar(codigo).c_str());
                if (r == nullptr) {
                    cout << "No se encontró el repuesto solicitado.\n";
                } else {
                    Repuesto* uno[] = {r};
                    mostrarRepuestos(uno, 1);
                }
            } else if (tipo == 3) {
                string nombre;
                if (!leerLinea("Parte del nombre: ", nombre)) {
                    return;
                }
                int cantidad = 0;
                Repuesto** lista =
                    buscarRepuestosPorNombre(s, recortar(nombre).c_str(),
                                              &cantidad);
                if (cantidad > 0 && lista == nullptr) {
                    cout << "ERROR: No hay memoria para mostrar resultados.\n";
                } else {
                    mostrarRepuestos(lista, cantidad);
                }
                delete[] lista;
            } else {
                cout << "Opción inválida.\n";
            }
        } else if (opcion == 3) {
            int id, cantidad;
            if (!leerId("repuesto", id) ||
                !leerEntero("Unidades recibidas (> 0): ", cantidad)) {
                return;
            }
            Repuesto* r = buscarRepuestoPorID(s, id);
            Resultado estado = registrarEntradaRepuesto(s, id, cantidad);
            if (estado == EXITO) {
                cout << "Entrada registrada para " << r->codigo << " - "
                     << r->nombre << ". Stock actual: " << r->stock << ".\n";
            } else {
                cout << "ERROR: No se pudo registrar la entrada (verifique el ID, "
                     "la cantidad y el límite de stock).\n";
            }
        } else if (opcion == 4) {
            int cantidad = 0;
            Repuesto** lista = listarRepuestos(s, &cantidad);
            if (cantidad > 0 && lista == nullptr) {
                cout << "ERROR: No hay memoria para mostrar el inventario.\n";
            } else {
                mostrarRepuestos(lista, cantidad);
            }
            delete[] lista;
        } else if (opcion == 5) {
            int id;
            float precio;
            if (!leerId("repuesto", id) ||
                !leerDecimal("Nuevo precio (> 0): ", precio)) {
                return;
            }
            Repuesto* r = buscarRepuestoPorID(s, id);
            Resultado estado = cambiarPrecioRepuesto(s, id, precio);
            if (estado == EXITO) {
                cout << "Precio de " << r->codigo << " - " << r->nombre
                     << " actualizado a " << fixed << setprecision(2)
                     << r->precio << ".\n";
            } else {
                cout << "ERROR: No se pudo cambiar el precio; verifique el ID "
                        "y que el precio sea mayor que cero.\n";
            }
        } else if (opcion == 6) {
            int id;
            if (!leerId("repuesto a eliminar", id)) {
                return;
            }
            Repuesto* r = buscarRepuestoPorID(s, id);
            if (r == nullptr) {
                cout << "ERROR: No existe un repuesto con ID " << id << ".\n";
                continue;
            }
            string codigo = r->codigo;
            if (!confirmar("eliminar el repuesto " + codigo)) {
                cout << "Eliminación cancelada.\n";
                continue;
            }
            Resultado estado = eliminarRepuesto(s, id);
            if (estado == EXITO) {
                cout << "Repuesto " << codigo << " eliminado.\n";
            } else {
                cout << "ERROR: El repuesto " << codigo
                     << " aparece en el detalle de una orden y no puede eliminarse.\n";
            }
        } else if (opcion != 0) {
            cout << "Opción inválida.\n";
        }
    } while (opcion != 0);
}

void mostrarOrden(OrdenServicio* orden, SistemaTaller* s) {
    if (orden == nullptr) {
        cout << "No se encontró la orden solicitada.\n";
        return;
    }
    Vehiculo* vehiculo = buscarVehiculoPorID(s, orden->idVehiculo);
    Mecanico* mecanico = buscarMecanicoPorID(s, orden->idMecanico);
    cout << "\n================ ORDEN DE SERVICIO #" << orden->id
         << " ================\n"
         << "Estado: " << orden->estado
         << " | Apertura: " << orden->fechaApertura;
    if (orden->fechaCierre[0] != '\0') {
        cout << " | Cierre: " << orden->fechaCierre;
    }
    cout << '\n';
    if (vehiculo != nullptr) {
        cout << "Vehículo: " << vehiculo->placa << " - " << vehiculo->marca
             << " " << vehiculo->modelo << " (" << orden->kilometrajeIngreso
             << " km)\nDueño: " << vehiculo->nombrePropietario << '\n';
    }
    if (mecanico != nullptr) {
        cout << "Mecánico: " << mecanico->nombre << " ("
             << mecanico->especialidad << ")\n";
    }
    cout << "Falla: " << orden->descripcionFalla << '\n'
         << left << setw(16) << "Código" << setw(32) << "Repuesto"
         << right << setw(7) << "Cant." << setw(12) << "P. unit."
         << setw(12) << "Total" << '\n';
    float totalRepuestos = 0;
    for (int i = 0; i < orden->numDetalles; ++i) {
        Repuesto* r = buscarRepuestoPorID(s, orden->detalles[i].idRepuesto);
        float parcial =
            orden->detalles[i].cantidad * orden->detalles[i].precioUnitario;
        totalRepuestos += parcial;
        cout << left << setw(16) << (r == nullptr ? "NO DISPONIBLE" : r->codigo)
             << setw(32) << (r == nullptr ? "Repuesto eliminado" : r->nombre)
             << right << setw(7) << orden->detalles[i].cantidad << setw(12)
             << fixed << setprecision(2) << orden->detalles[i].precioUnitario
             << setw(12) << parcial << '\n';
    }
    cout << "Repuestos:   " << fixed << setprecision(2) << totalRepuestos
         << "\nMano de obra: " << orden->manoObra
         << "\nTOTAL:        " << calcularTotalOrden(orden) << '\n';
}

void mostrarListaOrdenes(OrdenServicio** lista, int cantidad,
                         SistemaTaller* s) {
    if (cantidad == 0) {
        cout << "No hay órdenes que coincidan con el filtro.\n";
        return;
    }
    cout << left << setw(8) << "Orden" << setw(14) << "Estado"
         << setw(12) << "Apertura" << setw(12) << "Vehículo"
         << setw(24) << "Mecánico" << "Total\n";
    for (int i = 0; i < cantidad; ++i) {
        Vehiculo* v = buscarVehiculoPorID(s, lista[i]->idVehiculo);
        Mecanico* m = buscarMecanicoPorID(s, lista[i]->idMecanico);
        cout << left << setw(8) << lista[i]->id << setw(14) << lista[i]->estado
             << setw(12) << lista[i]->fechaApertura
             << setw(12) << (v == nullptr ? "N/D" : v->placa)
             << setw(24) << (m == nullptr ? "N/D" : m->nombre)
             << fixed << setprecision(2) << calcularTotalOrden(lista[i]) << '\n';
    }
}

void menuAbrirOrden(SistemaTaller* s) {
    int idVehiculo, idMecanico, kilometraje;
    if (!leerId("vehículo", idVehiculo) || !leerId("mecánico", idMecanico)) {
        return;
    }
    Vehiculo* vehiculo = buscarVehiculoPorID(s, idVehiculo);
    Mecanico* mecanico = buscarMecanicoPorID(s, idMecanico);
    if (vehiculo == nullptr || mecanico == nullptr) {
        cout << "ERROR: El vehículo o el mecánico indicado no existe.\n";
        return;
    }
    string falla;
    if (!leerLinea("Descripción de la falla: ", falla)) {
        return;
    }
    falla = recortar(falla);
    if (falla.empty() || falla.size() >= sizeof(OrdenServicio::descripcionFalla)) {
        cout << "ERROR: La falla no puede estar vacía ni superar 199 caracteres.\n";
        return;
    }
    if (!leerEntero("Kilometraje de ingreso: ", kilometraje)) {
        return;
    }
    OrdenServicio* abierta = buscarOrdenAbiertaPorVehiculo(s, idVehiculo);
    if (abierta != nullptr) {
        cout << "ERROR: El vehículo '" << vehiculo->placa
             << "' ya tiene la orden #" << abierta->id << " ABIERTA.\n";
        return;
    }
    int abiertas = contarOrdenesAbiertasMecanico(s, idMecanico);
    if (abiertas >= 3) {
        cout << "ERROR: El mecánico '" << mecanico->nombre << "' ya tiene "
             << abiertas << " órdenes abiertas.\n";
        return;
    }
    if (kilometraje < vehiculo->kilometraje) {
        cout << "ERROR: El kilometraje de ingreso no puede ser menor al último "
                "registrado (" << vehiculo->kilometraje << ").\n";
        return;
    }
    if (!confirmar("abrir una orden para " + string(vehiculo->placa))) {
        cout << "Apertura cancelada.\n";
        return;
    }
    OrdenServicio* orden = nullptr;
    Resultado r = abrirOrden(s, idVehiculo, idMecanico, falla.c_str(),
                             kilometraje, &orden);
    if (r != EXITO) {
        cout << "ERROR: No se pudo abrir la orden (revise las entidades, "
                "el kilometraje y la memoria disponible).\n";
        return;
    }
    cout << "Orden #" << orden->id << " para " << vehiculo->placa
         << " abierta correctamente.\n";
}

void menuAgregarRepuestoOrden(SistemaTaller* s) {
    int idOrden, idRepuesto, cantidad;
    if (!leerId("orden", idOrden) || !leerId("repuesto", idRepuesto) ||
        !leerEntero("Cantidad (> 0): ", cantidad)) {
        return;
    }
    OrdenServicio* orden = buscarOrdenPorID(s, idOrden);
    Repuesto* repuesto = buscarRepuestoPorID(s, idRepuesto);
    Resultado r = agregarRepuestoAOrden(s, idOrden, idRepuesto, cantidad);
    if (r == EXITO) {
        cout << "Se agregaron " << cantidad << " unidades de "
             << repuesto->codigo << " - " << repuesto->nombre
             << " a la orden #" << orden->id << ". Stock restante: "
             << repuesto->stock << ".\n";
    } else if (r == STOCK_INSUFICIENTE && repuesto != nullptr) {
        cout << "ERROR: Stock insuficiente de '" << repuesto->nombre
             << "'. Disponible: " << repuesto->stock
             << ", solicitado: " << cantidad << ".\n";
    } else if (r == ESTADO_INVALIDO && orden != nullptr) {
        cout << "ERROR: La orden #" << orden->id << " está " << orden->estado
             << " y no puede modificarse.\n";
    } else {
        cout << "ERROR: No se pudo agregar el repuesto; compruebe los IDs, "
                "la cantidad y la memoria disponible.\n";
    }
}

void menuQuitarRepuestoOrden(SistemaTaller* s) {
    int idOrden, idRepuesto;
    if (!leerId("orden", idOrden) || !leerId("repuesto", idRepuesto)) {
        return;
    }
    OrdenServicio* orden = buscarOrdenPorID(s, idOrden);
    Repuesto* repuesto = buscarRepuestoPorID(s, idRepuesto);
    Resultado r = quitarRepuestoDeOrden(s, idOrden, idRepuesto);
    if (r == EXITO) {
        cout << "Línea completa de " << repuesto->codigo << " - "
             << repuesto->nombre << " retirada de la orden #" << orden->id
             << "; unidades devueltas al inventario.\n";
    } else if (r == ESTADO_INVALIDO && orden != nullptr) {
        cout << "ERROR: La orden #" << orden->id << " está " << orden->estado
             << " y no puede modificarse.\n";
    } else {
        cout << "ERROR: No se pudo quitar esa línea (verifique los IDs y el estado).\n";
    }
}

void menuCerrarOrden(SistemaTaller* s) {
    int id;
    float manoObra;
    if (!leerId("orden a cerrar", id)) {
        return;
    }
    OrdenServicio* orden = buscarOrdenPorID(s, id);
    if (orden == nullptr) {
        cout << "ERROR: No existe la orden #" << id << ".\n";
        return;
    }
    if (!leerDecimal("Monto de mano de obra (>= 0): ", manoObra)) {
        return;
    }
    if (manoObra < 0) {
        cout << "ERROR: La mano de obra no puede ser negativa.\n";
        return;
    }
    if (orden->numDetalles == 0 && manoObra == 0) {
        cout << "ERROR: La orden debe tener repuestos o mano de obra mayor que cero.\n";
        return;
    }
    if (!confirmar("cerrar la orden #" + to_string(id))) {
        cout << "Cierre cancelado.\n";
        return;
    }
    Resultado r = cerrarOrden(s, id, manoObra);
    if (r == EXITO) {
        cout << "Orden #" << id << " cerrada.\n";
        mostrarOrden(orden, s);
    } else {
        cout << "ERROR: La orden no está ABIERTA o el monto no es válido.\n";
    }
}

void menuAnularOrden(SistemaTaller* s) {
    int id;
    if (!leerId("orden a anular", id)) {
        return;
    }
    OrdenServicio* orden = buscarOrdenPorID(s, id);
    if (orden == nullptr) {
        cout << "ERROR: No existe la orden #" << id << ".\n";
        return;
    }
    if (!confirmar("anular la orden #" + to_string(id))) {
        cout << "Anulación cancelada.\n";
        return;
    }
    Resultado r = anularOrden(s, id);
    if (r == EXITO) {
        cout << "Orden #" << id
             << " anulada. Las unidades de sus repuestos fueron devueltas.\n";
    } else {
        cout << "ERROR: La orden #" << id
             << " ya está ANULADA o no se pudo revertir el inventario.\n";
    }
}

void menuListarOrdenes(SistemaTaller* s) {
    cout << "1) Todas  2) ABIERTAS  3) CERRADAS  4) ANULADAS\n"
         << "5) Historial de un vehículo\n";
    int opcion;
    if (!leerEntero("Filtro: ", opcion)) {
        return;
    }
    int cantidad = 0;
    OrdenServicio** lista = nullptr;
    if (opcion == 1) {
        cantidad = s->numOrdenes;
        if (cantidad > 0) {
            lista = new (nothrow) OrdenServicio*[cantidad];
            if (lista != nullptr) {
                for (int i = 0; i < cantidad; ++i) {
                    lista[i] = &s->ordenes[i];
                }
            } else {
                cantidad = 0;
                cout << "ERROR: No hay memoria para mostrar las órdenes.\n";
                return;
            }
        }
    } else if (opcion >= 2 && opcion <= 4) {
        const char* estados[] = {"", "", "ABIERTA", "CERRADA", "ANULADA"};
        lista = listarOrdenesPorEstado(s, estados[opcion], &cantidad);
        if (cantidad == 0 && lista == nullptr) {
            // Una búsqueda sin resultados no es un error.
        }
    } else if (opcion == 5) {
        int idVehiculo;
        if (!leerId("vehículo", idVehiculo)) {
            return;
        }
        if (buscarVehiculoPorID(s, idVehiculo) == nullptr) {
            cout << "ERROR: No existe un vehículo con ID " << idVehiculo << ".\n";
            return;
        }
        lista = listarOrdenesPorVehiculo(s, idVehiculo, &cantidad);
    } else {
        cout << "Opción inválida.\n";
        return;
    }
    if (cantidad > 0 && lista == nullptr) {
        cout << "ERROR: No hay memoria para mostrar las órdenes.\n";
        return;
    }
    mostrarListaOrdenes(lista, cantidad, s);
    delete[] lista;
}

void menuOrdenes(SistemaTaller* s) {
    int opcion;
    do {
        cout << "\n--- ÓRDENES DE SERVICIO ---\n"
             << "1. Abrir orden\n2. Agregar repuesto a orden\n"
             << "3. Quitar repuesto de orden\n4. Cerrar orden\n"
             << "5. Anular orden\n6. Ver detalle de orden\n"
             << "7. Listar órdenes / historial\n0. Volver\n";
        if (!leerEntero("Opción: ", opcion)) {
            return;
        }
        switch (opcion) {
            case 1: menuAbrirOrden(s); break;
            case 2: menuAgregarRepuestoOrden(s); break;
            case 3: menuQuitarRepuestoOrden(s); break;
            case 4: menuCerrarOrden(s); break;
            case 5: menuAnularOrden(s); break;
            case 6: {
                int id;
                if (!leerId("orden", id)) {
                    return;
                }
                mostrarOrden(buscarOrdenPorID(s, id), s);
                break;
            }
            case 7: menuListarOrdenes(s); break;
            case 0: break;
            default: cout << "Opción inválida.\n";
        }
    } while (opcion != 0);
}

int main() {
    // El fuente es UTF-8; MinGW convierte sus literales a CP1252 al compilar.
#ifdef _WIN32
    if (setlocale(LC_ALL, ".1252") == nullptr) {
#else
    if (setlocale(LC_ALL, "") == nullptr) {
#endif
        cerr << "ERROR: No fue posible configurar la locale del sistema.\n";
        return 1;
    }
#ifdef _WIN32
    HANDLE entrada = GetStdHandle(STD_INPUT_HANDLE);
    DWORD modoEntrada;
    if (entrada != INVALID_HANDLE_VALUE &&
        GetConsoleMode(entrada, &modoEntrada) &&
        !SetConsoleCP(1252)) {
        cerr << "ERROR: No fue posible configurar la entrada de consola para Windows-1252.\n";
        return 1;
    }

    HANDLE salida = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modoSalida;
    if (salida != INVALID_HANDLE_VALUE &&
        GetConsoleMode(salida, &modoSalida) &&
        !SetConsoleOutputCP(1252)) {
        cerr << "ERROR: No fue posible configurar la salida de consola para Windows-1252.\n";
        return 1;
    }
#endif

    Taller taller = {};
    copiarTexto(taller.nombre, sizeof(taller.nombre), "Autoservicio El Lago");
    copiarTexto(taller.rif, sizeof(taller.rif), "J-00000000-0");
    copiarTexto(taller.direccion, sizeof(taller.direccion),
                "Dirección pendiente de configurar");
    copiarTexto(taller.telefono, sizeof(taller.telefono),
                "Teléfono pendiente");

    SistemaTaller sistema = {};
    if (!inicializarSistema(&sistema, taller)) {
        cerr << "ERROR: No fue posible reservar la memoria inicial del sistema.\n";
        return 1;
    }

    bool salir = false;
    while (!salir) {
        cout << "\n============================================\n"
             << "   SISTEMA DE GESTIÓN DE TALLER MECÁNICO\n"
             << "   Taller: " << sistema.taller.nombre << '\n'
             << "============================================\n"
             << "1. Gestión de vehículos\n"
             << "2. Gestión de mecánicos\n"
             << "3. Inventario de repuestos\n"
             << "4. Órdenes de servicio\n"
             << "0. Salir\n";
        int opcion;
        if (!leerEntero("Seleccione una opción: ", opcion)) {
            break;
        }
        switch (opcion) {
            case 1: menuVehiculos(&sistema); break;
            case 2: menuMecanicos(&sistema); break;
            case 3: menuInventario(&sistema); break;
            case 4: menuOrdenes(&sistema); break;
            case 0:
                if (confirmar("salir del programa (los datos en memoria se perderán)")) {
                    salir = true;
                }
                break;
            default:
                cout << "Opción inválida.\n";
        }
    }

    liberarSistema(&sistema);
    cout << "Memoria liberada. Hasta luego.\n";
    return 0;
}