#include "Formatos.hpp"
#include <cctype>
#include <cstring>
#include <iomanip>
#include <sstream>

std::string Formatos::fecha(time_t instante) {
    std::tm tmValor{};
#ifdef _WIN32
    localtime_s(&tmValor, &instante);
#else
    const std::tm* p=std::localtime(&instante);
    if(!p) return {};
    tmValor=*p;
#endif
    std::ostringstream salida;
    salida<<std::put_time(&tmValor,"%Y-%m-%d");
    return salida.str();
}
bool Formatos::igualesIgnorandoMayusculas(const char* a,const char* b) noexcept {
    if(!a||!b) return a==b;
    while(*a&&*b){
        if(std::tolower(static_cast<unsigned char>(*a))!=
           std::tolower(static_cast<unsigned char>(*b))) return false;
        ++a;++b;
    }
    return *a==*b;
}
