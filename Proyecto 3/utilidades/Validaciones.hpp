#ifndef TALLER_MECANICO_V3_VALIDACIONES_HPP
#define TALLER_MECANICO_V3_VALIDACIONES_HPP

class Validaciones {
private:
    Validaciones() = delete;
    Validaciones(const Validaciones&) = delete;
    Validaciones& operator=(const Validaciones&) = delete;
    Validaciones(Validaciones&&) = delete;
    Validaciones& operator=(Validaciones&&) = delete;
public:
    static bool placa(const char* texto) noexcept;
    static bool cedula(const char* texto) noexcept;
    static bool fechaISO(const char* texto) noexcept;
    static bool textoNoVacio(const char* texto) noexcept;
    static bool contieneIgnorandoMayusculas(const char* texto, const char* parte) noexcept;
};

#endif
