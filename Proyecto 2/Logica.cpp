#include "Logica.h"
#include "Persistencia.h"
#include <cstring>
#include <cctype>
#include <ctime>
#include <cmath>
#include <fstream>
#include <iostream>

static void copiar(char* dst, size_t n, const char* src) {
    if (!dst || n == 0) return;
    if (!src) { dst[0] = '\0'; return; }
    std::strncpy(dst, src, n - 1);
    dst[n - 1] = '\0';
}

static void fecha(char dst[11]) {
    time_t ahora = std::time(nullptr);
    std::tm* tm = std::localtime(&ahora);
    if (tm) std::strftime(dst, 11, "%Y-%m-%d", tm);
}

template<typename T>
static bool leerRegistroFisico(const char* ruta, int indice, T& registro) {
    if (indice < 0) return false;
    std::ifstream archivo(ruta, std::ios::binary);
    if (!archivo) return false;
    const std::streamoff posicion =
        static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
        static_cast<std::streamoff>(indice) * sizeof(T);
    archivo.seekg(posicion, std::ios::beg);
    archivo.read(reinterpret_cast<char*>(&registro), sizeof(T));
    return static_cast<bool>(archivo);
}

Resultado registrarVehiculo(const Vehiculo& datos) {
    Vehiculo v = datos;
    Vehiculo existente;
    ArchivoHeader h;
    if (!Persistencia::leerHeader("datos/vehiculos.bin", h)) return Resultado::ARCHIVO_ERROR;
    for (int i = 1; i < h.proximoID; ++i) {
        if (Persistencia::leerVehiculo(i, existente) && !existente.eliminado &&
            std::strcmp(existente.placa, datos.placa) == 0) return Resultado::DUPLICADO;
    }
    if (datos.anio < 1950 || datos.anio > 2027 || datos.kilometraje < 0)
        return Resultado::DATO_INVALIDO;
    int id;
    return Persistencia::guardarVehiculo(v, id) ? Resultado::EXITO : Resultado::ARCHIVO_ERROR;
}

Resultado registrarMecanico(const Mecanico& datos) {
    Mecanico m = datos;
    if (!datos.cedula[0] || !datos.nombre[0]) return Resultado::DATO_INVALIDO;
    const char* validas[] = {"MOTOR","FRENOS","ELECTRICIDAD","SUSPENSION","GENERAL"};
    bool valida = false;
    for (auto s : validas) valida |= std::strcmp(datos.especialidad, s) == 0;
    if (!valida) return Resultado::DATO_INVALIDO;
    Mecanico existente;
    ArchivoHeader h;
    if (!Persistencia::leerHeader("datos/mecanicos.bin", h)) return Resultado::ARCHIVO_ERROR;
    for (int i = 1; i < h.proximoID; ++i)
        if (Persistencia::leerMecanico(i, existente) && !existente.eliminado &&
            std::strcmp(existente.cedula, datos.cedula) == 0) return Resultado::DUPLICADO;
    int id;
    return Persistencia::guardarMecanico(m, id) ? Resultado::EXITO : Resultado::ARCHIVO_ERROR;
}

Resultado registrarRepuesto(const Repuesto& datos) {
    if (!(datos.precio > 0) || datos.stock < 0 || datos.stockMinimo < 0)
        return Resultado::DATO_INVALIDO;
    Repuesto r = datos;
    Repuesto existente;
    ArchivoHeader h;
    if (!Persistencia::leerHeader("datos/repuestos.bin", h)) return Resultado::ARCHIVO_ERROR;
    for (int i = 1; i < h.proximoID; ++i)
        if (Persistencia::leerRepuesto(i, existente) && !existente.eliminado &&
            std::strcmp(existente.codigo, datos.codigo) == 0) return Resultado::DUPLICADO;
    int id;
    return Persistencia::guardarRepuesto(r, id) ? Resultado::EXITO : Resultado::ARCHIVO_ERROR;
}

bool buscarVehiculoPorPlaca(const char* placa, Vehiculo& salida) {
    ArchivoHeader h;
    if (!Persistencia::leerHeader("datos/vehiculos.bin", h)) return false;
    for (int i = 1; i < h.proximoID; ++i) {
        Vehiculo v;
        if (Persistencia::leerVehiculo(i, v) && !v.eliminado &&
            std::strcmp(v.placa, placa) == 0) {
            salida = v;
            return true;
        }
    }
    return false;
}

Resultado obtenerVehiculoPorID(int id, Vehiculo& salida) {
    if (!Persistencia::leerVehiculo(id, salida)) return Resultado::NO_EXISTE;
    if (salida.eliminado) return Resultado::ELIMINADO;
    return Resultado::EXITO;
}

Resultado eliminarVehiculo(int id) {
    Vehiculo v;
    if (!Persistencia::leerVehiculo(id, v)) return Resultado::NO_EXISTE;
    if (v.eliminado) return Resultado::ELIMINADO;
    ArchivoHeader h;
    if (!Persistencia::leerHeader("datos/ordenes.bin", h))
        return Resultado::ARCHIVO_ERROR;
    for (int i = 1; i < h.proximoID; ++i) {
        OrdenServicio o;
        if (Persistencia::leerOrden(i, o) && !o.eliminado &&
            o.idVehiculo == id)
            return Resultado::TIENE_REFERENCIAS;
    }
    return Persistencia::eliminarVehiculoLogico(id)
        ? Resultado::EXITO : Resultado::ARCHIVO_ERROR;
}

bool buscarRepuestoPorCodigo(const char* codigo, Repuesto& salida) {
    ArchivoHeader h;
    if (!Persistencia::leerHeader("datos/repuestos.bin", h)) return false;
    for (int i = 1; i < h.proximoID; ++i) {
        Repuesto r;
        if (Persistencia::leerRepuesto(i, r) && !r.eliminado &&
            std::strcmp(r.codigo, codigo) == 0) { salida = r; return true; }
    }
    return false;
}

bool listarVehiculosActivos(std::vector<Vehiculo>& salida) {
    salida.clear();
    ArchivoHeader h;
    if (!Persistencia::leerHeader("datos/vehiculos.bin", h)) return false;
    for (int i = 1; i < h.proximoID; ++i) {
        Vehiculo v;
        if (Persistencia::leerVehiculo(i, v) && !v.eliminado) salida.push_back(v);
    }
    return true;
}

bool listarMecanicos(std::vector<Mecanico>& salida) {
    salida.clear();
    ArchivoHeader h;
    if (!Persistencia::leerHeader("datos/mecanicos.bin", h)) return false;
    for (int i = 1; i < h.proximoID; ++i) {
        Mecanico m;
        if (Persistencia::leerMecanico(i, m)) salida.push_back(m);
    }
    return true;
}

bool listarRepuestosActivos(std::vector<Repuesto>& salida) {
    salida.clear();
    ArchivoHeader h;
    if (!Persistencia::leerHeader("datos/repuestos.bin", h)) return false;
    for (int i = 1; i < h.proximoID; ++i) {
        Repuesto r;
        if (Persistencia::leerRepuesto(i, r) && !r.eliminado) salida.push_back(r);
    }
    return true;
}

bool listarDetallesOrden(int idOrden, std::vector<DetalleOrden>& salida) {
    salida.clear();
    ArchivoHeader h;
    if (!Persistencia::leerHeader("datos/detalles.bin", h)) return false;
    for (int i = 1; i < h.proximoID; ++i) {
        DetalleOrden d;
        if (Persistencia::leerDetalle(i, d) && !d.eliminado && d.idOrden == idOrden)
            salida.push_back(d);
    }
    return true;
}

Resultado abrirOrden(int idVehiculo, int idMecanico, const char* falla, int kilometraje) {
    Vehiculo v; Mecanico m;
    if (!Persistencia::leerVehiculo(idVehiculo, v) || v.eliminado) return Resultado::NO_EXISTE;
    if (!Persistencia::leerMecanico(idMecanico, m) || m.eliminado) return Resultado::NO_EXISTE;
    if (kilometraje < v.kilometraje) return Resultado::DATO_INVALIDO;
    ArchivoHeader ho;
    if (!Persistencia::leerHeader("datos/ordenes.bin", ho)) return Resultado::ARCHIVO_ERROR;
    int abiertasVehiculo = 0, abiertasMecanico = 0;
    for (int i = 1; i < ho.proximoID; ++i) {
        OrdenServicio o;
        if (Persistencia::leerOrden(i, o) && !o.eliminado && std::strcmp(o.estado, "ABIERTA") == 0) {
            if (o.idVehiculo == idVehiculo) ++abiertasVehiculo;
            if (o.idMecanico == idMecanico) ++abiertasMecanico;
        }
    }
    if (abiertasVehiculo > 0) return Resultado::ESTADO_INVALIDO;
    if (abiertasMecanico >= 3) return Resultado::LIMITE_ALCANZADO;

    OrdenServicio o = {};
    o.idVehiculo = idVehiculo;
    o.idMecanico = idMecanico;
    char apertura[11];
    fecha(apertura);
    copiar(o.fechaApertura, sizeof(o.fechaApertura), apertura);
    copiar(o.fechaCierre, sizeof(o.fechaCierre), "");
    copiar(o.estado, sizeof(o.estado), "ABIERTA");
    copiar(o.descripcionFalla, sizeof(o.descripcionFalla), falla);
    o.kilometrajeIngreso = kilometraje;
    o.manoObra = 0;
    int idOrden;
    if (!Persistencia::guardarOrden(o, idOrden)) return Resultado::ARCHIVO_ERROR;
    v.kilometraje = kilometraje;
    v.fechaUltimaModificacion = std::time(nullptr);
    return Persistencia::sobrescribirVehiculo(v) ? Resultado::EXITO : Resultado::ARCHIVO_ERROR;
}

Resultado agregarRepuesto(int idOrden, int idRepuesto, int cantidad) {
    if (cantidad <= 0) return Resultado::DATO_INVALIDO;
    OrdenServicio o;
    Repuesto r;
    if (!Persistencia::leerOrden(idOrden, o) || o.eliminado) return Resultado::NO_EXISTE;
    if (std::strcmp(o.estado, "ABIERTA") != 0) return Resultado::ESTADO_INVALIDO;
    if (!Persistencia::leerRepuesto(idRepuesto, r) || r.eliminado) return Resultado::NO_EXISTE;
    if (r.stock < cantidad) return Resultado::STOCK_INSUFICIENTE;

    DetalleOrden existente = {};
    ArchivoHeader hd;
    if (!Persistencia::leerHeader("datos/detalles.bin", hd)) return Resultado::ARCHIVO_ERROR;
    int lineas = 0;
    for (int i = 1; i < hd.proximoID; ++i) {
        DetalleOrden d;
        if (Persistencia::leerDetalle(i, d) && !d.eliminado && d.idOrden == idOrden) {
            ++lineas;
            if (d.idRepuesto == idRepuesto) existente = d;
        }
    }
    if (existente.id != 0) {
        if (existente.cantidad > 2147483647 - cantidad) return Resultado::DATO_INVALIDO;
        existente.cantidad += cantidad;
        existente.fechaUltimaModificacion = std::time(nullptr);
        if (!Persistencia::sobrescribirDetalle(existente)) return Resultado::ARCHIVO_ERROR;
    } else {
        if (lineas >= 15) return Resultado::LIMITE_ALCANZADO;
        DetalleOrden d = {};
        d.idOrden = idOrden;
        d.idRepuesto = idRepuesto;
        d.cantidad = cantidad;
        d.precioHistorico = r.precio;
        int idDetalle;
        if (!Persistencia::guardarDetalle(d, idDetalle)) return Resultado::ARCHIVO_ERROR;
    }
    r.stock -= cantidad;
    r.fechaUltimaModificacion = std::time(nullptr);
    return Persistencia::sobrescribirRepuesto(r) ? Resultado::EXITO : Resultado::ARCHIVO_ERROR;
}

Resultado quitarRepuesto(int idOrden, int idRepuesto) {
    OrdenServicio o;
    if (!Persistencia::leerOrden(idOrden, o) || o.eliminado) return Resultado::NO_EXISTE;
    if (std::strcmp(o.estado, "ABIERTA") != 0) return Resultado::ESTADO_INVALIDO;
    ArchivoHeader h;
    if (!Persistencia::leerHeader("datos/detalles.bin", h)) return Resultado::ARCHIVO_ERROR;
    for (int i = 1; i < h.proximoID; ++i) {
        DetalleOrden d;
        if (Persistencia::leerDetalle(i, d) && !d.eliminado &&
            d.idOrden == idOrden && d.idRepuesto == idRepuesto) {
            Repuesto r;
            if (!Persistencia::leerRepuesto(idRepuesto, r)) return Resultado::NO_EXISTE;
            if (r.stock > 2147483647 - d.cantidad) return Resultado::DATO_INVALIDO;
            r.stock += d.cantidad;
            r.fechaUltimaModificacion = std::time(nullptr);
            if (!Persistencia::sobrescribirRepuesto(r)) return Resultado::ARCHIVO_ERROR;
            return Persistencia::eliminarDetalleLogico(d.id) ? Resultado::EXITO : Resultado::ARCHIVO_ERROR;
        }
    }
    return Resultado::NO_EXISTE;
}

Resultado cerrarOrden(int idOrden, float manoObra) {
    if (!(manoObra >= 0) || !std::isfinite(manoObra)) return Resultado::DATO_INVALIDO;
    OrdenServicio o;
    if (!Persistencia::leerOrden(idOrden, o) || o.eliminado) return Resultado::NO_EXISTE;
    if (std::strcmp(o.estado, "ABIERTA") != 0) return Resultado::ESTADO_INVALIDO;
    std::vector<DetalleOrden> ds;
    listarDetallesOrden(idOrden, ds);
    if (ds.empty() && manoObra <= 0) return Resultado::DATO_INVALIDO;
    o.manoObra = manoObra;
    char cierre[11]; fecha(cierre);
    copiar(o.fechaCierre, sizeof(o.fechaCierre), cierre);
    copiar(o.estado, sizeof(o.estado), "CERRADA");
    o.fechaUltimaModificacion = std::time(nullptr);
    return Persistencia::sobrescribirOrden(o) ? Resultado::EXITO : Resultado::ARCHIVO_ERROR;
}

Resultado anularOrden(int idOrden) {
    OrdenServicio o;
    if (!Persistencia::leerOrden(idOrden, o) || o.eliminado) return Resultado::NO_EXISTE;
    if (std::strcmp(o.estado, "ABIERTA") != 0 && std::strcmp(o.estado, "CERRADA") != 0)
        return Resultado::ESTADO_INVALIDO;
    std::vector<DetalleOrden> ds;
    listarDetallesOrden(idOrden, ds);
    for (auto& d : ds) {
        Repuesto r;
        if (!Persistencia::leerRepuesto(d.idRepuesto, r)) return Resultado::NO_EXISTE;
        if (r.stock > 2147483647 - d.cantidad) return Resultado::DATO_INVALIDO;
    }
    for (auto& d : ds) {
        Repuesto r;
        Persistencia::leerRepuesto(d.idRepuesto, r);
        r.stock += d.cantidad;
        r.fechaUltimaModificacion = std::time(nullptr);
        if (!Persistencia::sobrescribirRepuesto(r)) return Resultado::ARCHIVO_ERROR;
        Persistencia::eliminarDetalleLogico(d.id);
    }
    copiar(o.estado, sizeof(o.estado), "ANULADA");
    o.fechaUltimaModificacion = std::time(nullptr);
    return Persistencia::sobrescribirOrden(o) ? Resultado::EXITO : Resultado::ARCHIVO_ERROR;
}

Resultado darBajaMecanico(int idMecanico) {
    Mecanico m;
    if (!Persistencia::leerMecanico(idMecanico, m)) return Resultado::NO_EXISTE;
    if (m.eliminado) return Resultado::ELIMINADO;
    ArchivoHeader h;
    if (!Persistencia::leerHeader("datos/ordenes.bin", h)) return Resultado::ARCHIVO_ERROR;
    for (int i = 1; i < h.proximoID; ++i) {
        OrdenServicio o;
        if (Persistencia::leerOrden(i, o) && !o.eliminado &&
            o.idMecanico == idMecanico && std::strcmp(o.estado, "ABIERTA") == 0)
            return Resultado::TIENE_REFERENCIAS;
    }
    return Persistencia::eliminarMecanicoLogico(idMecanico) ? Resultado::EXITO : Resultado::ARCHIVO_ERROR;
}

Resultado registrarEntradaRepuesto(int idRepuesto, int cantidad) {
    if (cantidad <= 0) return Resultado::DATO_INVALIDO;
    Repuesto r;
    if (!Persistencia::leerRepuesto(idRepuesto, r) || r.eliminado) return Resultado::NO_EXISTE;
    if (r.stock > 2147483647 - cantidad) return Resultado::DATO_INVALIDO;
    r.stock += cantidad;
    r.fechaUltimaModificacion = std::time(nullptr);
    return Persistencia::sobrescribirRepuesto(r) ? Resultado::EXITO : Resultado::ARCHIVO_ERROR;
}

Resultado cambiarPrecioRepuesto(int idRepuesto, float precio) {
    if (!(precio > 0) || !std::isfinite(precio)) return Resultado::DATO_INVALIDO;
    Repuesto r;
    if (!Persistencia::leerRepuesto(idRepuesto, r) || r.eliminado) return Resultado::NO_EXISTE;
    r.precio = precio;
    r.fechaUltimaModificacion = std::time(nullptr);
    return Persistencia::sobrescribirRepuesto(r) ? Resultado::EXITO : Resultado::ARCHIVO_ERROR;
}

Resultado eliminarRepuesto(int idRepuesto) {
    Repuesto r;
    if (!Persistencia::leerRepuesto(idRepuesto, r) || r.eliminado) return Resultado::NO_EXISTE;
    ArchivoHeader h;
    if (!Persistencia::leerHeader("datos/detalles.bin", h)) return Resultado::ARCHIVO_ERROR;
    for (int i = 1; i < h.proximoID; ++i) {
        DetalleOrden d;
        if (Persistencia::leerDetalle(i, d) && d.idRepuesto == idRepuesto)
            return Resultado::TIENE_REFERENCIAS;
    }
    return Persistencia::eliminarRepuestoLogico(idRepuesto) ? Resultado::EXITO : Resultado::ARCHIVO_ERROR;
}

float calcularTotalOrden(int idOrden) {
    OrdenServicio o;
    if (!Persistencia::leerOrden(idOrden, o)) return 0;
    float total = o.manoObra;
    std::vector<DetalleOrden> ds;
    listarDetallesOrden(idOrden, ds);
    for (auto& d : ds) total += d.cantidad * d.precioHistorico;
    return total;
}

void verificarIntegridad() {
    int problemas = 0;
    int ve = 0, me = 0, re = 0, ords = 0;
    const char* rutas[] = {"datos/vehiculos.bin","datos/mecanicos.bin",
                           "datos/repuestos.bin","datos/ordenes.bin",
                           "datos/detalles.bin"};
    size_t tamanos[] = {sizeof(Vehiculo), sizeof(Mecanico),
                        sizeof(Repuesto), sizeof(OrdenServicio), sizeof(DetalleOrden)};
    const char* nombres[] = {"vehiculos.bin","mecanicos.bin","repuestos.bin",
                             "ordenes.bin","detalles.bin"};

    for (int a = 0; a < 5; ++a) {
        ArchivoHeader h;
        if (!Persistencia::leerHeader(rutas[a], h)) {
            std::cout << "ROTO: No se pudo leer " << nombres[a] << '\n';
            ++problemas;
            continue;
        }
        std::ifstream f(rutas[a], std::ios::binary | std::ios::ate);
        if (!f) continue;
        std::streamoff bytes = f.tellg();
        int reales = 0;
        if (bytes >= static_cast<std::streamoff>(sizeof(ArchivoHeader))) {
            std::streamoff bytesRegistros =
                bytes - static_cast<std::streamoff>(sizeof(ArchivoHeader));
            if (bytesRegistros % static_cast<std::streamoff>(tamanos[a]) != 0) {
                std::cout << "ROTO: " << nombres[a]
                          << " contiene un registro incompleto al final\n";
                ++problemas;
            }
            reales = static_cast<int>(bytesRegistros / static_cast<std::streamoff>(tamanos[a]));
        }
        if (h.cantidadRegistros != reales) {
            std::cout << "ROTO: Header de " << nombres[a] << " indica "
                      << h.cantidadRegistros << " registros; el archivo contiene "
                      << reales << '\n';
            ++problemas;
        }
        int activos = 0;
        for (int i = 0; i < reales; ++i) {
            if (a == 0) { Vehiculo x; if (leerRegistroFisico(rutas[a],i,x) && !x.eliminado) ++activos; }
            if (a == 1) { Mecanico x; if (leerRegistroFisico(rutas[a],i,x) && !x.eliminado) ++activos; }
            if (a == 2) { Repuesto x; if (leerRegistroFisico(rutas[a],i,x) && !x.eliminado) ++activos; }
            if (a == 3) { OrdenServicio x; if (leerRegistroFisico(rutas[a],i,x) && !x.eliminado) ++activos; }
            if (a == 4) { DetalleOrden x; if (leerRegistroFisico(rutas[a],i,x) && !x.eliminado) ++activos; }
        }
        if (h.registrosActivos != activos) {
            std::cout << "ROTO: Header de " << nombres[a] << " indica "
                      << h.registrosActivos << " activos; hay " << activos << '\n';
            ++problemas;
        }
        if (a == 0) ve = reales;
        if (a == 1) me = reales;
        if (a == 2) re = reales;
        if (a == 3) ords = reales;
    }

    ArchivoHeader ho, hr, hd;
    Persistencia::leerHeader("datos/ordenes.bin", ho);
    for (int i = 1; i < ho.proximoID; ++i) {
        OrdenServicio o;
        if (!Persistencia::leerOrden(i, o)) continue;
        Vehiculo v;
        Mecanico m;
        if (!Persistencia::leerVehiculo(o.idVehiculo, v)) {
            std::cout << "ROTO: Orden #" << o.id << " apunta al vehiculo ID "
                      << o.idVehiculo << " (no existe en vehiculos.bin)\n";
            ++problemas;
        }
        if (!Persistencia::leerMecanico(o.idMecanico, m)) {
            std::cout << "ROTO: Orden #" << o.id << " apunta al mecanico ID "
                      << o.idMecanico << " (no existe en mecanicos.bin)\n";
            ++problemas;
        }
        if (std::strcmp(o.estado, "ABIERTA") == 0) {
            if (Persistencia::leerVehiculo(o.idVehiculo, v) && v.eliminado) {
                std::cout << "ROTO: Orden abierta #" << o.id << " usa vehiculo dado de baja\n";
                ++problemas;
            }
            if (Persistencia::leerMecanico(o.idMecanico, m) && m.eliminado) {
                std::cout << "ROTO: Orden abierta #" << o.id << " usa mecanico dado de baja\n";
                ++problemas;
            }
        }
    }
    if (Persistencia::leerHeader("datos/detalles.bin", hd)) {
        for (int i = 1; i < hd.proximoID; ++i) {
            DetalleOrden d;
            if (!Persistencia::leerDetalle(i,d) || d.eliminado) continue;
            Repuesto r;
            if (!Persistencia::leerRepuesto(d.idRepuesto, r)) {
                std::cout << "ROTO: Detalle #" << d.id << " apunta al repuesto ID "
                          << d.idRepuesto << " (no existe)\n";
                ++problemas;
            }
        }
    }
    if (Persistencia::leerHeader("datos/repuestos.bin", hr)) {
        for (int i = 1; i < hr.proximoID; ++i) {
            Repuesto r;
            if (Persistencia::leerRepuesto(i,r) && r.stock < 0) {
                std::cout << "ROTO: Repuesto #" << r.id << " tiene stock negativo\n";
                ++problemas;
            }
        }
    }
    std::cout << "\nROTO: Resumen de integridad\n";
    std::cout << "Vehiculos verificados : " << ve << "\n";
    std::cout << "Mecanicos verificados : " << me << "\n";
    std::cout << "Repuestos verificados : " << re << "\n";
    std::cout << "Ordenes verificadas    : " << ords << "\n";
    std::cout << "Problemas encontrados : " << problemas << "\n";
    std::cout << "Estado: " << (problemas == 0 ? "SISTEMA INTEGRO" : "SISTEMA CON ROTOS") << "\n";
}
