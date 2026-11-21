#include <cctype>
#include <cfloat>
#include <cerrno>
#include <climits>
#include <cstdlib>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <ctime>
#include <clocale>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <new>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <utility>

using namespace std;

void copiarTexto(char* destino, size_t capacidad, const char* origen);

void limpiarTerminal() {
    system("cls");
}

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

    OrdenServicio(const OrdenServicio& otra)
        : Registro(otra), idVehiculo(otra.idVehiculo),
          idMecanico(otra.idMecanico), kilometrajeIngreso(otra.kilometrajeIngreso),
          manoObra(otra.manoObra), detalles(nullptr),
          numDetalles(otra.numDetalles), capacidadDetalles(otra.capacidadDetalles) {
        copiarTexto(fechaApertura, sizeof(fechaApertura), otra.fechaApertura);
        copiarTexto(fechaCierre, sizeof(fechaCierre), otra.fechaCierre);
        copiarTexto(estado, sizeof(estado), otra.estado);
        copiarTexto(descripcionFalla, sizeof(descripcionFalla),
                    otra.descripcionFalla);
        if (numDetalles > capacidadDetalles ||
            (numDetalles > 0 && otra.detalles == nullptr)) {
            throw logic_error("Estado invalido al copiar una orden de servicio.");
        }
        if (capacidadDetalles > 0) {
            detalles = new DetalleOrden[capacidadDetalles]();
            for (int i = 0; i < numDetalles; ++i) {
                detalles[i] = otra.detalles[i];
            }
        }
    }

    OrdenServicio(OrdenServicio&& otra) noexcept
        : Registro(otra), idVehiculo(otra.idVehiculo),
          idMecanico(otra.idMecanico), kilometrajeIngreso(otra.kilometrajeIngreso),
          manoObra(otra.manoObra), detalles(otra.detalles),
          numDetalles(otra.numDetalles), capacidadDetalles(otra.capacidadDetalles) {
        copiarTexto(fechaApertura, sizeof(fechaApertura), otra.fechaApertura);
        copiarTexto(fechaCierre, sizeof(fechaCierre), otra.fechaCierre);
        copiarTexto(estado, sizeof(estado), otra.estado);
        copiarTexto(descripcionFalla, sizeof(descripcionFalla),
                    otra.descripcionFalla);
        otra.detalles = nullptr;
        otra.numDetalles = 0;
        otra.capacidadDetalles = 0;
    }

    OrdenServicio& operator=(const OrdenServicio& otra) {
        if (this != &otra) {
            OrdenServicio copia(otra);
            *this = std::move(copia);
        }
        return *this;
    }

    OrdenServicio& operator=(OrdenServicio&& otra) noexcept {
        if (this != &otra) {
            delete[] detalles;
            setId(otra.getId());
            idVehiculo = otra.idVehiculo;
            idMecanico = otra.idMecanico;
            copiarTexto(fechaApertura, sizeof(fechaApertura), otra.fechaApertura);
            copiarTexto(fechaCierre, sizeof(fechaCierre), otra.fechaCierre);
            copiarTexto(estado, sizeof(estado), otra.estado);
            copiarTexto(descripcionFalla, sizeof(descripcionFalla),
                        otra.descripcionFalla);
            kilometrajeIngreso = otra.kilometrajeIngreso;
            manoObra = otra.manoObra;
            detalles = otra.detalles;
            numDetalles = otra.numDetalles;
            capacidadDetalles = otra.capacidadDetalles;
            otra.detalles = nullptr;
            otra.numDetalles = 0;
            otra.capacidadDetalles = 0;
        }
        return *this;
    }

    ~OrdenServicio() {
        delete[] detalles;
    }

    int getIdVehiculo() const { return idVehiculo; }
    int getIdMecanico() const { return idMecanico; }
    const char* getFechaApertura() const { return fechaApertura; }
    const char* getFechaCierre() const { return fechaCierre; }
    const char* getEstado() const { return estado; }
    const char* getDescripcionFalla() const { return descripcionFalla; }
    int getKilometrajeIngreso() const { return kilometrajeIngreso; }
    float getManoObra() const { return manoObra; }
    int getNumDetalles() const { return numDetalles; }
    const DetalleOrden& getDetalle(int indice) const {
        if (indice < 0 || indice >= numDetalles) {
            throw out_of_range("Indice de detalle de orden fuera de rango.");
        }
        return detalles[indice];
    }
    static size_t capacidadMaximaDescripcion() {
        return sizeof(OrdenServicio().descripcionFalla);
    }

    bool reservarDetalles(int capacidad) {
        if (capacidad < numDetalles || capacidad < 0) {
            return false;
        }
        if (capacidad == capacidadDetalles) {
            return true;
        }
        if (capacidad == 0) {
            delete[] detalles;
            detalles = nullptr;
            capacidadDetalles = 0;
            return true;
        }
        DetalleOrden* nuevos = new (nothrow) DetalleOrden[capacidad]();
        if (nuevos == nullptr) {
            return false;
        }
        for (int i = 0; i < numDetalles; ++i) {
            nuevos[i] = detalles[i];
        }
        delete[] detalles;
        detalles = nuevos;
        capacidadDetalles = capacidad;
        return true;
    }

    bool agregarDetalle(const DetalleOrden& detalle) {
        if (numDetalles == capacidadDetalles) {
            if (capacidadDetalles > INT_MAX / 2 ||
                !reservarDetalles(capacidadDetalles == 0 ? 2
                                                         : capacidadDetalles * 2)) {
                return false;
            }
        }
        detalles[numDetalles++] = detalle;
        return true;
    }

    bool ampliarDetalles() {
        if (capacidadDetalles > INT_MAX / 2) {
            return false;
        }
        return reservarDetalles(capacidadDetalles == 0 ? 2
                                                       : capacidadDetalles * 2);
    }

    bool establecerCantidadDetalle(int indice, int cantidad) {
        if (indice < 0 || indice >= numDetalles || cantidad < 0) {
            return false;
        }
        detalles[indice].setCantidad(cantidad);
        return true;
    }

    bool quitarDetalle(int indice) {
        if (indice < 0 || indice >= numDetalles) {
            return false;
        }
        for (int i = indice; i + 1 < numDetalles; ++i) {
            detalles[i] = detalles[i + 1];
        }
        detalles[--numDetalles] = DetalleOrden();
        return true;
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
    // Convierte las letras acentuadas UTF-8 a bytes de Windows-1252.
    size_t i = 0;
    size_t j = 0;
    while (j + 1 < capacidad && origen[i] != '\0') {
        unsigned char primero = static_cast<unsigned char>(origen[i]);
        if ((primero == 0xC2 || primero == 0xC3) && origen[i + 1] != '\0') {
            unsigned char segundo =
                static_cast<unsigned char>(origen[i + 1]);
            if (segundo >= 0x80 && segundo <= 0xBF) {
                unsigned char caracter = static_cast<unsigned char>(
                    ((primero & 0x1F) << 6) | (segundo & 0x3F));
                if (caracter >= 0xA0) {
                    destino[j++] = static_cast<char>(caracter);
                    i += 2;
                    continue;
                }
            }
        }
        destino[j++] = origen[i++];
    }
    destino[j] = '\0';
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
    // El movimiento transfiere la propiedad de los detalles a la nueva reserva.
    for (int i = 0; i < s->numOrdenes; ++i) {
        nuevos[i] = std::move(s->ordenes[i]);
    }
    delete[] s->ordenes;
    s->ordenes = nuevos;
    s->capacidadOrdenes = nuevaCapacidad;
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
        if (s->vehiculos[i].getId() == id) {
            posicion = i;
            break;
        }
    }
    if (posicion < 0) {
        return false;
    }
    for (int i = 0; i < s->numOrdenes; ++i) {
        if (s->ordenes[i].getIdVehiculo() == id) {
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
            if (s->ordenes[i].getDetalle(j).getIdRepuesto() == id) {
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
    OrdenServicio orden = {};
    if (!orden.reservarDetalles(2)) {
        return SIN_MEMORIA;
    }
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
    s->ordenes[s->numOrdenes] = std::move(orden);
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
        const DetalleOrden& detalleExistente = orden->getDetalle(i);
        if (detalleExistente.getIdRepuesto() == idRepuesto) {
            if (detalleExistente.getCantidad() > INT_MAX - cantidad) {
                return DESBORDAMIENTO;
            }
            orden->establecerCantidadDetalle(
                i, detalleExistente.getCantidad() + cantidad);
            repuesto->setStock(repuesto->getStock() - cantidad);
            return EXITO;
        }
    }
    DetalleOrden detalle(idRepuesto, cantidad, repuesto->getPrecio());
    if (!orden->agregarDetalle(detalle)) {
        return SIN_MEMORIA;
    }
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
        if (orden->getDetalle(i).getIdRepuesto() == idRepuesto) {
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
            INT_MAX - orden->getDetalle(posicion).getCantidad()) {
        return DESBORDAMIENTO;
    }
    repuesto->setStock(repuesto->getStock() +
                       orden->getDetalle(posicion).getCantidad());
    orden->quitarDetalle(posicion);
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
            buscarRepuestoPorID(s, orden->getDetalle(i).getIdRepuesto());
        if (repuesto == nullptr || repuesto->getStock() >
            INT_MAX - orden->getDetalle(i).getCantidad()) {
            return DESBORDAMIENTO;
        }
    }
    for (int i = 0; i < orden->getNumDetalles(); ++i) {
        Repuesto* repuesto =
            buscarRepuestoPorID(s, orden->getDetalle(i).getIdRepuesto());
        repuesto->setStock(repuesto->getStock() +
                           orden->getDetalle(i).getCantidad());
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
        total += orden->getDetalle(i).getCantidad() *
                 orden->getDetalle(i).getPrecioUnitario();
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
        if (s->ordenes[i].getIdVehiculo() == idVehiculo) {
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
        if (s->ordenes[i].getIdVehiculo() == idVehiculo) {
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
    cout << "Vehículo #" << vehiculo->getId() << " | " << vehiculo->getPlaca() << " | "
         << vehiculo->getMarca() << " " << vehiculo->getModelo() << " | Año "
         << vehiculo->getAnio() << " | " << vehiculo->getKilometraje() << " km\n"
         << "  Propietario: " << vehiculo->getNombrePropietario()
         << " | Cédula/RIF: " << vehiculo->getCedulaPropietario()
         << " | Teléfono: " << vehiculo->getTelefonoPropietario()
         << " | Registro: " << vehiculo->getFechaRegistro() << '\n';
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
        string nombre = string(vehiculos[i]->getMarca()) + " " + vehiculos[i]->getModelo();
        cout << left << setw(5) << vehiculos[i]->getId() << setw(10)
             << vehiculos[i]->getPlaca() << setw(25) << nombre << setw(7)
             << vehiculos[i]->getAnio() << setw(12) << vehiculos[i]->getKilometraje()
             << vehiculos[i]->getNombrePropietario() << '\n';
    }
    cout << "Total de vehículos: " << cantidad << '\n';
}

bool leerDatosVehiculo(Vehiculo& datos, bool& cancelado, bool incluirPlaca) {
    datos = Vehiculo();
    char placa[10] = "";
    char marca[50] = "";
    char modelo[50] = "";
    char nombrePropietario[100] = "";
    char cedulaPropietario[20] = "";
    char telefonoPropietario[20] = "";
    int anio = 0;

    if (incluirPlaca) {
        if (!leerCampoRegistro("Placa (6-7 caracteres): ", placa,
                               sizeof(placa), cancelado)) {
            return false;
        }
        string placaMayuscula = mayusculas(placa);
        copiarTexto(placa, sizeof(placa), placaMayuscula.c_str());
        if (!placaValida(placa)) {
            cout << "ERROR: La placa debe ser alfanumérica y tener 6 o 7 caracteres.\n";
            return false;
        }
    }
    if (!leerCampoRegistro("Marca: ", marca, sizeof(marca), cancelado) ||
        !leerCampoRegistro("Modelo: ", modelo, sizeof(modelo), cancelado) ||
        !leerEnteroRegistro("Año (1950-2027): ", anio, cancelado) ||
        !leerCampoRegistro("Nombre del propietario: ", nombrePropietario,
                           sizeof(nombrePropietario), cancelado) ||
        !leerCampoRegistro("Cédula/RIF del propietario: ",
                           cedulaPropietario, sizeof(cedulaPropietario),
                           cancelado) ||
        !leerCampoRegistro("Teléfono del propietario: ",
                           telefonoPropietario, sizeof(telefonoPropietario),
                           cancelado)) {
        return false;
    }
    if (anio < 1950 || anio > 2027 || !cedulaValida(cedulaPropietario)) {
        cout << "ERROR: Verifique el año y la cédula/RIF ingresados.\n";
        return false;
    }

    datos.setPlaca(placa);
    datos.setMarca(marca);
    datos.setModelo(modelo);
    datos.setAnio(anio);
    datos.setNombrePropietario(nombrePropietario);
    datos.setCedulaPropietario(cedulaPropietario);
    datos.setTelefonoPropietario(telefonoPropietario);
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
    datos.setKilometraje(kilometraje);
    if (!confirmar("guardar el vehículo " + string(datos.getPlaca()))) {
        cout << "Registro cancelado; no se creó el vehículo.\n";
        return;
    }
    if (buscarVehiculoPorPlaca(s, datos.getPlaca()) != nullptr) {
        cout << "ERROR: La placa '" << datos.getPlaca() << "' ya está registrada.\n";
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
    limpiarTerminal();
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
    cout << "Actualizando " << existente->getPlaca() << " - "
         << existente->getMarca() << " " << existente->getModelo() << ".\n";
    Vehiculo datos = {};
    bool cancelado = false;
    if (!leerDatosVehiculo(datos, cancelado, false)) {
        cout << (cancelado ? "Actualización cancelada.\n"
                           : "No se pudo completar la actualización.\n");
        return;
    }
    if (!confirmar("actualizar el vehículo " + string(existente->getPlaca()))) {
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
    string placa = vehiculo->getPlaca();
    if (!confirmar("eliminar el vehículo " + placa)) {
        cout << "Eliminación cancelada.\n";
        return;
    }
    int cantidadOrdenes = 0;
    for (int i = 0; i < s->numOrdenes; ++i) {
        if (s->ordenes[i].getIdVehiculo() == id) {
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
        limpiarTerminal();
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
        cout << left << setw(5) << lista[i]->getId() << setw(24) << lista[i]->getNombre()
             << setw(18) << lista[i]->getCedula() << setw(16)
             << lista[i]->getEspecialidad()
             << contarOrdenesAbiertasMecanico(s, lista[i]->getId()) << '\n';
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
        limpiarTerminal();
        if (opcion == 1) {
            Mecanico datos = {};
            bool cancelado = false;
            char nombre[100] = "";
            char cedula[20] = "";
            char especialidadTexto[20] = "";
            if (!leerCampoRegistro("Nombre completo: ", nombre,
                                   sizeof(nombre), cancelado) ||
                !leerCampoRegistro("Cédula: ", cedula,
                                   sizeof(cedula), cancelado)) {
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
            copiarTexto(especialidadTexto, sizeof(especialidadTexto),
                        especialidad.c_str());
            if (!especialidadValida(especialidadTexto) ||
                !cedulaValida(cedula)) {
                cout << "ERROR: La cédula o especialidad no es válida.\n";
                continue;
            }
            datos.setNombre(nombre);
            datos.setCedula(cedula);
            datos.setEspecialidad(especialidadTexto);
            if (!confirmar("guardar el registro del mecánico " +
                           string(datos.getNombre()))) {
                cout << "Registro cancelado.\n";
                continue;
            }
            Mecanico* creado = nullptr;
            Resultado r = agregarMecanico(s, datos, &creado);
            if (r == DUPLICADO) {
                cout << "ERROR: La cédula '" << datos.getCedula()
                     << "' ya está registrada.\n";
            } else if (r != EXITO) {
                cout << "ERROR: No se pudo registrar el mecánico.\n";
            } else {
                cout << "Mecánico #" << creado->getId() << " (" << creado->getNombre()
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
                cout << "Mecánico #" << m->getId() << " - " << m->getNombre() << " | "
                     << m->getCedula() << " | " << m->getEspecialidad()
                     << " | Órdenes abiertas: "
                     << contarOrdenesAbiertasMecanico(s, m->getId()) << '\n';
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
        cout << left << setw(5) << lista[i]->getId() << setw(16) << lista[i]->getCodigo()
             << setw(32) << lista[i]->getNombre() << fixed << setprecision(2)
             << setw(12) << lista[i]->getPrecio() << setw(9) << lista[i]->getStock()
             << (lista[i]->getStock() <= lista[i]->getStockMinimo() ? "BAJO STOCK" : "OK")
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
        limpiarTerminal();
        if (opcion == 1) {
            Repuesto datos = {};
            bool cancelado = false;
            char codigo[20] = "";
            char nombre[100] = "";
            char marca[50] = "";
            float precio = 0.0f;
            int stock = 0;
            int stockMinimo = 0;
            if (!leerCampoRegistro("Código único: ", codigo,
                                   sizeof(codigo), cancelado) ||
                !leerCampoRegistro("Nombre: ", nombre,
                                   sizeof(nombre), cancelado) ||
                !leerCampoRegistro("Marca: ", marca,
                                   sizeof(marca), cancelado) ||
                !leerDecimalRegistro("Precio (> 0): ", precio, cancelado) ||
                !leerEnteroRegistro("Stock inicial (>= 0): ", stock,
                                    cancelado) ||
                !leerEnteroRegistro("Stock mínimo (>= 0): ", stockMinimo,
                                    cancelado)) {
                cout << (cancelado ? "Registro cancelado.\n"
                                   : "No se pudo completar el registro.\n");
                continue;
            }
            datos.setCodigo(codigo);
            datos.setNombre(nombre);
            datos.setMarca(marca);
            datos.setPrecio(precio);
            datos.setStock(stock);
            datos.setStockMinimo(stockMinimo);
            if (datos.getPrecio() <= 0 || datos.getStock() < 0 ||
                datos.getStockMinimo() < 0) {
                cout << "ERROR: Precio debe ser > 0 y stock/stock mínimo >= 0.\n";
                continue;
            }
            if (!confirmar("guardar el repuesto " + string(datos.getCodigo()))) {
                cout << "Registro cancelado.\n";
                continue;
            }
            Repuesto* creado = nullptr;
            Resultado r = agregarRepuesto(s, datos, &creado);
            if (r == DUPLICADO) {
                cout << "ERROR: El código '" << datos.getCodigo()
                     << "' ya está registrado.\n";
            } else if (r != EXITO) {
                cout << "ERROR: No se pudo registrar el repuesto.\n";
            } else {
                cout << "Repuesto #" << creado->getId() << " (" << creado->getCodigo()
                     << " - " << creado->getNombre() << ") registrado.\n";
            }
        } else if (opcion == 2) {
            cout << "1) ID  2) Código  3) Nombre parcial\n";
            int tipo;
            if (!leerEntero("Buscar por: ", tipo)) {
                return;
            }
            limpiarTerminal();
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
                cout << "Entrada registrada para " << r->getCodigo() << " - "
                     << r->getNombre() << ". Stock actual: " << r->getStock() << ".\n";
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
                cout << "Precio de " << r->getCodigo() << " - " << r->getNombre()
                     << " actualizado a " << fixed << setprecision(2)
                     << r->getPrecio() << ".\n";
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
            string codigo = r->getCodigo();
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
    Vehiculo* vehiculo = buscarVehiculoPorID(s, orden->getIdVehiculo());
    Mecanico* mecanico = buscarMecanicoPorID(s, orden->getIdMecanico());
    cout << "\n================ ORDEN DE SERVICIO #" << orden->getId()
         << " ================\n"
         << "Estado: " << orden->getEstado()
         << " | Apertura: " << orden->getFechaApertura();
    if (orden->getFechaCierre()[0] != '\0') {
        cout << " | Cierre: " << orden->getFechaCierre();
    }
    cout << '\n';
    if (vehiculo != nullptr) {
        cout << "Vehículo: " << vehiculo->getPlaca() << " - " << vehiculo->getMarca()
             << " " << vehiculo->getModelo() << " (" << orden->getKilometrajeIngreso()
             << " km)\nDueño: " << vehiculo->getNombrePropietario() << '\n';
    }
    if (mecanico != nullptr) {
        cout << "Mecánico: " << mecanico->getNombre() << " ("
             << mecanico->getEspecialidad() << ")\n";
    }
    cout << "Falla: " << orden->getDescripcionFalla() << '\n'
         << left << setw(16) << "Código" << setw(32) << "Repuesto"
         << right << setw(7) << "Cant." << setw(12) << "P. unit."
         << setw(12) << "Total" << '\n';
    float totalRepuestos = 0;
    for (int i = 0; i < orden->getNumDetalles(); ++i) {
        const DetalleOrden& detalle = orden->getDetalle(i);
        Repuesto* r = buscarRepuestoPorID(s, detalle.getIdRepuesto());
        float parcial =
            detalle.getCantidad() * detalle.getPrecioUnitario();
        totalRepuestos += parcial;
        cout << left << setw(16) << (r == nullptr ? "NO DISPONIBLE" : r->getCodigo())
             << setw(32) << (r == nullptr ? "Repuesto eliminado" : r->getNombre())
             << right << setw(7) << detalle.getCantidad() << setw(12)
             << fixed << setprecision(2) << detalle.getPrecioUnitario()
             << setw(12) << parcial << '\n';
    }
    cout << "Repuestos:   " << fixed << setprecision(2) << totalRepuestos
         << "\nMano de obra: " << orden->getManoObra()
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
        Vehiculo* v = buscarVehiculoPorID(s, lista[i]->getIdVehiculo());
        Mecanico* m = buscarMecanicoPorID(s, lista[i]->getIdMecanico());
        cout << left << setw(8) << lista[i]->getId() << setw(14) << lista[i]->getEstado()
             << setw(12) << lista[i]->getFechaApertura()
             << setw(12) << (v == nullptr ? "N/D" : v->getPlaca())
             << setw(24) << (m == nullptr ? "N/D" : m->getNombre())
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
    if (falla.empty() ||
        falla.size() >= OrdenServicio::capacidadMaximaDescripcion()) {
        cout << "ERROR: La falla no puede estar vacía ni superar 199 caracteres.\n";
        return;
    }
    if (!leerEntero("Kilometraje de ingreso: ", kilometraje)) {
        return;
    }
    OrdenServicio* abierta = buscarOrdenAbiertaPorVehiculo(s, idVehiculo);
    if (abierta != nullptr) {
        cout << "ERROR: El vehículo '" << vehiculo->getPlaca()
             << "' ya tiene la orden #" << abierta->getId() << " ABIERTA.\n";
        return;
    }
    int abiertas = contarOrdenesAbiertasMecanico(s, idMecanico);
    if (abiertas >= 3) {
        cout << "ERROR: El mecánico '" << mecanico->getNombre() << "' ya tiene "
             << abiertas << " órdenes abiertas.\n";
        return;
    }
    if (kilometraje < vehiculo->getKilometraje()) {
        cout << "ERROR: El kilometraje de ingreso no puede ser menor al último "
                "registrado (" << vehiculo->getKilometraje() << ").\n";
        return;
    }
    if (!confirmar("abrir una orden para " + string(vehiculo->getPlaca()))) {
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
    cout << "Orden #" << orden->getId() << " para " << vehiculo->getPlaca()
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
             << repuesto->getCodigo() << " - " << repuesto->getNombre()
             << " a la orden #" << orden->getId() << ". Stock restante: "
             << repuesto->getStock() << ".\n";
    } else if (r == STOCK_INSUFICIENTE && repuesto != nullptr) {
        cout << "ERROR: Stock insuficiente de '" << repuesto->getNombre()
             << "'. Disponible: " << repuesto->getStock()
             << ", solicitado: " << cantidad << ".\n";
    } else if (r == ESTADO_INVALIDO && orden != nullptr) {
        cout << "ERROR: La orden #" << orden->getId() << " está " << orden->getEstado()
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
        cout << "Línea completa de " << repuesto->getCodigo() << " - "
             << repuesto->getNombre() << " retirada de la orden #" << orden->getId()
             << "; unidades devueltas al inventario.\n";
    } else if (r == ESTADO_INVALIDO && orden != nullptr) {
        cout << "ERROR: La orden #" << orden->getId() << " está " << orden->getEstado()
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
    if (orden->getNumDetalles() == 0 && manoObra == 0) {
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
    limpiarTerminal();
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
        limpiarTerminal();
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

const char* ARCHIVO_BINARIO = "taller.bin";
const uint32_t VERSION_BINARIO = 1;
const uint32_t MAX_REGISTROS_BINARIOS = 100000;

bool escribirEnteroBinario(ostream& archivo, int valor) {
    int32_t dato = static_cast<int32_t>(valor);
    return static_cast<bool>(
        archivo.write(reinterpret_cast<const char*>(&dato), sizeof(dato)));
}

bool leerEnteroBinario(istream& archivo, int& valor) {
    int32_t dato;
    if (!archivo.read(reinterpret_cast<char*>(&dato), sizeof(dato))) {
        return false;
    }
    valor = static_cast<int>(dato);
    return true;
}

bool escribirFlotanteBinario(ostream& archivo, float valor) {
    return static_cast<bool>(
        archivo.write(reinterpret_cast<const char*>(&valor), sizeof(valor)));
}

bool leerFlotanteBinario(istream& archivo, float& valor) {
    return static_cast<bool>(
        archivo.read(reinterpret_cast<char*>(&valor), sizeof(valor)));
}

bool escribirTextoBinario(ostream& archivo, const char* texto) {
    uint32_t longitud = static_cast<uint32_t>(strlen(texto));
    if (!archivo.write(reinterpret_cast<const char*>(&longitud), sizeof(longitud))) {
        return false;
    }
    return longitud == 0 ||
           static_cast<bool>(archivo.write(texto, longitud));
}

bool leerTextoBinario(istream& archivo, string& texto, size_t capacidad) {
    uint32_t longitud;
    if (!archivo.read(reinterpret_cast<char*>(&longitud), sizeof(longitud)) ||
        longitud >= capacidad) {
        return false;
    }
    string temporal(longitud, '\0');
    if (longitud > 0 &&
        !archivo.read(&temporal[0], static_cast<streamsize>(longitud))) {
        return false;
    }
    texto.swap(temporal);
    return true;
}

bool leerCantidadBinaria(istream& archivo, int& cantidad) {
    uint32_t dato;
    if (!archivo.read(reinterpret_cast<char*>(&dato), sizeof(dato)) ||
        dato > MAX_REGISTROS_BINARIOS) {
        return false;
    }
    cantidad = static_cast<int>(dato);
    return true;
}

bool guardarVehiculoBinario(ostream& archivo, const Vehiculo& v) {
    return escribirEnteroBinario(archivo, v.getId()) &&
           escribirTextoBinario(archivo, v.getPlaca()) &&
           escribirTextoBinario(archivo, v.getMarca()) &&
           escribirTextoBinario(archivo, v.getModelo()) &&
           escribirEnteroBinario(archivo, v.getAnio()) &&
           escribirEnteroBinario(archivo, v.getKilometraje()) &&
           escribirTextoBinario(archivo, v.getNombrePropietario()) &&
           escribirTextoBinario(archivo, v.getCedulaPropietario()) &&
           escribirTextoBinario(archivo, v.getTelefonoPropietario()) &&
           escribirTextoBinario(archivo, v.getFechaRegistro());
}

bool cargarVehiculoBinario(istream& archivo, Vehiculo& v) {
    int id, anio, kilometraje;
    string placa, marca, modelo, propietario, cedula, telefono, fecha;
    if (!leerEnteroBinario(archivo, id) ||
        !leerTextoBinario(archivo, placa, 10) ||
        !leerTextoBinario(archivo, marca, 50) ||
        !leerTextoBinario(archivo, modelo, 50) ||
        !leerEnteroBinario(archivo, anio) ||
        !leerEnteroBinario(archivo, kilometraje) ||
        !leerTextoBinario(archivo, propietario, 100) ||
        !leerTextoBinario(archivo, cedula, 20) ||
        !leerTextoBinario(archivo, telefono, 20) ||
        !leerTextoBinario(archivo, fecha, 11) ||
        id <= 0 || !placaValida(placa.c_str()) ||
        !textoNoVacio(marca.c_str()) || !textoNoVacio(modelo.c_str()) ||
        anio < 1950 || anio > 2027 ||
        !textoNoVacio(propietario.c_str()) ||
        !cedulaValida(cedula.c_str()) ||
        !textoNoVacio(telefono.c_str()) || kilometraje < 0) {
        return false;
    }
    v.setId(id);
    v.setPlaca(placa.c_str());
    v.setMarca(marca.c_str());
    v.setModelo(modelo.c_str());
    v.setAnio(anio);
    v.setKilometraje(kilometraje);
    v.setNombrePropietario(propietario.c_str());
    v.setCedulaPropietario(cedula.c_str());
    v.setTelefonoPropietario(telefono.c_str());
    v.setFechaRegistro(fecha.c_str());
    return true;
}

bool guardarMecanicoBinario(ostream& archivo, const Mecanico& m) {
    return escribirEnteroBinario(archivo, m.getId()) &&
           escribirTextoBinario(archivo, m.getNombre()) &&
           escribirTextoBinario(archivo, m.getCedula()) &&
           escribirTextoBinario(archivo, m.getEspecialidad()) &&
           escribirTextoBinario(archivo, m.getFechaIngreso());
}

bool cargarMecanicoBinario(istream& archivo, Mecanico& m) {
    int id;
    string nombre, cedula, especialidad, fecha;
    if (!leerEnteroBinario(archivo, id) ||
        !leerTextoBinario(archivo, nombre, 100) ||
        !leerTextoBinario(archivo, cedula, 20) ||
        !leerTextoBinario(archivo, especialidad, 20) ||
        !leerTextoBinario(archivo, fecha, 11) || id <= 0 ||
        !textoNoVacio(nombre.c_str()) || !cedulaValida(cedula.c_str()) ||
        !especialidadValida(especialidad.c_str())) {
        return false;
    }
    m.setId(id);
    m.setNombre(nombre.c_str());
    m.setCedula(cedula.c_str());
    m.setEspecialidad(especialidad.c_str());
    m.setFechaIngreso(fecha.c_str());
    return true;
}

bool guardarRepuestoBinario(ostream& archivo, const Repuesto& r) {
    return escribirEnteroBinario(archivo, r.getId()) &&
           escribirTextoBinario(archivo, r.getCodigo()) &&
           escribirTextoBinario(archivo, r.getNombre()) &&
           escribirTextoBinario(archivo, r.getMarca()) &&
           escribirFlotanteBinario(archivo, r.getPrecio()) &&
           escribirEnteroBinario(archivo, r.getStock()) &&
           escribirEnteroBinario(archivo, r.getStockMinimo()) &&
           escribirTextoBinario(archivo, r.getFechaRegistro());
}

bool cargarRepuestoBinario(istream& archivo, Repuesto& r) {
    int id, stock, stockMinimo;
    float precio;
    string codigo, nombre, marca, fecha;
    if (!leerEnteroBinario(archivo, id) ||
        !leerTextoBinario(archivo, codigo, 20) ||
        !leerTextoBinario(archivo, nombre, 100) ||
        !leerTextoBinario(archivo, marca, 50) ||
        !leerFlotanteBinario(archivo, precio) ||
        !leerEnteroBinario(archivo, stock) ||
        !leerEnteroBinario(archivo, stockMinimo) ||
        !leerTextoBinario(archivo, fecha, 11) || id <= 0 ||
        !textoNoVacio(codigo.c_str()) || !textoNoVacio(nombre.c_str()) ||
        !textoNoVacio(marca.c_str()) || !isfinite(precio) || precio <= 0 ||
        stock < 0 || stockMinimo < 0) {
        return false;
    }
    r.setId(id);
    r.setCodigo(codigo.c_str());
    r.setNombre(nombre.c_str());
    r.setMarca(marca.c_str());
    r.setPrecio(precio);
    r.setStock(stock);
    r.setStockMinimo(stockMinimo);
    r.setFechaRegistro(fecha.c_str());
    return true;
}

bool guardarOrdenBinaria(ostream& archivo, const OrdenServicio& o) {
    if (!escribirEnteroBinario(archivo, o.getId()) ||
        !escribirEnteroBinario(archivo, o.getIdVehiculo()) ||
        !escribirEnteroBinario(archivo, o.getIdMecanico()) ||
        !escribirTextoBinario(archivo, o.getFechaApertura()) ||
        !escribirTextoBinario(archivo, o.getFechaCierre()) ||
        !escribirTextoBinario(archivo, o.getEstado()) ||
        !escribirTextoBinario(archivo, o.getDescripcionFalla()) ||
        !escribirEnteroBinario(archivo, o.getKilometrajeIngreso()) ||
        !escribirFlotanteBinario(archivo, o.getManoObra()) ||
        o.getNumDetalles() < 0 ||
        static_cast<uint32_t>(o.getNumDetalles()) > MAX_REGISTROS_BINARIOS) {
        return false;
    }
    uint32_t cantidad = static_cast<uint32_t>(o.getNumDetalles());
    if (!archivo.write(reinterpret_cast<const char*>(&cantidad), sizeof(cantidad))) {
        return false;
    }
    for (int i = 0; i < o.getNumDetalles(); ++i) {
        const DetalleOrden& d = o.getDetalle(i);
        if (!escribirEnteroBinario(archivo, d.getIdRepuesto()) ||
            !escribirEnteroBinario(archivo, d.getCantidad()) ||
            !escribirFlotanteBinario(archivo, d.getPrecioUnitario())) {
            return false;
        }
    }
    return true;
}

bool cargarOrdenBinaria(istream& archivo, OrdenServicio& o) {
    int id, idVehiculo, idMecanico, kilometraje;
    float manoObra;
    int cantidadDetalles;
    string apertura, cierre, estado, falla;
    if (!leerEnteroBinario(archivo, id) ||
        !leerEnteroBinario(archivo, idVehiculo) ||
        !leerEnteroBinario(archivo, idMecanico) ||
        !leerTextoBinario(archivo, apertura, 11) ||
        !leerTextoBinario(archivo, cierre, 11) ||
        !leerTextoBinario(archivo, estado, 12) ||
        !leerTextoBinario(archivo, falla, OrdenServicio::capacidadMaximaDescripcion()) ||
        !leerEnteroBinario(archivo, kilometraje) ||
        !leerFlotanteBinario(archivo, manoObra) ||
        !leerCantidadBinaria(archivo, cantidadDetalles) ||
        id <= 0 || idVehiculo <= 0 || idMecanico <= 0 || kilometraje < 0 ||
        !isfinite(manoObra) || manoObra < 0 ||
        (estado != "ABIERTA" && estado != "CERRADA" && estado != "ANULADA") ||
        falla.empty()) {
        return false;
    }

    int capacidad = cantidadDetalles < 2 ? 2 : cantidadDetalles;
    if (!o.reservarDetalles(capacidad)) {
        return false;
    }
    for (int i = 0; i < cantidadDetalles; ++i) {
        int idRepuesto, cantidad;
        float precio;
        if (!leerEnteroBinario(archivo, idRepuesto) ||
            !leerEnteroBinario(archivo, cantidad) ||
            !leerFlotanteBinario(archivo, precio) || idRepuesto <= 0 ||
            cantidad <= 0 || !isfinite(precio) || precio <= 0) {
            return false;
        }
        if (!o.agregarDetalle(DetalleOrden(idRepuesto, cantidad, precio))) {
            return false;
        }
    }
    o.setId(id);
    o.setIdVehiculo(idVehiculo);
    o.setIdMecanico(idMecanico);
    o.setFechaApertura(apertura.c_str());
    o.setFechaCierre(cierre.c_str());
    o.setEstado(estado.c_str());
    o.setDescripcionFalla(falla.c_str());
    o.setKilometrajeIngreso(kilometraje);
    o.setManoObra(manoObra);
    return true;
}

bool guardarSistemaBinario(const SistemaTaller* s) {
    if (s == nullptr || s->numVehiculos < 0 || s->numMecanicos < 0 ||
        s->numRepuestos < 0 || s->numOrdenes < 0 ||
        s->numVehiculos > s->capacidadVehiculos ||
        s->numMecanicos > s->capacidadMecanicos ||
        s->numRepuestos > s->capacidadRepuestos ||
        s->numOrdenes > s->capacidadOrdenes ||
        s->numVehiculos > static_cast<int>(MAX_REGISTROS_BINARIOS) ||
        s->numMecanicos > static_cast<int>(MAX_REGISTROS_BINARIOS) ||
        s->numRepuestos > static_cast<int>(MAX_REGISTROS_BINARIOS) ||
        s->numOrdenes > static_cast<int>(MAX_REGISTROS_BINARIOS) ||
        (s->numVehiculos > 0 && s->vehiculos == nullptr) ||
        (s->numMecanicos > 0 && s->mecanicos == nullptr) ||
        (s->numRepuestos > 0 && s->repuestos == nullptr) ||
        (s->numOrdenes > 0 && s->ordenes == nullptr)) {
        cerr << "ERROR: El estado del sistema no es válido para guardarlo.\n";
        return false;
    }
    ofstream archivo(ARCHIVO_BINARIO, ios::binary | ios::trunc);
    if (!archivo) {
        cerr << "ERROR: No se pudo abrir " << ARCHIVO_BINARIO
             << " para escritura.\n";
        return false;
    }

    const char firma[8] = {'T', 'A', 'L', 'L', 'E', 'R', 'B', '1'};
    uint32_t cantidades[4] = {
        static_cast<uint32_t>(s->numVehiculos),
        static_cast<uint32_t>(s->numMecanicos),
        static_cast<uint32_t>(s->numRepuestos),
        static_cast<uint32_t>(s->numOrdenes)
    };
    bool correcto =
        static_cast<bool>(archivo.write(firma, sizeof(firma))) &&
        static_cast<bool>(archivo.write(
            reinterpret_cast<const char*>(&VERSION_BINARIO),
            sizeof(VERSION_BINARIO))) &&
        escribirTextoBinario(archivo, s->taller.getNombre()) &&
        escribirTextoBinario(archivo, s->taller.getRif()) &&
        escribirTextoBinario(archivo, s->taller.getDireccion()) &&
        escribirTextoBinario(archivo, s->taller.getTelefono()) &&
        static_cast<bool>(archivo.write(
            reinterpret_cast<const char*>(cantidades), sizeof(cantidades))) &&
        escribirEnteroBinario(archivo, s->siguienteIdVehiculo) &&
        escribirEnteroBinario(archivo, s->siguienteIdMecanico) &&
        escribirEnteroBinario(archivo, s->siguienteIdRepuesto) &&
        escribirEnteroBinario(archivo, s->siguienteIdOrden);

    for (int i = 0; correcto && i < s->numVehiculos; ++i) {
        correcto = guardarVehiculoBinario(archivo, s->vehiculos[i]);
    }
    for (int i = 0; correcto && i < s->numMecanicos; ++i) {
        correcto = guardarMecanicoBinario(archivo, s->mecanicos[i]);
    }
    for (int i = 0; correcto && i < s->numRepuestos; ++i) {
        correcto = guardarRepuestoBinario(archivo, s->repuestos[i]);
    }
    for (int i = 0; correcto && i < s->numOrdenes; ++i) {
        correcto = guardarOrdenBinaria(archivo, s->ordenes[i]);
    }

    archivo.close();
    if (!correcto || !archivo) {
        cerr << "ERROR: No se pudo guardar el archivo binario completo.\n";
        return false;
    }
    return true;
}

bool cargarSistemaBinario(SistemaTaller* s) {
    errno = 0;
    ifstream archivo(ARCHIVO_BINARIO, ios::binary);
    if (!archivo) {
        if (errno == ENOENT) {
            return true;
        }
        cerr << "ERROR: No se pudo abrir " << ARCHIVO_BINARIO
             << " para lectura.\n";
        return false;
    }

    const char firmaEsperada[8] = {'T', 'A', 'L', 'L', 'E', 'R', 'B', '1'};
    char firma[8];
    uint32_t version;
    Taller taller;
    string nombreTaller, rifTaller, direccionTaller, telefonoTaller;
    uint32_t cantidades[4];
    int siguienteIdVehiculo, siguienteIdMecanico;
    int siguienteIdRepuesto, siguienteIdOrden;
    if (!archivo.read(firma, sizeof(firma)) ||
        memcmp(firma, firmaEsperada, sizeof(firma)) != 0 ||
        !archivo.read(reinterpret_cast<char*>(&version), sizeof(version)) ||
        version != VERSION_BINARIO ||
        !leerTextoBinario(archivo, nombreTaller, 100) ||
        !leerTextoBinario(archivo, rifTaller, 20) ||
        !leerTextoBinario(archivo, direccionTaller, 200) ||
        !leerTextoBinario(archivo, telefonoTaller, 20) ||
        !archivo.read(reinterpret_cast<char*>(cantidades), sizeof(cantidades)) ||
        cantidades[0] > MAX_REGISTROS_BINARIOS ||
        cantidades[1] > MAX_REGISTROS_BINARIOS ||
        cantidades[2] > MAX_REGISTROS_BINARIOS ||
        cantidades[3] > MAX_REGISTROS_BINARIOS ||
        !leerEnteroBinario(archivo, siguienteIdVehiculo) ||
        !leerEnteroBinario(archivo, siguienteIdMecanico) ||
        !leerEnteroBinario(archivo, siguienteIdRepuesto) ||
        !leerEnteroBinario(archivo, siguienteIdOrden) ||
        siguienteIdVehiculo <= 0 || siguienteIdMecanico <= 0 ||
        siguienteIdRepuesto <= 0 || siguienteIdOrden <= 0) {
        cerr << "ERROR: El archivo binario no tiene un formato válido.\n";
        return false;
    }
    taller.setNombre(nombreTaller.c_str());
    taller.setRif(rifTaller.c_str());
    taller.setDireccion(direccionTaller.c_str());
    taller.setTelefono(telefonoTaller.c_str());

    SistemaTaller temporal;
    if (!inicializarSistema(&temporal, taller)) {
        cerr << "ERROR: No hay memoria para cargar el archivo binario.\n";
        return false;
    }
    bool correcto = true;
    for (uint32_t i = 0; correcto && i < cantidades[0]; ++i) {
        Vehiculo dato;
        if (!cargarVehiculoBinario(archivo, dato) ||
            (temporal.numVehiculos == temporal.capacidadVehiculos &&
             !ampliarVehiculos(&temporal))) {
            correcto = false;
        } else {
            temporal.vehiculos[temporal.numVehiculos++] = dato;
        }
    }
    for (uint32_t i = 0; correcto && i < cantidades[1]; ++i) {
        Mecanico dato;
        if (!cargarMecanicoBinario(archivo, dato) ||
            (temporal.numMecanicos == temporal.capacidadMecanicos &&
             !ampliarMecanicos(&temporal))) {
            correcto = false;
        } else {
            temporal.mecanicos[temporal.numMecanicos++] = dato;
        }
    }
    for (uint32_t i = 0; correcto && i < cantidades[2]; ++i) {
        Repuesto dato;
        if (!cargarRepuestoBinario(archivo, dato) ||
            (temporal.numRepuestos == temporal.capacidadRepuestos &&
             !ampliarRepuestos(&temporal))) {
            correcto = false;
        } else {
            temporal.repuestos[temporal.numRepuestos++] = dato;
        }
    }
    for (uint32_t i = 0; correcto && i < cantidades[3]; ++i) {
        OrdenServicio dato;
        if (!cargarOrdenBinaria(archivo, dato)) {
            correcto = false;
            continue;
        }
        if (temporal.numOrdenes == temporal.capacidadOrdenes &&
            !ampliarOrdenes(&temporal)) {
            correcto = false;
            continue;
        }
        temporal.ordenes[temporal.numOrdenes++] = std::move(dato);
    }

    if (correcto && archivo.peek() != char_traits<char>::eof()) {
        correcto = false;
    }
    if (correcto) {
        int maxIdVehiculo = 0;
        int maxIdMecanico = 0;
        int maxIdRepuesto = 0;
        int maxIdOrden = 0;
        for (int i = 0; correcto && i < temporal.numVehiculos; ++i) {
            const Vehiculo& actual = temporal.vehiculos[i];
            if (actual.getId() > maxIdVehiculo) {
                maxIdVehiculo = actual.getId();
            }
            for (int j = 0; j < i; ++j) {
                if (actual.getId() == temporal.vehiculos[j].getId() ||
                    strcmp(actual.getPlaca(),
                           temporal.vehiculos[j].getPlaca()) == 0) {
                    correcto = false;
                    break;
                }
            }
        }
        for (int i = 0; correcto && i < temporal.numMecanicos; ++i) {
            const Mecanico& actual = temporal.mecanicos[i];
            if (actual.getId() > maxIdMecanico) {
                maxIdMecanico = actual.getId();
            }
            for (int j = 0; j < i; ++j) {
                if (actual.getId() == temporal.mecanicos[j].getId() ||
                    strcmp(actual.getCedula(),
                           temporal.mecanicos[j].getCedula()) == 0) {
                    correcto = false;
                    break;
                }
            }
        }
        for (int i = 0; correcto && i < temporal.numRepuestos; ++i) {
            const Repuesto& actual = temporal.repuestos[i];
            if (actual.getId() > maxIdRepuesto) {
                maxIdRepuesto = actual.getId();
            }
            for (int j = 0; j < i; ++j) {
                if (actual.getId() == temporal.repuestos[j].getId() ||
                    strcmp(actual.getCodigo(),
                           temporal.repuestos[j].getCodigo()) == 0) {
                    correcto = false;
                    break;
                }
            }
        }
        for (int i = 0; correcto && i < temporal.numOrdenes; ++i) {
            OrdenServicio& orden = temporal.ordenes[i];
            if (orden.getId() > maxIdOrden) {
                maxIdOrden = orden.getId();
            }
            correcto = buscarVehiculoPorID(&temporal, orden.getIdVehiculo()) != nullptr &&
                       buscarMecanicoPorID(&temporal, orden.getIdMecanico()) != nullptr;
            for (int j = 0; correcto && j < i; ++j) {
                correcto = orden.getId() != temporal.ordenes[j].getId();
            }
            for (int j = 0; correcto && j < orden.getNumDetalles(); ++j) {
                correcto = buscarRepuestoPorID(
                    &temporal, orden.getDetalle(j).getIdRepuesto()) != nullptr;
            }
        }
        correcto = correcto &&
                   siguienteIdVehiculo > maxIdVehiculo &&
                   siguienteIdMecanico > maxIdMecanico &&
                   siguienteIdRepuesto > maxIdRepuesto &&
                   siguienteIdOrden > maxIdOrden;
    }
    if (!correcto) {
        liberarSistema(&temporal);
        cerr << "ERROR: El archivo binario está incompleto o contiene datos inválidos.\n";
        return false;
    }

    temporal.siguienteIdVehiculo = siguienteIdVehiculo;
    temporal.siguienteIdMecanico = siguienteIdMecanico;
    temporal.siguienteIdRepuesto = siguienteIdRepuesto;
    temporal.siguienteIdOrden = siguienteIdOrden;
    liberarSistema(s);
    *s = temporal;
    cout << "Datos cargados desde " << ARCHIVO_BINARIO << ".\n";
    return true;
}

string recortarCSV(string texto) {
    size_t inicio = 0;
    while (inicio < texto.size() &&
           isspace(static_cast<unsigned char>(texto[inicio]))) {
        ++inicio;
    }
    size_t fin = texto.size();
    while (fin > inicio &&
           isspace(static_cast<unsigned char>(texto[fin - 1]))) {
        --fin;
    }
    return texto.substr(inicio, fin - inicio);
}

vector<string> separarCSV(const string& linea) {
    vector<string> campos;
    string actual;
    bool comillas = false;
    for (size_t i = 0; i < linea.size(); ++i) {
        char caracter = linea[i];
        if (caracter == '"' ) {
            if (comillas && i + 1 < linea.size() && linea[i + 1] == '"') {
                actual += '"';
                ++i;
            } else {
                comillas = !comillas;
            }
        } else if (caracter == ',' && !comillas) {
            campos.push_back(recortarCSV(actual));
            actual.clear();
        } else {
            actual += caracter;
        }
    }
    campos.push_back(recortarCSV(actual));
    return campos;
}

bool enteroCSV(const string& texto, int& valor) {
    if (texto.empty()) {
        return false;
    }
    char* fin = nullptr;
    errno = 0;
    long convertido = strtol(texto.c_str(), &fin, 10);
    if (errno != 0 || fin == texto.c_str() || *fin != '\0' ||
        convertido < INT_MIN || convertido > INT_MAX) {
        return false;
    }
    valor = static_cast<int>(convertido);
    return true;
}

bool flotanteCSV(const string& texto, float& valor) {
    if (texto.empty()) {
        return false;
    }
    istringstream entrada(texto);
    float convertido;
    entrada.imbue(locale::classic());
    if (!(entrada >> convertido) || !entrada.eof() ||
        !isfinite(convertido) || convertido < -FLT_MAX ||
        convertido > FLT_MAX) {
        return false;
    }
    valor = convertido;
    return true;
}

bool cargarVehiculosCSV(SistemaTaller* s, const char* ruta) {
    ifstream archivo(ruta);
    if (!archivo) {
        return false;
    }
    string linea;
    getline(archivo, linea);
    int cargados = 0;
    while (getline(archivo, linea)) {
        if (recortarCSV(linea).empty()) {
            continue;
        }
        vector<string> c = separarCSV(linea);
        if (c.size() != 10) {
            archivo.close();
            cerr << "ERROR: Formato invalido en " << ruta << ".\n";
            return false;
        }
        int id, anio, kilometraje;
        if (!enteroCSV(c[0], id) || !enteroCSV(c[4], anio) ||
            !enteroCSV(c[5], kilometraje)) {
            cerr << "ERROR: Datos numericos invalidos en " << ruta << ".\n";
            return false;
        }
        Vehiculo v;
        v.setId(id);
        v.setPlaca(c[1].c_str());
        v.setMarca(c[2].c_str());
        v.setModelo(c[3].c_str());
        v.setAnio(anio);
        v.setKilometraje(kilometraje);
        v.setNombrePropietario(c[6].c_str());
        v.setCedulaPropietario(c[7].c_str());
        v.setTelefonoPropietario(c[8].c_str());
        v.setFechaRegistro(c[9].c_str());
        if (!placaValida(v.getPlaca()) || !textoNoVacio(v.getMarca()) ||
            !textoNoVacio(v.getModelo()) || anio < 1950 || anio > 2027 ||
            !textoNoVacio(v.getNombrePropietario()) ||
            !cedulaValida(v.getCedulaPropietario()) ||
            !textoNoVacio(v.getTelefonoPropietario()) || kilometraje < 0 ||
            buscarVehiculoPorPlaca(s, v.getPlaca()) != nullptr) {
            cerr << "ERROR: Vehiculo invalido o duplicado en " << ruta << ".\n";
            return false;
        }
        if (s->numVehiculos == s->capacidadVehiculos && !ampliarVehiculos(s)) {
            return false;
        }
        s->vehiculos[s->numVehiculos++] = v;
        if (id >= s->siguienteIdVehiculo) {
            s->siguienteIdVehiculo = id + 1;
        }
        ++cargados;
    }
    cout << cargados << " vehículos cargados desde vehiculos.csv.\n";
    return true;
}

bool cargarMecanicosCSV(SistemaTaller* s, const char* ruta) {
    ifstream archivo(ruta);
    if (!archivo) {
        return false;
    }
    string linea;
    getline(archivo, linea);
    int cargados = 0;
    while (getline(archivo, linea)) {
        if (recortarCSV(linea).empty()) {
            continue;
        }
        vector<string> c = separarCSV(linea);
        if (c.size() != 5) {
            cerr << "ERROR: Formato invalido en " << ruta << ".\n";
            return false;
        }
        int id;
        if (!enteroCSV(c[0], id)) {
            cerr << "ERROR: ID invalido en " << ruta << ".\n";
            return false;
        }
        Mecanico m;
        m.setId(id);
        m.setNombre(c[1].c_str());
        m.setCedula(c[2].c_str());
        m.setEspecialidad(c[3].c_str());
        m.setFechaIngreso(c[4].c_str());
        if (id <= 0 || !textoNoVacio(m.getNombre()) ||
            !cedulaValida(m.getCedula()) ||
            !especialidadValida(m.getEspecialidad()) ||
            buscarMecanicoPorCedula(s, m.getCedula()) != nullptr) {
            cerr << "ERROR: Mecanico invalido o duplicado en " << ruta << ".\n";
            return false;
        }
        if (s->numMecanicos == s->capacidadMecanicos && !ampliarMecanicos(s)) {
            return false;
        }
        s->mecanicos[s->numMecanicos++] = m;
        if (id >= s->siguienteIdMecanico) {
            s->siguienteIdMecanico = id + 1;
        }
        ++cargados;
    }
    cout << cargados << " mecánicos cargados desde mecanicos.csv.\n";
    return true;
}

bool cargarRepuestosCSV(SistemaTaller* s, const char* ruta) {
    ifstream archivo(ruta);
    if (!archivo) {
        return false;
    }
    string linea;
    getline(archivo, linea);
    int cargados = 0;
    while (getline(archivo, linea)) {
        if (recortarCSV(linea).empty()) {
            continue;
        }
        vector<string> c = separarCSV(linea);
        if (c.size() != 8) {
            cerr << "ERROR: Formato invalido en " << ruta << ".\n";
            return false;
        }
        int id, stock, stockMinimo;
        float precio;
        if (!enteroCSV(c[0], id) || !flotanteCSV(c[4], precio) ||
            !enteroCSV(c[5], stock) || !enteroCSV(c[6], stockMinimo)) {
            cerr << "ERROR: Datos numericos invalidos en " << ruta
                 << " (fila: " << linea << ").\n";
            return false;
        }
        Repuesto r;
        r.setId(id);
        r.setCodigo(c[1].c_str());
        r.setNombre(c[2].c_str());
        r.setMarca(c[3].c_str());
        r.setPrecio(precio);
        r.setStock(stock);
        r.setStockMinimo(stockMinimo);
        r.setFechaRegistro(c[7].c_str());
        if (id <= 0 || !textoNoVacio(r.getCodigo()) ||
            !textoNoVacio(r.getNombre()) || !textoNoVacio(r.getMarca()) ||
            !isfinite(r.getPrecio()) || r.getPrecio() <= 0 ||
            r.getStock() < 0 || r.getStockMinimo() < 0 ||
            buscarRepuestoPorCodigo(s, r.getCodigo()) != nullptr) {
            cerr << "ERROR: Repuesto invalido o duplicado en " << ruta << ".\n";
            return false;
        }
        if (s->numRepuestos == s->capacidadRepuestos && !ampliarRepuestos(s)) {
            return false;
        }
        s->repuestos[s->numRepuestos++] = r;
        if (id >= s->siguienteIdRepuesto) {
            s->siguienteIdRepuesto = id + 1;
        }
        ++cargados;
    }
    cout << cargados << " repuestos cargados desde repuestos.csv.\n";
    return true;
}

bool cargarDatosDesdeCSV(SistemaTaller* s) {
    if (s == nullptr ||
        (s->numVehiculos != 0 || s->numMecanicos != 0 ||
         s->numRepuestos != 0 || s->numOrdenes != 0)) {
        cout << "No se cargaron los CSV: el sistema ya tiene datos registrados.\n";
        return false;
    }

    auto buscarCSV = [](const char* nombre) -> string {
        string candidata = string("Datos\\") + nombre;
        ifstream prueba(candidata);
        if (prueba) {
            return candidata;
        }
        candidata = string("Proyecto 1\\Datos\\") + nombre;
        prueba.close();
        prueba.open(candidata);
        if (prueba) {
            return candidata;
        }
        candidata = string("..\\Proyecto 1\\Datos\\") + nombre;
        prueba.close();
        prueba.open(candidata);
        if (prueba) {
            return candidata;
        }
        return "";
    };

    string rutaVehiculos = buscarCSV("vehiculos.csv");
    string rutaMecanicos = buscarCSV("mecanicos.csv");
    string rutaRepuestos = buscarCSV("repuestos.csv");
    if (rutaVehiculos.empty() || rutaMecanicos.empty() || rutaRepuestos.empty()) {
        cerr << "ERROR: No se encontraron los archivos CSV en la carpeta Datos.\n";
        cerr << "Copie vehiculos.csv, mecanicos.csv y repuestos.csv junto al ejecutable.\n";
        return false;
    }

    bool completo = true;
    completo = cargarVehiculosCSV(s, rutaVehiculos.c_str()) && completo;
    completo = cargarMecanicosCSV(s, rutaMecanicos.c_str()) && completo;
    completo = cargarRepuestosCSV(s, rutaRepuestos.c_str()) && completo;
    if (!completo) {
        cerr << "ADVERTENCIA: Los datos CSV no se cargaron completos.\n";
    }
    return completo;
}

int main() {
    if (setlocale(LC_ALL, ".1252") == nullptr) {
        cerr << "ERROR: No fue posible configurar la locale Windows-1252.\n";
        return 1;
    }

    Taller taller;
    taller.setNombre("Autoservicio El Lago");
    taller.setRif("J-00000000-0");
    taller.setDireccion("Dirección pendiente de configurar");
    taller.setTelefono("Teléfono pendiente");

    SistemaTaller sistema = {};
    if (!inicializarSistema(&sistema, taller)) {
        cerr << "ERROR: No fue posible reservar la memoria inicial del sistema.\n";
        return 1;
    }
    if (!cargarSistemaBinario(&sistema)) {
        liberarSistema(&sistema);
        return 1;
    }

    bool salir = false;
    while (!salir) {
        cout << "\n============================================\n"
             << "   SISTEMA DE GESTIÓN DE TALLER MECÁNICO\n"
             << "   Taller: " << sistema.taller.getNombre() << '\n'
             << "============================================\n"
             << "1. Gestión de vehículos\n"
             << "2. Gestión de mecánicos\n"
             << "3. Inventario de repuestos\n"
             << "4. Órdenes de servicio\n"
             << "8. Cargar datos desde CSV\n"
             << "0. Salir\n";
        int opcion;
        if (!leerEntero("Seleccione una opción: ", opcion)) {
            break;
        }
        limpiarTerminal();
        switch (opcion) {
            case 1: menuVehiculos(&sistema); break;
            case 2: menuMecanicos(&sistema); break;
            case 3: menuInventario(&sistema); break;
            case 4: menuOrdenes(&sistema); break;
            case 8: cargarDatosDesdeCSV(&sistema); break;
            case 0:
                if (confirmar("salir del programa y guardar los datos")) {
                    salir = true;
                }
                break;
            default:
                cout << "Opción inválida.\n";
        }
    }

    bool guardado = guardarSistemaBinario(&sistema);
    if (guardado) {
        cout << "Datos guardados en " << ARCHIVO_BINARIO << ".\n";
    }
    liberarSistema(&sistema);
    cout << "Memoria liberada. Hasta luego.\n";
    return guardado ? 0 : 1;
}