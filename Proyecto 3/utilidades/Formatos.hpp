#ifndef TALLER_MECANICO_V3_FORMATOS_HPP
#define TALLER_MECANICO_V3_FORMATOS_HPP

#include <ctime>
#include <string>

class Formatos {
private:
    Formatos() = delete;
    Formatos(const Formatos&) = delete;
    Formatos& operator=(const Formatos&) = delete;
    Formatos(Formatos&&) = delete;
    Formatos& operator=(Formatos&&) = delete;
public:
    static std::string fecha(time_t instante);
    static bool igualesIgnorandoMayusculas(const char* a, const char* b) noexcept;
};

#endif
