#include "OperacionesOrdenes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Rutas.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"
#include <cstring>
#include <limits>
#include <vector>

namespace {
bool cargarDetalles(int idOrden,std::vector<DetalleOrden>& detalles) {
    detalles.clear();
    return GestorArchivos::recorrer<DetalleOrden>(Rutas::DETALLES,[&](const DetalleOrden& d){
        if(!d.getEliminado()&&d.getIdOrden()==idOrden) detalles.push_back(d);
        return true;
    });
}
}

Resultado OperacionesOrdenes::abrir(int idVehiculo,int idMecanico,const char* falla,
                                     int km,int& idAsignado) {
    Vehiculo v;
    Mecanico m;
    if(!GestorArchivos::leerPorID(Rutas::VEHICULOS,idVehiculo,v)||v.getEliminado()||
       !GestorArchivos::leerPorID(Rutas::MECANICOS,idMecanico,m)||m.getEliminado())
        return Resultado::NO_EXISTE;
    if(!Validaciones::textoNoVacio(falla)||std::strlen(falla)>=200||km<0||km<v.getKilometraje())
        return Resultado::DATO_INVALIDO;

    bool vehiculoOcupado=false;
    int abiertasMecanico=0;
    if(!GestorArchivos::recorrer<OrdenServicio>(Rutas::ORDENES,[&](const OrdenServicio& o){
        if(!o.getEliminado()&&std::strcmp(o.getEstado(),"ABIERTA")==0){
            if(o.getIdVehiculo()==idVehiculo) vehiculoOcupado=true;
            if(o.getIdMecanico()==idMecanico) ++abiertasMecanico;
        }
        return true;
    })) return Resultado::ARCHIVO_ERROR;
    if(vehiculoOcupado) return Resultado::ESTADO_INVALIDO;
    if(abiertasMecanico>=3) return Resultado::LIMITE_ALCANZADO;

    const std::string hoy=Formatos::fecha(std::time(nullptr));
    OrdenServicio orden(idVehiculo,idMecanico,hoy.c_str(),"ABIERTA",falla,km);
    if(!orden.estaCompleto()||!v.setKilometraje(km)) return Resultado::DATO_INVALIDO;
    if(!GestorArchivos::guardar(Rutas::ORDENES,orden,idAsignado)) return Resultado::ARCHIVO_ERROR;
    return GestorArchivos::sobrescribir(Rutas::VEHICULOS,v)?Resultado::EXITO:Resultado::ARCHIVO_ERROR;
}

Resultado OperacionesOrdenes::agregarRepuesto(int idOrden,int idRepuesto,int cantidad) {
    if(cantidad<=0) return Resultado::DATO_INVALIDO;
    OrdenServicio orden;
    Repuesto repuesto;
    if(!GestorArchivos::leerPorID(Rutas::ORDENES,idOrden,orden)||orden.getEliminado())
        return Resultado::NO_EXISTE;
    if(std::strcmp(orden.getEstado(),"ABIERTA")!=0) return Resultado::ESTADO_INVALIDO;
    if(!GestorArchivos::leerPorID(Rutas::REPUESTOS,idRepuesto,repuesto)||repuesto.getEliminado())
        return Resultado::NO_EXISTE;
    if(repuesto.getStock()<cantidad) return Resultado::STOCK_INSUFICIENTE;

    std::vector<DetalleOrden> detalles;
    if(!cargarDetalles(idOrden,detalles)) return Resultado::ARCHIVO_ERROR;
    for(DetalleOrden& d:detalles){
        if(d.getIdRepuesto()==idRepuesto){
            if(d.getCantidad()>(std::numeric_limits<int>::max)()-cantidad)
                return Resultado::DATO_INVALIDO;
            d.setCantidad(d.getCantidad()+cantidad);
            repuesto.setStock(repuesto.getStock()-cantidad);
            if(!GestorArchivos::sobrescribir(Rutas::DETALLES,d)) return Resultado::ARCHIVO_ERROR;
            return GestorArchivos::sobrescribir(Rutas::REPUESTOS,repuesto)?Resultado::EXITO:Resultado::ARCHIVO_ERROR;
        }
    }
    if(detalles.size()>=15) return Resultado::LIMITE_ALCANZADO;
    DetalleOrden detalle(idOrden,idRepuesto,cantidad,repuesto.getPrecio());
    repuesto.setStock(repuesto.getStock()-cantidad);
    int idDetalle=0;
    if(!GestorArchivos::guardar(Rutas::DETALLES,detalle,idDetalle)) return Resultado::ARCHIVO_ERROR;
    return GestorArchivos::sobrescribir(Rutas::REPUESTOS,repuesto)?Resultado::EXITO:Resultado::ARCHIVO_ERROR;
}

Resultado OperacionesOrdenes::quitarRepuesto(int idOrden,int idRepuesto) {
    OrdenServicio orden;
    if(!GestorArchivos::leerPorID(Rutas::ORDENES,idOrden,orden)||orden.getEliminado())
        return Resultado::NO_EXISTE;
    if(std::strcmp(orden.getEstado(),"ABIERTA")!=0) return Resultado::ESTADO_INVALIDO;
    std::vector<DetalleOrden> detalles;
    if(!cargarDetalles(idOrden,detalles)) return Resultado::ARCHIVO_ERROR;
    for(const DetalleOrden& d:detalles){
        if(d.getIdRepuesto()!=idRepuesto) continue;
        Repuesto repuesto;
        if(!GestorArchivos::leerPorID(Rutas::REPUESTOS,idRepuesto,repuesto))
            return Resultado::NO_EXISTE;
        if(repuesto.getStock()>(std::numeric_limits<int>::max)()-d.getCantidad())
            return Resultado::DATO_INVALIDO;
        repuesto.setStock(repuesto.getStock()+d.getCantidad());
        if(!GestorArchivos::sobrescribir(Rutas::REPUESTOS,repuesto)) return Resultado::ARCHIVO_ERROR;
        return GestorArchivos::marcarEliminado<DetalleOrden>(Rutas::DETALLES,d.getId())
            ?Resultado::EXITO:Resultado::ARCHIVO_ERROR;
    }
    return Resultado::NO_EXISTE;
}

Resultado OperacionesOrdenes::cerrar(int idOrden,float manoObra) {
    OrdenServicio orden;
    if(!GestorArchivos::leerPorID(Rutas::ORDENES,idOrden,orden)||orden.getEliminado())
        return Resultado::NO_EXISTE;
    if(std::strcmp(orden.getEstado(),"ABIERTA")!=0) return Resultado::ESTADO_INVALIDO;
    if(!orden.setManoObra(manoObra)) return Resultado::DATO_INVALIDO;
    std::vector<DetalleOrden> detalles;
    if(!cargarDetalles(idOrden,detalles)) return Resultado::ARCHIVO_ERROR;
    if(detalles.empty()&&manoObra<=0) return Resultado::DATO_INVALIDO;
    const std::string hoy=Formatos::fecha(std::time(nullptr));
    if(!orden.setFechaCierre(hoy.c_str())||!orden.setEstado("CERRADA"))
        return Resultado::DATO_INVALIDO;
    return GestorArchivos::sobrescribir(Rutas::ORDENES,orden)?Resultado::EXITO:Resultado::ARCHIVO_ERROR;
}

Resultado OperacionesOrdenes::anular(int idOrden) {
    OrdenServicio orden;
    if(!GestorArchivos::leerPorID(Rutas::ORDENES,idOrden,orden)||orden.getEliminado())
        return Resultado::NO_EXISTE;
    if(std::strcmp(orden.getEstado(),"ABIERTA")!=0&&std::strcmp(orden.getEstado(),"CERRADA")!=0)
        return Resultado::ESTADO_INVALIDO;
    std::vector<DetalleOrden> detalles;
    if(!cargarDetalles(idOrden,detalles)) return Resultado::ARCHIVO_ERROR;
    std::vector<Repuesto> repuestos;
    repuestos.reserve(detalles.size());
    for(const DetalleOrden& d:detalles){
        Repuesto r;
        if(!GestorArchivos::leerPorID(Rutas::REPUESTOS,d.getIdRepuesto(),r))
            return Resultado::NO_EXISTE;
        if(r.getStock()>(std::numeric_limits<int>::max)()-d.getCantidad())
            return Resultado::DATO_INVALIDO;
        r.setStock(r.getStock()+d.getCantidad());
        repuestos.push_back(r);
    }
    if(!orden.setEstado("ANULADA")) return Resultado::DATO_INVALIDO;
    for(size_t i=0;i<detalles.size();++i){
        if(!GestorArchivos::sobrescribir(Rutas::REPUESTOS,repuestos[i])) return Resultado::ARCHIVO_ERROR;
        if(!GestorArchivos::marcarEliminado<DetalleOrden>(Rutas::DETALLES,detalles[i].getId()))
            return Resultado::ARCHIVO_ERROR;
    }
    return GestorArchivos::sobrescribir(Rutas::ORDENES,orden)?Resultado::EXITO:Resultado::ARCHIVO_ERROR;
}

Resultado OperacionesOrdenes::obtenerPorID(int id,OrdenServicio& o) {
    if(!GestorArchivos::leerPorID(Rutas::ORDENES,id,o)) return Resultado::NO_EXISTE;
    return o.getEliminado()?Resultado::ELIMINADO:Resultado::EXITO;
}

bool OperacionesOrdenes::listarPorEstado(const char* estado,std::vector<OrdenServicio>& salida) {
    salida.clear();
    return GestorArchivos::recorrer<OrdenServicio>(Rutas::ORDENES,[&](const OrdenServicio& o){
        if(!o.getEliminado()&&std::strcmp(o.getEstado(),estado)==0) salida.push_back(o);
        return true;
    });
}

bool OperacionesOrdenes::historialVehiculo(int id,std::vector<OrdenServicio>& salida) {
    salida.clear();
    return GestorArchivos::recorrer<OrdenServicio>(Rutas::ORDENES,[&](const OrdenServicio& o){
        if(!o.getEliminado()&&o.getIdVehiculo()==id) salida.push_back(o);
        return true;
    });
}

bool OperacionesOrdenes::listarDetalles(int id,std::vector<DetalleOrden>& salida) {
    return cargarDetalles(id,salida);
}

float OperacionesOrdenes::calcularTotal(int id) {
    OrdenServicio o;
    if(!GestorArchivos::leerPorID(Rutas::ORDENES,id,o)) return 0.0f;
    std::vector<DetalleOrden> ds;
    if(!cargarDetalles(id,ds)) return 0.0f;
    float total=o.getManoObra();
    for(const DetalleOrden& d:ds) total+=d.getCantidad()*d.getPrecioHistorico();
    return total;
}
