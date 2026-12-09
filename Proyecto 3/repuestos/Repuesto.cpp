#include "Repuesto.hpp"
#include <cmath>
#include <cstring>

namespace {
template<size_t N>
bool copiar(char (&d)[N], const char* s) noexcept {
    if (!s || !*s || std::strlen(s) >= N) return false;
    std::strcpy(d,s);
    return true;
}
}
Repuesto::Repuesto() noexcept : id(0), codigo{}, nombre{}, marca{}, precio(0), stock(0),
    stockMinimo(0), eliminado(false), fechaCreacion(0), fechaUltimaModificacion(0) {}
Repuesto::Repuesto(const char* c,const char* n,const char* m,float p,int s,int sm) noexcept : Repuesto() {
    copiar(codigo,c); copiar(nombre,n); copiar(marca,m); setPrecio(p); setStock(s); setStockMinimo(sm);
}
int Repuesto::getId() const noexcept { return id; }
const char* Repuesto::getCodigo() const noexcept { return codigo; }
const char* Repuesto::getNombre() const noexcept { return nombre; }
const char* Repuesto::getMarca() const noexcept { return marca; }
float Repuesto::getPrecio() const noexcept { return precio; }
int Repuesto::getStock() const noexcept { return stock; }
int Repuesto::getStockMinimo() const noexcept { return stockMinimo; }
bool Repuesto::getEliminado() const noexcept { return eliminado; }
time_t Repuesto::getFechaCreacion() const noexcept { return fechaCreacion; }
time_t Repuesto::getFechaUltimaModificacion() const noexcept { return fechaUltimaModificacion; }
bool Repuesto::setId(int v) noexcept { if(v<0)return false;id=v;return true; }
bool Repuesto::setNombre(const char* v) noexcept { return copiar(nombre,v); }
bool Repuesto::setMarca(const char* v) noexcept { return copiar(marca,v); }
bool Repuesto::setPrecio(float v) noexcept { if(!std::isfinite(v)||v<=0) return false; precio=v; return true; }
bool Repuesto::setStock(int v) noexcept { if(v<0) return false; stock=v; return true; }
bool Repuesto::setStockMinimo(int v) noexcept { if(v<0) return false; stockMinimo=v; return true; }
bool Repuesto::setEliminado(bool v) noexcept { eliminado=v;return true; }
bool Repuesto::setFechaCreacion(time_t v) noexcept { if(v<0)return false;fechaCreacion=v;return true; }
bool Repuesto::setFechaUltimaModificacion(time_t v) noexcept { if(v<0)return false;fechaUltimaModificacion=v;return true; }
bool Repuesto::estaCompleto() const noexcept { return codigo[0] && nombre[0] && marca[0] && std::isfinite(precio) && precio>0 && stock>=0 && stockMinimo>=0; }
size_t Repuesto::obtenerTamano() noexcept { return sizeof(Repuesto); }
