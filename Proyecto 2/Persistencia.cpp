#include "Persistencia.h"
#include <fstream>
#include <filesystem>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <cstring>
#include <limits>

namespace fs = std::filesystem;

static const char* VEHICULOS = "datos/vehiculos.bin";
static const char* MECANICOS = "datos/mecanicos.bin";
static const char* REPUESTOS = "datos/repuestos.bin";
static const char* ORDENES = "datos/ordenes.bin";
static const char* DETALLES = "datos/detalles.bin";
static const char* TALLER = "datos/taller.bin";

namespace Persistencia {

static bool headerValido(const ArchivoHeader& h) {
    return h.cantidadRegistros >= 0 &&
           h.cantidadRegistros < std::numeric_limits<int>::max() &&
           h.proximoID == h.cantidadRegistros + 1 &&
           h.registrosActivos >= 0 &&
           h.registrosActivos <= h.cantidadRegistros &&
           h.version == 1;
}

template<typename T>
static bool calcularPosicion(const ArchivoHeader& h, int id, std::streamoff& posicion) {
    if (!headerValido(h) || id <= 0 || id > h.cantidadRegistros) return false;
    const std::streamoff tamHeader = static_cast<std::streamoff>(sizeof(ArchivoHeader));
    const std::streamoff tamRegistro = static_cast<std::streamoff>(sizeof(T));
    const std::streamoff indice = static_cast<std::streamoff>(id - 1);
    if (indice > (std::numeric_limits<std::streamoff>::max() - tamHeader) / tamRegistro)
        return false;
    posicion = tamHeader + indice * tamRegistro;
    return true;
}

template<typename T>
static bool archivoContieneRegistro(const char* ruta, std::streamoff posicion) {
    std::ifstream f(ruta, std::ios::binary | std::ios::ate);
    return f && f.tellg() >= posicion + static_cast<std::streamoff>(sizeof(T));
}

bool inicializarArchivo(const std::string& ruta, std::size_t tamRegistro) {
    fs::create_directories("datos");
    std::ifstream existe(ruta, std::ios::binary);
    if (existe) {
        ArchivoHeader h;
        existe.seekg(0, std::ios::end);
        const std::streamoff bytes = existe.tellg();
        existe.seekg(0, std::ios::beg);
        existe.read(reinterpret_cast<char*>(&h), sizeof(h));
        if (!existe || bytes < static_cast<std::streamoff>(sizeof(h)) || !headerValido(h))
            return false;
        if (tamRegistro > 0) {
            const std::streamoff esperado =
                static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
                static_cast<std::streamoff>(h.cantidadRegistros) *
                    static_cast<std::streamoff>(tamRegistro);
            return bytes == esperado;
        }
        return true;
    }

    ArchivoHeader h{0, 1, 0, 1};
    std::ofstream archivo(ruta, std::ios::binary | std::ios::trunc);
    if (!archivo) return false;
    archivo.write(reinterpret_cast<const char*>(&h), sizeof(h));
    return static_cast<bool>(archivo);
}

bool leerHeader(const std::string& ruta, ArchivoHeader& h) {
    std::ifstream archivo(ruta, std::ios::binary);
    if (!archivo) return false;
    archivo.seekg(0, std::ios::beg);
    archivo.read(reinterpret_cast<char*>(&h), sizeof(h));
    return static_cast<bool>(archivo);
}

bool actualizarHeader(const std::string& ruta, const ArchivoHeader& h) {
    if (!headerValido(h)) return false;
    std::fstream archivo(ruta, std::ios::binary | std::ios::in | std::ios::out);
    if (!archivo) return false;
    archivo.seekp(0, std::ios::beg);
    archivo.write(reinterpret_cast<const char*>(&h), sizeof(h));
    return static_cast<bool>(archivo);
}

bool inicializarSistemaDeArchivos() {
    bool ok = true;
    const char* archivos[] = {VEHICULOS, MECANICOS, REPUESTOS, ORDENES, DETALLES};
    const std::size_t tamanos[] = {sizeof(Vehiculo), sizeof(Mecanico),
                                   sizeof(Repuesto), sizeof(OrdenServicio),
                                   sizeof(DetalleOrden)};
    for (std::size_t i = 0; i < sizeof(archivos) / sizeof(archivos[0]); ++i) {
        if (!inicializarArchivo(archivos[i], tamanos[i])) ok = false;
    }
    fs::create_directories("datos");
    std::ifstream tallerExiste(TALLER, std::ios::binary);
    if (!tallerExiste) {
        Taller t = {};
        const char* nombre = "Autoservicio El Lago";
        const char* rif = "J-00000000-0";
        const char* direccion = "Direccion pendiente";
        const char* telefono = "0000-0000000";
        std::memcpy(t.nombre, nombre, std::strlen(nombre) + 1);
        std::memcpy(t.rif, rif, std::strlen(rif) + 1);
        std::memcpy(t.direccion, direccion, std::strlen(direccion) + 1);
        std::memcpy(t.telefono, telefono, std::strlen(telefono) + 1);
        t.fechaCreacion = t.fechaUltimaModificacion = std::time(nullptr);
        ok = guardarTaller(t) && ok;
    }
    return ok;
}

template<typename T>
static bool guardarGenerico(const char* ruta, T& r, int& id) {
    ArchivoHeader h;
    if (!leerHeader(ruta, h) || !headerValido(h)) return false;
    const std::streamoff posicion =
        static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
        static_cast<std::streamoff>(h.cantidadRegistros) * sizeof(T);
    std::ifstream existente(ruta, std::ios::binary | std::ios::ate);
    if (!existente ||
        existente.tellg() != posicion) return false;
    r.id = h.proximoID;
    r.eliminado = false;
    r.fechaCreacion = r.fechaUltimaModificacion = std::time(nullptr);
    std::fstream f(ruta, std::ios::binary | std::ios::in | std::ios::out);
    if (!f) return false;
    f.seekp(posicion, std::ios::beg);
    f.write(reinterpret_cast<const char*>(&r), sizeof(T));
    if (!f) return false;
    id = r.id;
    ++h.cantidadRegistros;
    ++h.registrosActivos;
    ++h.proximoID;
    return actualizarHeader(ruta, h);
}

template<typename T>
static bool leerGenerico(const char* ruta, int id, T& r) {
    ArchivoHeader h;
    std::streamoff posicion;
    if (!leerHeader(ruta, h) || !calcularPosicion<T>(h, id, posicion) ||
        !archivoContieneRegistro<T>(ruta, posicion)) return false;
    std::ifstream f(ruta, std::ios::binary);
    if (!f) return false;
    f.seekg(posicion, std::ios::beg);
    f.read(reinterpret_cast<char*>(&r), sizeof(T));
    return static_cast<bool>(f);
}

template<typename T>
static bool sobrescribirGenerico(const char* ruta, const T& registro) {
    ArchivoHeader h;
    std::streamoff posicion;
    if (!leerHeader(ruta, h) || !calcularPosicion<T>(h, registro.id, posicion) ||
        !archivoContieneRegistro<T>(ruta, posicion)) return false;
    T r = registro;
    r.fechaUltimaModificacion = std::time(nullptr);
    std::fstream f(ruta, std::ios::binary | std::ios::in | std::ios::out);
    if (!f) return false;
    f.seekp(posicion, std::ios::beg);
    f.write(reinterpret_cast<const char*>(&r), sizeof(T));
    return static_cast<bool>(f);
}

template<typename T>
static bool marcarEliminadoGenerico(const char* ruta, int id) {
    T r;
    if (!leerGenerico<T>(ruta, id, r) || r.eliminado) return false;
    r.eliminado = true;
    r.fechaUltimaModificacion = std::time(nullptr);
    if (!sobrescribirGenerico<T>(ruta, r)) return false;
    ArchivoHeader h;
    if (!leerHeader(ruta, h)) return false;
    if (h.registrosActivos > 0) --h.registrosActivos;
    return actualizarHeader(ruta, h);
}

template<typename T>
static int contarActivosGenerico(const char* ruta) {
    ArchivoHeader h;
    return leerHeader(ruta, h) && headerValido(h) ? h.registrosActivos : -1;
}

bool guardarVehiculo(Vehiculo& r, int& id) { return guardarGenerico(VEHICULOS, r, id); }
bool leerVehiculo(int id, Vehiculo& r) { return leerGenerico(VEHICULOS, id, r); }
bool sobrescribirVehiculo(const Vehiculo& r) { return sobrescribirGenerico(VEHICULOS, r); }
bool eliminarVehiculoLogico(int id) { return marcarEliminadoGenerico<Vehiculo>(VEHICULOS, id); }
int contarVehiculosActivos() { return contarActivosGenerico<Vehiculo>(VEHICULOS); }

bool guardarMecanico(Mecanico& r, int& id) { return guardarGenerico(MECANICOS, r, id); }
bool leerMecanico(int id, Mecanico& r) { return leerGenerico(MECANICOS, id, r); }
bool sobrescribirMecanico(const Mecanico& r) { return sobrescribirGenerico(MECANICOS, r); }
bool eliminarMecanicoLogico(int id) { return marcarEliminadoGenerico<Mecanico>(MECANICOS, id); }
int contarMecanicosActivos() { return contarActivosGenerico<Mecanico>(MECANICOS); }

bool guardarRepuesto(Repuesto& r, int& id) { return guardarGenerico(REPUESTOS, r, id); }
bool leerRepuesto(int id, Repuesto& r) { return leerGenerico(REPUESTOS, id, r); }
bool sobrescribirRepuesto(const Repuesto& r) { return sobrescribirGenerico(REPUESTOS, r); }
bool eliminarRepuestoLogico(int id) { return marcarEliminadoGenerico<Repuesto>(REPUESTOS, id); }
int contarRepuestosActivos() { return contarActivosGenerico<Repuesto>(REPUESTOS); }

bool guardarOrden(OrdenServicio& r, int& id) { return guardarGenerico(ORDENES, r, id); }
bool leerOrden(int id, OrdenServicio& r) { return leerGenerico(ORDENES, id, r); }
bool sobrescribirOrden(const OrdenServicio& r) { return sobrescribirGenerico(ORDENES, r); }
bool eliminarOrdenLogica(int id) { return marcarEliminadoGenerico<OrdenServicio>(ORDENES, id); }
int contarOrdenesActivas() { return contarActivosGenerico<OrdenServicio>(ORDENES); }

bool guardarDetalle(DetalleOrden& r, int& id) { return guardarGenerico(DETALLES, r, id); }
bool leerDetalle(int id, DetalleOrden& r) { return leerGenerico(DETALLES, id, r); }
bool sobrescribirDetalle(const DetalleOrden& r) { return sobrescribirGenerico(DETALLES, r); }
bool eliminarDetalleLogico(int id) { return marcarEliminadoGenerico<DetalleOrden>(DETALLES, id); }
int contarDetallesActivos() { return contarActivosGenerico<DetalleOrden>(DETALLES); }

bool cargarTaller(Taller& t) {
    std::ifstream f(TALLER, std::ios::binary);
    if (!f) return false;
    f.read(reinterpret_cast<char*>(&t), sizeof(t));
    return static_cast<bool>(f);
}

bool guardarTaller(const Taller& t) {
    fs::create_directories("datos");
    std::ofstream f(TALLER, std::ios::binary | std::ios::trunc);
    if (!f) return false;
    f.write(reinterpret_cast<const char*>(&t), sizeof(t));
    return static_cast<bool>(f);
}

bool crearBackup(std::string& rutaBackup) {
    std::time_t ahora = std::time(nullptr);
    std::tm tmAhora;
#ifdef _WIN32
    localtime_s(&tmAhora, &ahora);
#else
    tmAhora = *std::localtime(&ahora);
#endif
    std::ostringstream nombre;
    nombre << "backup_" << std::put_time(&tmAhora, "%Y-%m-%d_%H-%M");
    rutaBackup = nombre.str();
    fs::create_directories(rutaBackup);
    bool ok = true;
    for (const auto& entrada : fs::directory_iterator("datos")) {
        if (entrada.is_regular_file() && entrada.path().extension() == ".bin") {
            std::error_code ec;
            fs::copy_file(entrada.path(), rutaBackup + "/" + entrada.path().filename().string(),
                          fs::copy_options::overwrite_existing, ec);
            ok = ok && !ec;
        }
    }
    return ok;
}
}
