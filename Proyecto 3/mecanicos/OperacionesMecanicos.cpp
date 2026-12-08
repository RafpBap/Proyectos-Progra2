#include "OperacionesMecanicos.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Rutas.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../utilidades/Validaciones.hpp"
#include <cstring>

Resultado OperacionesMecanicos::registrar(Mecanico& m) {
    if(!m.estaCompleto()||!Validaciones::cedula(m.getCedula())||
       !Validaciones::fechaISO(m.getFechaIngreso())) return Resultado::DATO_INVALIDO;
    bool duplicado=false;
    if(!GestorArchivos::recorrer<Mecanico>(Rutas::MECANICOS,[&](const Mecanico& x){
        if(std::strcmp(x.getCedula(),m.getCedula())==0) duplicado=true;
        return !duplicado;
    })) return Resultado::ARCHIVO_ERROR;
    if(duplicado) return Resultado::DUPLICADO;
    return GestorArchivos::guardar(Rutas::MECANICOS,m)?Resultado::EXITO:Resultado::ARCHIVO_ERROR;
}

Resultado OperacionesMecanicos::obtenerPorID(int id,Mecanico& m) {
    if(!GestorArchivos::leerPorID(Rutas::MECANICOS,id,m)) return Resultado::NO_EXISTE;
    return m.getEliminado()?Resultado::ELIMINADO:Resultado::EXITO;
}

bool OperacionesMecanicos::listar(std::vector<Mecanico>& salida) {
    salida.clear();
    return GestorArchivos::recorrer<Mecanico>(Rutas::MECANICOS,[&](const Mecanico& m){
        salida.push_back(m);return true;
    });
}

int OperacionesMecanicos::contarOrdenesAbiertas(int id) {
    int total=0;
    if(!GestorArchivos::recorrer<OrdenServicio>(Rutas::ORDENES,[&](const OrdenServicio& o){
        if(!o.getEliminado()&&o.getIdMecanico()==id&&std::strcmp(o.getEstado(),"ABIERTA")==0) ++total;
        return true;
    })) return -1;
    return total;
}

Resultado OperacionesMecanicos::darDeBaja(int id) {
    Mecanico m;
    Resultado r=obtenerPorID(id,m);
    if(r!=Resultado::EXITO) return r;
    const int abiertas=contarOrdenesAbiertas(id);
    if(abiertas<0) return Resultado::ARCHIVO_ERROR;
    if(abiertas>0) return Resultado::TIENE_REFERENCIAS;
    return GestorArchivos::marcarEliminado<Mecanico>(Rutas::MECANICOS,id)?Resultado::EXITO:Resultado::ARCHIVO_ERROR;
}
