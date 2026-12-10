#include "Interfaz.hpp"
#include "../taller/OperacionesTaller.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"
#include "../mecanicos/OperacionesMecanicos.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../utilidades/Resultado.hpp"
#include <iostream>
#include <iomanip>
#include <limits>
#include <vector>

namespace {
void imprimirLineas(const std::vector<std::string>& lineas) {
    for(const std::string& linea:lineas) std::cout<<linea<<'\n';
}
}

int Interfaz::leerEntero(const char* mensaje) {
    int valor;
    for(;;){
        std::cout<<mensaje;
        if(std::cin>>valor){std::cin.ignore((std::numeric_limits<std::streamsize>::max)(),'\n');return valor;}
        if(std::cin.eof()) return 0;
        std::cin.clear();std::cin.ignore((std::numeric_limits<std::streamsize>::max)(),'\n');
        std::cout<<"Entrada invalida.\n";
    }
}
float Interfaz::leerDecimal(const char* mensaje) {
    float valor;
    for(;;){
        std::cout<<mensaje;
        if(std::cin>>valor){std::cin.ignore((std::numeric_limits<std::streamsize>::max)(),'\n');return valor;}
        if(std::cin.eof()) return -1.0f;
        std::cin.clear();std::cin.ignore((std::numeric_limits<std::streamsize>::max)(),'\n');
        std::cout<<"Entrada invalida.\n";
    }
}
bool Interfaz::leerTexto(const char* mensaje,char* destino,unsigned long capacidad) {
    std::cout<<mensaje;
    std::cin.getline(destino,static_cast<std::streamsize>(capacidad));
    if(std::cin.fail()){
        if(std::cin.eof())return false;
        std::cin.clear();std::cin.ignore((std::numeric_limits<std::streamsize>::max)(),'\n');
        std::cout<<"Texto demasiado largo.\n";return false;
    }
    return true;
}
void Interfaz::mostrarResultado(int r) {
    switch(static_cast<Resultado>(r)){
        case Resultado::EXITO: std::cout<<"Operacion completada.\n";break;
        case Resultado::NO_EXISTE: std::cout<<"ID inexistente.\n";break;
        case Resultado::ELIMINADO: std::cout<<"El registro ya fue dado de baja.\n";break;
        case Resultado::DUPLICADO: std::cout<<"Dato duplicado.\n";break;
        case Resultado::DATO_INVALIDO: std::cout<<"Datos invalidos.\n";break;
        case Resultado::TIENE_REFERENCIAS: std::cout<<"No se puede eliminar: existen referencias.\n";break;
        case Resultado::STOCK_INSUFICIENTE: std::cout<<"Stock insuficiente.\n";break;
        case Resultado::ESTADO_INVALIDO: std::cout<<"El estado actual no permite esta operacion.\n";break;
        case Resultado::LIMITE_ALCANZADO: std::cout<<"Limite de 15 lineas alcanzado.\n";break;
        case Resultado::ARCHIVO_ERROR: std::cout<<"Error al abrir o escribir el archivo.\n";break;
    }
}

void Interfaz::ejecutar() {
    Taller taller;
    std::cout<<"\n===== SISTEMA DE GESTION DE TALLER =====\n";
    if(OperacionesTaller::cargar(taller)) std::cout<<"Taller: "<<taller.getNombre()<<'\n';
    bool salir=false;
    while(!salir){
        std::cout<<"\n1. Gestion de Vehiculos\n2. Gestion de Mecanicos\n"
                 <<"3. Inventario de Repuestos\n4. Ordenes de Servicio\n"
                 <<"5. Reportes\n6. Mantenimiento\n0. Salir\n";
        const int opcion=leerEntero("Opcion: ");
        switch(opcion){
            case 1:menuVehiculos();break;
            case 2:menuMecanicos();break;
            case 3:menuRepuestos();break;
            case 4:menuOrdenes();break;
            case 5:
                std::cout<<"\n1. Historial vehiculo\n2. Repuestos mas utilizados\n3. Facturacion mecanicos\n";
                menuReportes();break;
            case 6:
                std::cout<<"\n1. Integridad\n2. Backup\n";
                menuMantenimiento();break;
            case 0:salir=true;std::cout<<"Hasta luego.\n";break;
            default:std::cout<<"Opcion invalida.\n";break;
        }
    }
}

void Interfaz::menuVehiculos() {
    std::cout<<"\n1. Registrar\n2. Buscar por placa\n3. Buscar por ID\n4. Listar activos\n5. Eliminar\n";
    const int op=leerEntero("Opcion: ");
    if(op==1){
        char placa[10]{},marca[50]{},modelo[50]{},propietario[100]{},cedula[20]{},telefono[20]{};
        if(!leerTexto("Placa: ",placa,sizeof placa)||!leerTexto("Marca: ",marca,sizeof marca)||
           !leerTexto("Modelo: ",modelo,sizeof modelo))return;
        const int anio=leerEntero("Anio: "),km=leerEntero("Kilometraje: ");
        if(!leerTexto("Propietario: ",propietario,sizeof propietario)||
           !leerTexto("Cedula propietario: ",cedula,sizeof cedula)||
           !leerTexto("Telefono: ",telefono,sizeof telefono))return;
        Vehiculo v(placa,marca,modelo,anio,km,propietario,cedula,telefono);
        mostrarResultado(static_cast<int>(OperacionesVehiculos::registrar(v)));
    }else if(op==2){
        char placa[10]{};if(!leerTexto("Placa: ",placa,sizeof placa))return;
        Vehiculo v;
        const bool hallado=OperacionesVehiculos::obtenerPorPlaca(placa,v);
        if(hallado)
            std::cout<<v.getId()<<" - "<<v.getPlaca()<<" - "<<v.getMarca()<<" "<<v.getModelo()<<"\n";
        else std::cout<<"Vehiculo no encontrado o dado de baja.\n";
    }else if(op==3){
        const int id=leerEntero("ID: ");Vehiculo v;std::streamoff posicion=0;
        const Resultado r=OperacionesVehiculos::obtenerPorID(id,v,&posicion);
        if(id>0&&(r==Resultado::EXITO||r==Resultado::ELIMINADO)){
            std::cout<<"Posicion de lectura: "<<posicion<<" bytes\n";
        }
        mostrarResultado(static_cast<int>(r));
        if(r==Resultado::EXITO)std::cout<<v.getId()<<" - "<<v.getPlaca()<<" - "<<v.getNombrePropietario()<<"\n";
    }else if(op==4){
        std::vector<Vehiculo> xs;if(!OperacionesVehiculos::listar(xs)){std::cout<<"Error leyendo vehiculos.\n";return;}
        for(const Vehiculo& v:xs)std::cout<<v.getId()<<" - "<<v.getPlaca()<<" - "<<v.getNombrePropietario()<<" - "<<v.getKilometraje()<<" km\n";
    }else if(op==5)mostrarResultado(static_cast<int>(OperacionesVehiculos::eliminar(leerEntero("ID: "))));
}

void Interfaz::menuMecanicos() {
    std::cout<<"\n1. Registrar\n2. Listar\n3. Dar de baja\n";
    const int op=leerEntero("Opcion: ");
    if(op==1){
        char n[100]{},c[20]{},e[20]{};
        if(!leerTexto("Nombre: ",n,sizeof n)||!leerTexto("Cedula: ",c,sizeof c)||
           !leerTexto("Especialidad: ",e,sizeof e))return;
        Mecanico m(n,c,e,"2026-01-01");mostrarResultado(static_cast<int>(OperacionesMecanicos::registrar(m)));
    }else if(op==2){
        std::vector<Mecanico> xs;if(!OperacionesMecanicos::listar(xs)){std::cout<<"Error leyendo mecanicos.\n";return;}
        for(const Mecanico& m:xs)std::cout<<m.getId()<<" - "<<m.getNombre()<<(m.getEliminado()?" (BAJA)":"")<<"\n";
    }else if(op==3)mostrarResultado(static_cast<int>(OperacionesMecanicos::darDeBaja(leerEntero("ID: "))));
}

void Interfaz::menuRepuestos() {
    std::cout<<"\n1. Registrar\n2. Listar\n3. Entrada\n4. Cambiar precio\n5. Eliminar\n";
    const int op=leerEntero("Opcion: ");
    if(op==1){
        char c[20]{},n[100]{},m[50]{};
        if(!leerTexto("Codigo: ",c,sizeof c)||!leerTexto("Nombre: ",n,sizeof n)||!leerTexto("Marca: ",m,sizeof m))return;
        const float precio=leerDecimal("Precio: ");
        const int stock=leerEntero("Stock: ");
        const int minimo=leerEntero("Stock minimo: ");
        Repuesto r(c,n,m,precio,stock,minimo);
        mostrarResultado(static_cast<int>(OperacionesRepuestos::registrar(r)));
    }else if(op==2){
        std::vector<Repuesto> xs;if(!OperacionesRepuestos::listar(xs)){std::cout<<"Error leyendo repuestos.\n";return;}
        for(const Repuesto& r:xs)std::cout<<r.getId()<<" - "<<r.getCodigo()<<" "<<r.getNombre()<<" | "<<r.getStock()
            <<(r.getStock()<=r.getStockMinimo()?" BAJO STOCK":"")<<"\n";
    }else if(op==3){
        const int id=leerEntero("ID: "),cantidad=leerEntero("Cantidad: ");
        mostrarResultado(static_cast<int>(OperacionesRepuestos::registrarEntrada(id,cantidad)));
    }else if(op==4){
        const int id=leerEntero("ID: ");const float precio=leerDecimal("Precio: ");
        mostrarResultado(static_cast<int>(OperacionesRepuestos::cambiarPrecio(id,precio)));
    }
    else if(op==5)mostrarResultado(static_cast<int>(OperacionesRepuestos::eliminar(leerEntero("ID: "))));
}

void Interfaz::menuOrdenes() {
    std::cout<<"\n1. Abrir\n2. Agregar repuesto\n3. Quitar repuesto\n4. Cerrar\n5. Anular\n6. Ver/total\n";
    const int op=leerEntero("Opcion: ");
    if(op==1){
        const int iv=leerEntero("ID vehiculo: "),im=leerEntero("ID mecanico: ");
        char falla[200]{};if(!leerTexto("Falla: ",falla,sizeof falla))return;
        int id=0;const Resultado r=OperacionesOrdenes::abrir(iv,im,falla,leerEntero("Kilometraje: "),id);
        mostrarResultado(static_cast<int>(r));
    }else if(op==2){
        const int idOrden=leerEntero("ID orden: "),idRepuesto=leerEntero("ID repuesto: ");
        const int cantidad=leerEntero("Cantidad: ");
        mostrarResultado(static_cast<int>(OperacionesOrdenes::agregarRepuesto(idOrden,idRepuesto,cantidad)));
    }else if(op==3){
        const int idOrden=leerEntero("ID orden: "),idRepuesto=leerEntero("ID repuesto: ");
        mostrarResultado(static_cast<int>(OperacionesOrdenes::quitarRepuesto(idOrden,idRepuesto)));
    }else if(op==4){
        const int idOrden=leerEntero("ID orden: ");const float manoObra=leerDecimal("Mano de obra: ");
        mostrarResultado(static_cast<int>(OperacionesOrdenes::cerrar(idOrden,manoObra)));
    }else if(op==5){
        const int idOrden=leerEntero("ID orden: ");
        mostrarResultado(static_cast<int>(OperacionesOrdenes::anular(idOrden)));
    }
    else if(op==6){
        OrdenServicio o;const Resultado r=OperacionesOrdenes::obtenerPorID(leerEntero("ID orden: "),o);
        if(r!=Resultado::EXITO)return;
        Vehiculo v;Mecanico m;
        if(OperacionesVehiculos::obtenerPorID(o.getIdVehiculo(),v)!=Resultado::EXITO||
           OperacionesMecanicos::obtenerPorID(o.getIdMecanico(),m)!=Resultado::EXITO)return;
        std::cout<<"Orden "<<o.getId()<<" - "<<v.getPlaca()<<" - "<<m.getNombre()<<" - "<<o.getEstado()<<"\n";
        std::vector<DetalleOrden> ds;OperacionesOrdenes::listarDetalles(o.getId(),ds);
        for(const DetalleOrden& d:ds){Repuesto p;if(OperacionesRepuestos::obtenerPorID(d.getIdRepuesto(),p)==Resultado::EXITO)
            std::cout<<"  "<<p.getNombre()<<" x"<<d.getCantidad()<<" @ "<<std::fixed<<std::setprecision(2)<<d.getPrecioHistorico()<<'\n';}
        std::cout<<"Total: "<<std::fixed<<std::setprecision(2)<<OperacionesOrdenes::calcularTotal(o.getId())<<"\n";
    }
}

void Interfaz::menuReportes() {
    const int op=leerEntero("Opcion: ");std::vector<std::string> salida;bool ok=false;
    if(op==1){char placa[10]{};if(!leerTexto("Placa: ",placa,sizeof placa))return;ok=OperacionesTaller::historialPorPlaca(placa,salida);}
    else if(op==2)ok=OperacionesTaller::repuestosMasUtilizados(salida);
    else if(op==3)ok=OperacionesTaller::facturacionMecanicos(salida);
    if(!ok){if(op==1)std::cout<<"Vehiculo no encontrado.\n";return;}
    if(op==1)std::cout<<'\n';
    else if(op==2)std::cout<<"\nRepuestos mas utilizados en ordenes cerradas:\n";
    else if(op==3)std::cout<<"\nReporte por mecanico\n";
    imprimirLineas(salida);
}
void Interfaz::menuMantenimiento() {
    const int op=leerEntero("Opcion: ");
    if(op==1){std::vector<std::string> reporte;OperacionesTaller::verificarIntegridad(reporte);imprimirLineas(reporte);}
    else if(op==2){std::string ruta;if(OperacionesTaller::crearBackup(ruta))std::cout<<"Backup creado en "<<ruta<<'\n';else std::cout<<"Error creando backup.\n";}
}
