#include "OperacionesRepuestos.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Rutas.hpp"
#include "../ordenes/DetalleOrden.hpp"
#include "../utilidades/Validaciones.hpp"
#include <cstring>
#include <limits>

Resultado OperacionesRepuestos::registrar(Repuesto& r) {
    if(!r.estaCompleto()) return Resultado::DATO_INVALIDO;
    bool duplicado=false;
    if(!GestorArchivos::recorrer<Repuesto>(Rutas::REPUESTOS,[&](const Repuesto& x){
        if(!x.getEliminado()&&std::strcmp(x.getCodigo(),r.getCodigo())==0) duplicado=true;
        return !duplicado;
    })) return Resultado::ARCHIVO_ERROR;
    if(duplicado) return Resultado::DUPLICADO;
    return GestorArchivos::guardar(Rutas::REPUESTOS,r)?Resultado::EXITO:Resultado::ARCHIVO_ERROR;
}

Resultado OperacionesRepuestos::obtenerPorID(int id,Repuesto& r) {
    if(!GestorArchivos::leerPorID(Rutas::REPUESTOS,id,r)) return Resultado::NO_EXISTE;
    return r.getEliminado()?Resultado::ELIMINADO:Resultado::EXITO;
}

bool OperacionesRepuestos::buscarPorCodigo(const char* codigo,Repuesto& salida) {
    bool encontrado=false;
    if(!GestorArchivos::recorrer<Repuesto>(Rutas::REPUESTOS,[&](const Repuesto& r){
        if(!r.getEliminado()&&std::strcmp(r.getCodigo(),codigo)==0){salida=r;encontrado=true;return false;}
        return true;
    })) return false;
    return encontrado;
}

bool OperacionesRepuestos::buscarPorNombre(const char* texto,std::vector<Repuesto>& salida) {
    salida.clear();
    return GestorArchivos::recorrer<Repuesto>(Rutas::REPUESTOS,[&](const Repuesto& r){
        if(!r.getEliminado()&&Validaciones::contieneIgnorandoMayusculas(r.getNombre(),texto)) salida.push_back(r);
        return true;
    });
}

bool OperacionesRepuestos::listar(std::vector<Repuesto>& salida) {
    salida.clear();
    return GestorArchivos::recorrer<Repuesto>(Rutas::REPUESTOS,[&](const Repuesto& r){
        if(!r.getEliminado()) salida.push_back(r);
        return true;
    });
}

Resultado OperacionesRepuestos::registrarEntrada(int id,int cantidad) {
    if(cantidad<=0) return Resultado::DATO_INVALIDO;
    Repuesto r; Resultado resultado=obtenerPorID(id,r);
    if(resultado!=Resultado::EXITO) return resultado;
    if(r.getStock()>(std::numeric_limits<int>::max)()-cantidad) return Resultado::DATO_INVALIDO;
    r.setStock(r.getStock()+cantidad);
    return GestorArchivos::sobrescribir(Rutas::REPUESTOS,r)?Resultado::EXITO:Resultado::ARCHIVO_ERROR;
}

Resultado OperacionesRepuestos::cambiarPrecio(int id,float precio) {
    Repuesto r; Resultado resultado=obtenerPorID(id,r);
    if(resultado!=Resultado::EXITO) return resultado;
    if(!r.setPrecio(precio)) return Resultado::DATO_INVALIDO;
    return GestorArchivos::sobrescribir(Rutas::REPUESTOS,r)?Resultado::EXITO:Resultado::ARCHIVO_ERROR;
}

Resultado OperacionesRepuestos::eliminar(int id) {
    Repuesto r; Resultado resultado=obtenerPorID(id,r);
    if(resultado!=Resultado::EXITO) return resultado;
    bool usado=false;
    if(!GestorArchivos::recorrer<DetalleOrden>(Rutas::DETALLES,[&](const DetalleOrden& d){
        if(d.getIdRepuesto()==id) usado=true;
        return !usado;
    })) return Resultado::ARCHIVO_ERROR;
    if(usado) return Resultado::TIENE_REFERENCIAS;
    return GestorArchivos::marcarEliminado<Repuesto>(Rutas::REPUESTOS,id)?Resultado::EXITO:Resultado::ARCHIVO_ERROR;
}
