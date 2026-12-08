#include "OperacionesVehiculos.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Rutas.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../utilidades/Validaciones.hpp"
#include <cstring>

Resultado OperacionesVehiculos::registrar(Vehiculo& v) {
    if (!v.estaCompleto() || !Validaciones::placa(v.getPlaca()) ||
        !Validaciones::cedula(v.getCedulaPropietario())) return Resultado::DATO_INVALIDO;
    bool duplicado=false;
    if (!GestorArchivos::recorrer<Vehiculo>(Rutas::VEHICULOS,[&](const Vehiculo& actual) {
        if (!actual.getEliminado() && std::strcmp(actual.getPlaca(),v.getPlaca())==0) duplicado=true;
        return !duplicado;
    })) return Resultado::ARCHIVO_ERROR;
    if (duplicado) return Resultado::DUPLICADO;
    return GestorArchivos::guardar(Rutas::VEHICULOS,v)?Resultado::EXITO:Resultado::ARCHIVO_ERROR;
}

Resultado OperacionesVehiculos::obtenerPorID(int id,Vehiculo& v,std::streamoff* posicionLeida) {
    if(!GestorArchivos::leerPorID(Rutas::VEHICULOS,id,v,posicionLeida)) return Resultado::NO_EXISTE;
    return v.getEliminado()?Resultado::ELIMINADO:Resultado::EXITO;
}

bool OperacionesVehiculos::obtenerPorPlaca(const char* placa,Vehiculo& salida) {
    bool encontrado=false;
    if(!GestorArchivos::recorrer<Vehiculo>(Rutas::VEHICULOS,[&](const Vehiculo& v){
        if(!v.getEliminado()&&std::strcmp(v.getPlaca(),placa)==0){salida=v;encontrado=true;return false;}
        return true;
    })) return false;
    return encontrado;
}

bool OperacionesVehiculos::buscarPropietario(const char* texto,std::vector<Vehiculo>& salida) {
    salida.clear();
    return GestorArchivos::recorrer<Vehiculo>(Rutas::VEHICULOS,[&](const Vehiculo& v){
        if(!v.getEliminado()&&Validaciones::contieneIgnorandoMayusculas(v.getNombrePropietario(),texto))
            salida.push_back(v);
        return true;
    });
}

bool OperacionesVehiculos::listar(std::vector<Vehiculo>& salida) {
    salida.clear();
    return GestorArchivos::recorrer<Vehiculo>(Rutas::VEHICULOS,[&](const Vehiculo& v){
        if(!v.getEliminado()) salida.push_back(v);
        return true;
    });
}

Resultado OperacionesVehiculos::actualizar(int id,const char* marca,const char* modelo,int anio,
        const char* propietario,const char* cedula,const char* telefono) {
    Vehiculo v;
    Resultado r=obtenerPorID(id,v);
    if(r!=Resultado::EXITO) return r;
    if(!Validaciones::cedula(cedula)) return Resultado::DATO_INVALIDO;
    if(!v.setMarca(marca)||!v.setModelo(modelo)||!v.setAnio(anio)||
       !v.setNombrePropietario(propietario)||!v.setCedulaPropietario(cedula)||
       !v.setTelefonoPropietario(telefono)) return Resultado::DATO_INVALIDO;
    return GestorArchivos::sobrescribir(Rutas::VEHICULOS,v)?Resultado::EXITO:Resultado::ARCHIVO_ERROR;
}

Resultado OperacionesVehiculos::eliminar(int id) {
    Vehiculo v;
    Resultado r=obtenerPorID(id,v);
    if(r!=Resultado::EXITO) return r;
    bool referenciado=false;
    if(!GestorArchivos::recorrer<OrdenServicio>(Rutas::ORDENES,[&](const OrdenServicio& o){
        if(o.getIdVehiculo()==id) referenciado=true;
        return !referenciado;
    })) return Resultado::ARCHIVO_ERROR;
    if(referenciado) return Resultado::TIENE_REFERENCIAS;
    return GestorArchivos::marcarEliminado<Vehiculo>(Rutas::VEHICULOS,id)?Resultado::EXITO:Resultado::ARCHIVO_ERROR;
}
