#include "Entidades.h"
#include "Persistencia.h"
#include "Logica.h"
#include <iostream>
#include <iomanip>
#include <cstring>
#include <ctime>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <filesystem>

using namespace std;

static void copiar(char* dst, size_t n, const char* src) {
    if (n == 0) return;
    if (!src) { dst[0] = '\0'; return; }
    strncpy(dst, src, n - 1);
    dst[n - 1] = '\0';
}

static void fecha(char dst[11]) {
    time_t t = time(nullptr);
    tm* p = localtime(&t);
    strftime(dst, 11, "%Y-%m-%d", p);
}

static string linea(const string& texto) {
    cout << texto;
    string s;
    getline(cin, s);
    return s;
}

static int entero(const string& texto) {
    cout << texto;
    int x;
    cin >> x;
    cin.ignore(1000, '\n');
    return x;
}

static float decimal(const string& texto) {
    cout << texto;
    float x;
    cin >> x;
    cin.ignore(1000, '\n');
    return x;
}

static void mensajeResultado(Resultado r) {
    switch (r) {
        case Resultado::EXITO: cout << "Operacion completada.\n"; break;
        case Resultado::NO_EXISTE: cout << "ID inexistente.\n"; break;
        case Resultado::ELIMINADO: cout << "El registro ya fue dado de baja.\n"; break;
        case Resultado::DUPLICADO: cout << "Dato duplicado.\n"; break;
        case Resultado::DATO_INVALIDO: cout << "Datos invalidos.\n"; break;
        case Resultado::TIENE_REFERENCIAS: cout << "No se puede eliminar: existen referencias.\n"; break;
        case Resultado::STOCK_INSUFICIENTE: cout << "Stock insuficiente.\n"; break;
        case Resultado::ESTADO_INVALIDO: cout << "El estado actual no permite esta operacion.\n"; break;
        case Resultado::LIMITE_ALCANZADO: cout << "Limite de 15 lineas alcanzado.\n"; break;
        case Resultado::ARCHIVO_ERROR: cout << "Error al abrir o escribir el archivo.\n"; break;
    }
}

static void sembrarDatos() {
    ArchivoHeader hv, hm, hr, ho, hd;
    if (!Persistencia::leerHeader("datos/vehiculos.bin", hv) ||
        !Persistencia::leerHeader("datos/mecanicos.bin", hm) ||
        !Persistencia::leerHeader("datos/repuestos.bin", hr) ||
        !Persistencia::leerHeader("datos/ordenes.bin", ho) ||
        !Persistencia::leerHeader("datos/detalles.bin", hd)) return;

    if (hv.cantidadRegistros == 0) {
        const char* placas[]={"AA111AA","BB222BB","CC333CC","DD444DD","EE555EE","FF666FF","GG777GG","HH888HH"};
        for (int i=0;i<8;++i) {
            Vehiculo v={};
            copiar(v.placa,sizeof(v.placa),placas[i]);
            copiar(v.marca,sizeof(v.marca),i%2?"Chevrolet":"Toyota");
            copiar(v.modelo,sizeof(v.modelo),i%2?"Aveo":"Corolla");
            v.anio=2018+(i%5); v.kilometraje=10000+i*2500;
            copiar(v.nombrePropietario,sizeof(v.nombrePropietario),"Cliente ");
            char suf[20]; sprintf(suf,"%d",i+1); strcat(v.nombrePropietario,suf);
            copiar(v.cedulaPropietario,sizeof(v.cedulaPropietario),"V-123450");
            copiar(v.telefonoPropietario,sizeof(v.telefonoPropietario),"0414-1000000");
            int id; Persistencia::guardarVehiculo(v,id);
        }
    }
    if (hm.cantidadRegistros==0) {
        const char* nombres[]={"Jose Perez","Ana Villalobos","Luis Fuenmayor","Maria Gomez"};
        const char* especial[]={"MOTOR","FRENOS","ELECTRICIDAD","GENERAL"};
        for(int i=0;i<4;++i){
            Mecanico m={}; copiar(m.nombre,sizeof(m.nombre),nombres[i]); char ced[20]; sprintf(ced,"V-%d",100+i);
            copiar(m.cedula,sizeof(m.cedula),ced); copiar(m.especialidad,sizeof(m.especialidad),especial[i]);
            copiar(m.fechaIngreso,sizeof(m.fechaIngreso),"2024-01-10"); int id; Persistencia::guardarMecanico(m,id);
        }
        Mecanico baja; Persistencia::leerMecanico(4,baja); Persistencia::eliminarMecanicoLogico(4);
    }
    if (hr.cantidadRegistros==0) {
        const char* codigos[]={"ACE-001","FIL-002","BUJ-003","PAST-004","BAT-005","COR-006","AMO-007","FRE-008","ACEITE09","FILTRO10","BOMB11","LLAN12","DISC13","SEN14","VALV15"};
        for(int i=0;i<15;++i){
            Repuesto r={}; copiar(r.codigo,sizeof(r.codigo),codigos[i]); copiar(r.nombre,sizeof(r.nombre),"Repuesto ");
            char suf[20]; sprintf(suf,"%d",i+1); strcat(r.nombre,suf); copiar(r.marca,sizeof(r.marca),"Marca");
            r.precio=10.5f+i*3.25f; r.stock=30+i*2; r.stockMinimo=5; int id; Persistencia::guardarRepuesto(r,id);
        }
    }
    if (ho.cantidadRegistros==0) {
        char hoy[11]; fecha(hoy);
        for(int i=0;i<10;++i){
            const int vehiculosPre[] = {1,2,4,5,6,7,8,1,2,4};
            OrdenServicio o={}; o.idVehiculo=vehiculosPre[i]; o.idMecanico=1+(i%3);
            copiar(o.fechaApertura,sizeof(o.fechaApertura),hoy); copiar(o.fechaCierre,sizeof(o.fechaCierre),"");
            copiar(o.estado,sizeof(o.estado),i<5?"ABIERTA":(i<8?"CERRADA":"ANULADA"));
            copiar(o.descripcionFalla,sizeof(o.descripcionFalla),"Revision y sustitucion de piezas");
            o.kilometrajeIngreso=10000+i*2500; o.manoObra=i<5?0:40+i*5;
            if(strcmp(o.estado,"CERRADA")==0) { copiar(o.fechaCierre,sizeof(o.fechaCierre),hoy); }
            int id; Persistencia::guardarOrden(o,id);
            if(i<6){
                for(int l=1;l<=4;++l){
                    DetalleOrden d={}; d.idOrden=id; d.idRepuesto=((i*4+l-1)%12)+1; d.cantidad=1+(l%3);
                    Repuesto r; Persistencia::leerRepuesto(d.idRepuesto,r); d.precioHistorico=r.precio;
                    int did; Persistencia::guardarDetalle(d,did); r.stock-=d.cantidad; Persistencia::sobrescribirRepuesto(r);
                }
            }
        }
    }
}

static void menuVehiculos() {
    cout << "\n1. Registrar\n2. Buscar por placa\n3. Buscar por ID\n4. Listar activos\n5. Eliminar\n";
    int op=entero("Opcion: ");
    if(op==1){
        Vehiculo v={}; copiar(v.placa,sizeof(v.placa),linea("Placa: ").c_str());
        copiar(v.marca,sizeof(v.marca),linea("Marca: ").c_str()); copiar(v.modelo,sizeof(v.modelo),linea("Modelo: ").c_str());
        v.anio=entero("Anio: "); v.kilometraje=entero("Kilometraje: ");
        copiar(v.nombrePropietario,sizeof(v.nombrePropietario),linea("Propietario: ").c_str());
        copiar(v.cedulaPropietario,sizeof(v.cedulaPropietario),linea("Cedula propietario: ").c_str());
        copiar(v.telefonoPropietario,sizeof(v.telefonoPropietario),linea("Telefono: ").c_str());
        mensajeResultado(registrarVehiculo(v));
    } else if(op==2){
        Vehiculo v; if(buscarVehiculoPorPlaca(linea("Placa: ").c_str(),v))
            cout<<v.id<<" - "<<v.placa<<" - "<<v.marca<<" "<<v.modelo<<"\n";
        else cout<<"Vehiculo no encontrado o dado de baja.\n";
    } else if(op==3){
        int id=entero("ID: ");
        Vehiculo v;
        Resultado r=obtenerVehiculoPorID(id,v);
        if (id > 0 && (r == Resultado::EXITO || r == Resultado::ELIMINADO)) {
            const std::streamoff posicion =
                static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
                static_cast<std::streamoff>(id - 1) * sizeof(Vehiculo);
            cout<<"Posicion de lectura: "<<posicion<<" bytes\n";
        }
        mensajeResultado(r);
        if(r==Resultado::EXITO)
            cout<<v.id<<" - "<<v.placa<<" - "<<v.nombrePropietario<<"\n";
    } else if(op==4){
        vector<Vehiculo> xs; listarVehiculosActivos(xs);
        for(auto& v:xs) cout<<v.id<<" - "<<v.placa<<" - "<<v.nombrePropietario<<" - "<<v.kilometraje<<" km\n";
    } else if(op==5){
        mensajeResultado(eliminarVehiculo(entero("ID: ")));
    }
}

static void menuMecanicos(){
    cout<<"\n1. Registrar\n2. Listar\n3. Dar de baja\n";
    int op=entero("Opcion: ");
    if(op==1){
        Mecanico m={}; copiar(m.nombre,sizeof(m.nombre),linea("Nombre: ").c_str());
        copiar(m.cedula,sizeof(m.cedula),linea("Cedula: ").c_str());
        copiar(m.especialidad,sizeof(m.especialidad),linea("Especialidad: ").c_str());
        copiar(m.fechaIngreso,sizeof(m.fechaIngreso),"2026-01-01");
        mensajeResultado(registrarMecanico(m));
    } else if(op==2){
        vector<Mecanico> xs; listarMecanicos(xs);
        for(auto&m:xs)cout<<m.id<<" - "<<m.nombre<<(m.eliminado?" (BAJA)":"")<<"\n";
    } else if(op==3) mensajeResultado(darBajaMecanico(entero("ID: ")));
}

static void menuRepuestos(){
    cout<<"\n1. Registrar\n2. Listar\n3. Entrada\n4. Cambiar precio\n5. Eliminar\n";
    int op=entero("Opcion: ");
    if(op==1){
        Repuesto r={}; copiar(r.codigo,sizeof(r.codigo),linea("Codigo: ").c_str());
        copiar(r.nombre,sizeof(r.nombre),linea("Nombre: ").c_str()); copiar(r.marca,sizeof(r.marca),linea("Marca: ").c_str());
        r.precio=decimal("Precio: "); r.stock=entero("Stock: "); r.stockMinimo=entero("Stock minimo: ");
        mensajeResultado(registrarRepuesto(r));
    } else if(op==2){
        vector<Repuesto> xs; listarRepuestosActivos(xs);
        for(auto&r:xs)cout<<r.id<<" - "<<r.codigo<<" "<<r.nombre<<" | "<<r.stock<<(r.stock<=r.stockMinimo?" BAJO STOCK":"")<<"\n";
    } else if(op==3) mensajeResultado(registrarEntradaRepuesto(entero("ID: "),entero("Cantidad: ")));
    else if(op==4) mensajeResultado(cambiarPrecioRepuesto(entero("ID: "),decimal("Precio: ")));
    else if(op==5) mensajeResultado(eliminarRepuesto(entero("ID: ")));
}

static void menuOrdenes(){
    cout<<"\n1. Abrir\n2. Agregar repuesto\n3. Quitar repuesto\n4. Cerrar\n5. Anular\n6. Ver/total\n";
    int op=entero("Opcion: ");
    if(op==1) mensajeResultado(abrirOrden(entero("ID vehiculo: "),entero("ID mecanico: "),linea("Falla: ").c_str(),entero("Kilometraje: ")));
    else if(op==2) mensajeResultado(agregarRepuesto(entero("ID orden: "),entero("ID repuesto: "),entero("Cantidad: ")));
    else if(op==3) mensajeResultado(quitarRepuesto(entero("ID orden: "),entero("ID repuesto: ")));
    else if(op==4) mensajeResultado(cerrarOrden(entero("ID orden: "),decimal("Mano de obra: ")));
    else if(op==5) mensajeResultado(anularOrden(entero("ID orden: ")));
    else if(op==6){
        int id=entero("ID orden: "); OrdenServicio o;
        if(Persistencia::leerOrden(id,o)){
            Vehiculo v; Mecanico m; Persistencia::leerVehiculo(o.idVehiculo,v); Persistencia::leerMecanico(o.idMecanico,m);
            cout<<"Orden "<<o.id<<" - "<<v.placa<<" - "<<m.nombre<<" - "<<o.estado<<"\n";
            vector<DetalleOrden> ds; listarDetallesOrden(id,ds);
            for(auto&d:ds){Repuesto r;Persistencia::leerRepuesto(d.idRepuesto,r);cout<<"  "<<r.nombre<<" x"<<d.cantidad<<" @ "<<fixed<<setprecision(2)<<d.precioHistorico<<"\n";}
            cout<<"Total: "<<fixed<<setprecision(2)<<calcularTotalOrden(id)<<"\n";
        }
    }
}

static void reporteHistorial(){
    Vehiculo v;
    if(!buscarVehiculoPorPlaca(linea("Placa: ").c_str(),v)){cout<<"Vehiculo no encontrado.\n";return;}
    cout<<"\nVehiculo "<<v.placa<<" - "<<v.nombrePropietario<<"\n";
    ArchivoHeader h; Persistencia::leerHeader("datos/ordenes.bin",h); float facturado=0;
    for(int i=1;i<h.proximoID;++i){OrdenServicio o;if(Persistencia::leerOrden(i,o)&&o.idVehiculo==v.id){
        Mecanico m;Persistencia::leerMecanico(o.idMecanico,m);float total=calcularTotalOrden(i);
        cout<<"Orden "<<o.id<<" | "<<o.fechaApertura<<" | "<<m.nombre<<" | "<<o.estado<<" | "<<fixed<<setprecision(2)<<total<<"\n";
        if(strcmp(o.estado,"CERRADA")==0)facturado+=total;
    }} cout<<"Total facturado cerrado: "<<fixed<<setprecision(2)<<facturado<<"\n";
}

static void reporteMasUtilizados(){
    vector<pair<int,int>> uso;
    ArchivoHeader hd,hp;Persistencia::leerHeader("datos/detalles.bin",hd);Persistencia::leerHeader("datos/repuestos.bin",hp);
    for(int r=1;r<hp.proximoID;++r){int unidades=0;
        for(int i=1;i<hd.proximoID;++i){DetalleOrden d;OrdenServicio o;if(Persistencia::leerDetalle(i,d)&&!d.eliminado&&d.idRepuesto==r&&Persistencia::leerOrden(d.idOrden,o)&&strcmp(o.estado,"CERRADA")==0)unidades+=d.cantidad;}
        if(unidades>0)uso.push_back({r,unidades});
    }
    sort(uso.begin(),uso.end(),[](auto&a,auto&b){return a.second>b.second;});
    cout<<"\nRepuestos mas utilizados en ordenes cerradas:\n";
    int n=0;for(auto&p:uso){if(n++==10)break;Repuesto r;Persistencia::leerRepuesto(p.first,r);cout<<r.codigo<<" "<<r.nombre<<" - "<<p.second<<" unidades\n";}
}

static void reporteMecanicos(){
    cout<<"\nReporte por mecanico\n";
    vector<Mecanico> ms;listarMecanicos(ms);
    for(auto&m:ms){int cerradas=0;float mo=0,repuestos=0;
        ArchivoHeader h;Persistencia::leerHeader("datos/ordenes.bin",h);
        for(int i=1;i<h.proximoID;++i){OrdenServicio o;if(Persistencia::leerOrden(i,o)&&o.idMecanico==m.id&&strcmp(o.estado,"CERRADA")==0){++cerradas;mo+=o.manoObra;vector<DetalleOrden>ds;listarDetallesOrden(i,ds);for(auto&d:ds)repuestos+=d.cantidad*d.precioHistorico;}}
        cout<<m.nombre<<(m.eliminado?" (BAJA)":"")<<" | ordenes "<<cerradas<<" | mano obra "<<fixed<<setprecision(2)<<mo<<" | repuestos "<<repuestos<<"\n";
    }
}

int main(){
    srand((unsigned)time(nullptr));
    if(!Persistencia::inicializarSistemaDeArchivos()){cerr<<"Error inicializando datos.\n";return 1;}
    sembrarDatos();
    Taller taller;Persistencia::cargarTaller(taller);
    cout<<"\n===== SISTEMA DE GESTION DE TALLER =====\n";
    cout<<"Taller: "<<taller.nombre<<"\n";
    while(true){
        cout<<"\n1. Gestion de Vehiculos\n2. Gestion de Mecanicos\n3. Inventario de Repuestos\n";
        cout<<"4. Ordenes de Servicio\n5. Reportes\n6. Mantenimiento\n0. Salir\n";
        int op=entero("Opcion: ");
        if(op==0)break;
        if(op==1)menuVehiculos();
        else if(op==2)menuMecanicos();
        else if(op==3)menuRepuestos();
        else if(op==4)menuOrdenes();
        else if(op==5){
            cout<<"\n1. Historial vehiculo\n2. Repuestos mas utilizados\n3. Facturacion mecanicos\n";
            int r=entero("Opcion: ");
            if(r==1)reporteHistorial();else if(r==2)reporteMasUtilizados();else if(r==3)reporteMecanicos();
        } else if(op==6){
            cout<<"\n1. Integridad\n2. Backup\n";int r=entero("Opcion: ");
            if(r==1)verificarIntegridad();else if(r==2){string ruta;if(Persistencia::crearBackup(ruta))cout<<"Backup creado en "<<ruta<<"\n";else cout<<"Error creando backup.\n";}
        }
        else cout<<"Opcion invalida.\n";
    }
    cout<<"Hasta luego.\n";
    return 0;
}
