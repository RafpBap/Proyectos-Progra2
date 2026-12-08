#include "OperacionesTaller.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Rutas.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../ordenes/DetalleOrden.hpp"
#include "../utilidades/Formatos.hpp"
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <cstring>

namespace {
template<typename T>
bool comprobarHeader(const char* ruta,const char* nombre,std::vector<std::string>& salida,
                     int& registros,int& activos) {
    ArchivoHeader h{};
    if(!GestorArchivos::leerHeader(ruta,h)){
        salida.push_back(std::string("ROTO: No se pudo leer el header de ")+nombre);
        ++activos;
        registros=0;
        return false;
    }
    std::error_code ec;
    const auto bytes=std::filesystem::file_size(ruta,ec);
    if(ec||bytes<sizeof(ArchivoHeader)){
        salida.push_back(std::string("ROTO: Tamano invalido para ")+nombre);
        ++activos;
        registros=0;
        return false;
    }
    const auto reales=static_cast<int>((bytes-sizeof(ArchivoHeader))/sizeof(T));
    if(bytes!=sizeof(ArchivoHeader)+static_cast<std::uintmax_t>(reales)*sizeof(T)||
       h.cantidadRegistros!=reales){
        std::ostringstream s;
        s<<"ROTO: Header de "<<nombre<<" indica "<<h.cantidadRegistros
         <<" registros; el archivo contiene "<<reales;
        salida.push_back(s.str());
        ++activos;
    }
    int totalActivos=0;
    const bool recorrido=GestorArchivos::recorrer<T>(ruta,[&](const T& r){
        if(!r.getEliminado()) ++totalActivos;
        return true;
    });
    if(!recorrido){
        salida.push_back(std::string("ROTO: No se pudo recorrer ")+nombre);
        ++activos;
    }
    if(h.registrosActivos!=totalActivos){
        std::ostringstream s;s<<"ROTO: Header de "<<nombre<<" indica "<<h.registrosActivos
            <<" activos; hay "<<totalActivos;
        salida.push_back(s.str());++activos;
    }
    registros=reales;
    return true;
}

std::string dinero(float valor) {
    std::ostringstream s;s<<std::fixed<<std::setprecision(2)<<valor;return s.str();
}
}

bool OperacionesTaller::cargar(Taller& taller) {
    return GestorArchivos::leerTaller(Rutas::TALLER,taller);
}

bool OperacionesTaller::verificarIntegridad(std::vector<std::string>& reporte) {
    reporte.clear();
    int errores=0, vehiculos=0,mecanicos=0,repuestos=0,ordenes=0;
    comprobarHeader<Vehiculo>(Rutas::VEHICULOS,"vehiculos.bin",reporte,vehiculos,errores);
    comprobarHeader<Mecanico>(Rutas::MECANICOS,"mecanicos.bin",reporte,mecanicos,errores);
    comprobarHeader<Repuesto>(Rutas::REPUESTOS,"repuestos.bin",reporte,repuestos,errores);
    comprobarHeader<OrdenServicio>(Rutas::ORDENES,"ordenes.bin",reporte,ordenes,errores);
    int dummy=0;
    comprobarHeader<DetalleOrden>(Rutas::DETALLES,"detalles.bin",reporte,dummy,errores);

    GestorArchivos::recorrer<OrdenServicio>(Rutas::ORDENES,[&](const OrdenServicio& o){
        Vehiculo v; Mecanico m;
        if(!GestorArchivos::leerPorID(Rutas::VEHICULOS,o.getIdVehiculo(),v)){
            std::ostringstream s;s<<"ROTO: Orden #"<<o.getId()<<" apunta al vehiculo ID "<<o.getIdVehiculo()<<" (no existe en vehiculos.bin)";
            reporte.push_back(s.str());++errores;
        } else if(std::strcmp(o.getEstado(),"ABIERTA")==0&&v.getEliminado()){
            std::ostringstream s;s<<"ROTO: Orden abierta #"<<o.getId()<<" usa vehiculo dado de baja";
            reporte.push_back(s.str());++errores;
        }
        if(!GestorArchivos::leerPorID(Rutas::MECANICOS,o.getIdMecanico(),m)){
            std::ostringstream s;s<<"ROTO: Orden #"<<o.getId()<<" apunta al mecanico ID "<<o.getIdMecanico()<<" (no existe en mecanicos.bin)";
            reporte.push_back(s.str());++errores;
        } else if(std::strcmp(o.getEstado(),"ABIERTA")==0&&m.getEliminado()){
            std::ostringstream s;s<<"ROTO: Orden abierta #"<<o.getId()<<" usa mecanico dado de baja";
            reporte.push_back(s.str());++errores;
        }
        return true;
    });
    GestorArchivos::recorrer<DetalleOrden>(Rutas::DETALLES,[&](const DetalleOrden& d){
        Repuesto r;
        if(!GestorArchivos::leerPorID(Rutas::REPUESTOS,d.getIdRepuesto(),r)){
            std::ostringstream s;s<<"ROTO: Detalle #"<<d.getId()<<" apunta al repuesto ID "<<d.getIdRepuesto()<<" (no existe)";
            reporte.push_back(s.str());++errores;
        }
        return true;
    });
    GestorArchivos::recorrer<Repuesto>(Rutas::REPUESTOS,[&](const Repuesto& r){
        if(r.getStock()<0){std::ostringstream s;s<<"ROTO: Repuesto #"<<r.getId()<<" tiene stock negativo";reporte.push_back(s.str());++errores;}
        return true;
    });
    std::ostringstream resumen;
    resumen<<"\nREPORTE DE INTEGRIDAD DEL SISTEMA\n"
           <<"Vehiculos verificados : "<<vehiculos<<"\n"
           <<"Mecanicos verificados : "<<mecanicos<<"\n"
           <<"Repuestos verificados : "<<repuestos<<"\n"
           <<"Ordenes verificadas    : "<<ordenes<<"\n\n"
           <<"Problemas encontrados : "<<errores<<"\n"
           <<"Estado: "<<(errores==0?"SISTEMA INTEGRO":"SISTEMA CON PROBLEMAS");
    reporte.push_back(resumen.str());
    return errores==0;
}

bool OperacionesTaller::crearBackup(std::string& ruta) {
    const std::string fechaHora=Formatos::fecha(std::time(nullptr));
    std::time_t ahora=std::time(nullptr);
    std::tm tmValor{};
#ifdef _WIN32
    localtime_s(&tmValor,&ahora);
#else
    const std::tm* p=std::localtime(&ahora);if(!p)return false;tmValor=*p;
#endif
    std::ostringstream nombre;
    nombre<<"backup_"<<std::put_time(&tmValor,"%Y-%m-%d_%H-%M");
    ruta=nombre.str();
    (void)fechaHora;
    std::error_code ec;
    std::filesystem::create_directories(ruta,ec);
    if(ec)return false;
    for(const auto& item:std::filesystem::directory_iterator("datos",ec)){
        if(ec)return false;
        if(item.is_regular_file()&&item.path().extension()==".bin"){
            std::filesystem::copy_file(item.path(),std::filesystem::path(ruta)/item.path().filename(),
                std::filesystem::copy_options::overwrite_existing,ec);
            if(ec)return false;
        }
    }
    return true;
}

bool OperacionesTaller::historialPorPlaca(const char* placa,std::vector<std::string>& reporte) {
    reporte.clear();
    Vehiculo v;
    bool encontrado=false;
    if(!GestorArchivos::recorrer<Vehiculo>(Rutas::VEHICULOS,[&](const Vehiculo& x){
        if(!x.getEliminado()&&std::strcmp(x.getPlaca(),placa)==0){v=x;encontrado=true;return false;}
        return true;
    })||!encontrado)return false;
    std::ostringstream titulo;titulo<<"Vehiculo "<<v.getPlaca()<<" - "<<v.getNombrePropietario();reporte.push_back(titulo.str());
    float facturado=0;
    GestorArchivos::recorrer<OrdenServicio>(Rutas::ORDENES,[&](const OrdenServicio& o){
        if(o.getEliminado()||o.getIdVehiculo()!=v.getId())return true;
        Mecanico m;GestorArchivos::leerPorID(Rutas::MECANICOS,o.getIdMecanico(),m);
        float total=o.getManoObra();
        GestorArchivos::recorrer<DetalleOrden>(Rutas::DETALLES,[&](const DetalleOrden& d){
            if(!d.getEliminado()&&d.getIdOrden()==o.getId())total+=d.getCantidad()*d.getPrecioHistorico();
            return true;
        });
        std::ostringstream s;s<<"Orden "<<o.getId()<<" | "<<o.getFechaApertura()<<" | "
            <<m.getNombre()<<" | "<<o.getEstado()<<" | "<<dinero(total);
        reporte.push_back(s.str());
        if(std::strcmp(o.getEstado(),"CERRADA")==0)facturado+=total;
        return true;
    });
    reporte.push_back("Total facturado cerrado: "+dinero(facturado));
    return true;
}

bool OperacionesTaller::repuestosMasUtilizados(std::vector<std::string>& reporte) {
    reporte.clear();
    struct Uso { Repuesto repuesto; int unidades; };
    std::vector<Uso> usos;
    if(!GestorArchivos::recorrer<Repuesto>(Rutas::REPUESTOS,[&](const Repuesto& r){
        int unidades=0;
        GestorArchivos::recorrer<DetalleOrden>(Rutas::DETALLES,[&](const DetalleOrden& d){
            if(!d.getEliminado()&&d.getIdRepuesto()==r.getId()){
                OrdenServicio o;
                if(GestorArchivos::leerPorID(Rutas::ORDENES,d.getIdOrden(),o)&&
                   std::strcmp(o.getEstado(),"CERRADA")==0) unidades+=d.getCantidad();
            }
            return true;
        });
        if(unidades>0) usos.push_back({r,unidades});
        return true;
    }))return false;
    std::sort(usos.begin(),usos.end(),[](const Uso&a,const Uso&b){return a.unidades>b.unidades;});
    for(size_t i=0;i<usos.size()&&i<10;++i){
        std::ostringstream s;s<<usos[i].repuesto.getCodigo()<<" "<<usos[i].repuesto.getNombre()
            <<" - "<<usos[i].unidades<<" unidades";reporte.push_back(s.str());
    }
    return true;
}

bool OperacionesTaller::facturacionMecanicos(std::vector<std::string>& reporte) {
    reporte.clear();
    return GestorArchivos::recorrer<Mecanico>(Rutas::MECANICOS,[&](const Mecanico& m){
        int cantidad=0;float manoObra=0,repuestosUsados=0;
        GestorArchivos::recorrer<OrdenServicio>(Rutas::ORDENES,[&](const OrdenServicio& o){
            if(o.getIdMecanico()!=m.getId()||std::strcmp(o.getEstado(),"CERRADA")!=0)return true;
            ++cantidad;manoObra+=o.getManoObra();
            GestorArchivos::recorrer<DetalleOrden>(Rutas::DETALLES,[&](const DetalleOrden& d){
                if(!d.getEliminado()&&d.getIdOrden()==o.getId())
                    repuestosUsados+=d.getCantidad()*d.getPrecioHistorico();
                return true;
            });
            return true;
        });
        std::ostringstream s;s<<m.getNombre()<<(m.getEliminado()?" (BAJA)":"")
            <<" | ordenes "<<cantidad<<" | mano obra "<<dinero(manoObra)
            <<" | repuestos "<<dinero(repuestosUsados);
        reporte.push_back(s.str());return true;
    });
}
