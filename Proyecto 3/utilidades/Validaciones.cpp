#include "Validaciones.hpp"
#include <cctype>
#include <cstring>

bool Validaciones::placa(const char* s) noexcept {
    if (!s) return false;
    const size_t n = std::strlen(s);
    if (n < 6 || n > 7) return false;
    for (size_t i=0;i<n;++i) if (!std::isalnum(static_cast<unsigned char>(s[i]))) return false;
    return true;
}
bool Validaciones::cedula(const char* s) noexcept {
    if (!s || !*s) return false;
    size_t i=0;
    if ((s[0]=='V'||s[0]=='E'||s[0]=='J') && s[1]=='-') i=2;
    if (!s[i]) return false;
    for (;s[i];++i) if (!std::isdigit(static_cast<unsigned char>(s[i]))) return false;
    return true;
}
bool Validaciones::fechaISO(const char* s) noexcept {
    if (!s || std::strlen(s)!=10 || s[4]!='-' || s[7]!='-') return false;
    for(size_t i=0;i<10;++i) if(i!=4&&i!=7&&!std::isdigit(static_cast<unsigned char>(s[i]))) return false;
    const int mes=(s[5]-'0')*10+s[6]-'0';
    const int dia=(s[8]-'0')*10+s[9]-'0';
    return mes>=1&&mes<=12&&dia>=1&&dia<=31;
}
bool Validaciones::textoNoVacio(const char* s) noexcept { return s && s[0]!='\0'; }
bool Validaciones::contieneIgnorandoMayusculas(const char* texto,const char* parte) noexcept {
    if(!texto||!parte) return false;
    const size_t nt=std::strlen(texto), np=std::strlen(parte);
    if(np==0) return true;
    if(np>nt) return false;
    for(size_t i=0;i+np<=nt;++i){
        size_t j=0;
        while(j<np && std::tolower(static_cast<unsigned char>(texto[i+j]))==
                       std::tolower(static_cast<unsigned char>(parte[j]))) ++j;
        if(j==np) return true;
    }
    return false;
}
