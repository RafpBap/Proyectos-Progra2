#include "Mecanico.hpp"
#include <cstring>

namespace {
template<size_t N>
bool copiar(char (&d)[N], const char* s) noexcept {
    if (!s || !*s || std::strlen(s) >= N) return false;
    std::strcpy(d, s);
    return true;
}
bool especialidadValida(const char* s) noexcept {
    return std::strcmp(s, "MOTOR") == 0 || std::strcmp(s, "FRENOS") == 0 ||
           std::strcmp(s, "ELECTRICIDAD") == 0 || std::strcmp(s, "SUSPENSION") == 0 ||
           std::strcmp(s, "GENERAL") == 0;
}
}
Mecanico::Mecanico() noexcept : id(0), nombre{}, cedula{}, especialidad{}, fechaIngreso{},
    eliminado(false), fechaCreacion(0), fechaUltimaModificacion(0) {}
Mecanico::Mecanico(const char* n, const char* c, const char* e, const char* f) noexcept : Mecanico() {
    copiar(nombre,n); copiar(cedula,c); setEspecialidad(e); setFechaIngreso(f);
}
int Mecanico::getId() const noexcept { return id; }
const char* Mecanico::getNombre() const noexcept { return nombre; }
const char* Mecanico::getCedula() const noexcept { return cedula; }
const char* Mecanico::getEspecialidad() const noexcept { return especialidad; }
const char* Mecanico::getFechaIngreso() const noexcept { return fechaIngreso; }
bool Mecanico::getEliminado() const noexcept { return eliminado; }
time_t Mecanico::getFechaCreacion() const noexcept { return fechaCreacion; }
time_t Mecanico::getFechaUltimaModificacion() const noexcept { return fechaUltimaModificacion; }
bool Mecanico::setId(int v) noexcept { if(v<0)return false;id=v;return true; }
bool Mecanico::setNombre(const char* v) noexcept { return copiar(nombre,v); }
bool Mecanico::setCedula(const char* v) noexcept { return copiar(cedula,v); }
bool Mecanico::setEspecialidad(const char* v) noexcept { if(!v || !especialidadValida(v)) return false; return copiar(especialidad,v); }
bool Mecanico::setFechaIngreso(const char* v) noexcept { return copiar(fechaIngreso,v); }
bool Mecanico::setEliminado(bool v) noexcept { eliminado=v;return true; }
bool Mecanico::setFechaCreacion(time_t v) noexcept { if(v<0)return false;fechaCreacion=v;return true; }
bool Mecanico::setFechaUltimaModificacion(time_t v) noexcept { if(v<0)return false;fechaUltimaModificacion=v;return true; }
bool Mecanico::estaCompleto() const noexcept { return nombre[0] && cedula[0] && especialidadValida(especialidad) && fechaIngreso[0]; }
size_t Mecanico::obtenerTamano() noexcept { return sizeof(Mecanico); }
