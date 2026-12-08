#ifndef TALLER_MECANICO_V3_GESTOR_ARCHIVOS_HPP
#define TALLER_MECANICO_V3_GESTOR_ARCHIVOS_HPP

#include "ArchivoHeader.hpp"
#include <ctime>
#include <fstream>
#include <limits>
#include <type_traits>

class GestorArchivos {
private:
    GestorArchivos() = delete;

public:
    static bool inicializar(const char* ruta);
    static bool inicializarTaller(const char* ruta);
    static bool leerHeader(const char* ruta, ArchivoHeader& header);
    static bool actualizarHeader(const char* ruta, const ArchivoHeader& header);
    static bool leerTaller(const char* ruta, class Taller& taller);
    static bool escribirTaller(const char* ruta, const class Taller& taller);

    template<typename T>
    static bool guardar(const char* ruta, T& registro) {
        static_assert(std::is_trivially_copyable<T>::value,
                      "GestorArchivos requiere tipos trivialmente copiables");
        ArchivoHeader h{};
        if (!leerHeader(ruta, h) || !headerValido(h) ||
            h.cantidadRegistros >= (std::numeric_limits<int>::max)() - 1) return false;
        std::streamoff posicion = 0;
        if (!calcularPosicion<T>(h.proximoID, posicion)) return false;
        std::ifstream existente(ruta, std::ios::binary | std::ios::ate);
        if (!existente || existente.tellg() != posicion) return false;

        const std::time_t ahora = std::time(nullptr);
        if (!registro.setId(h.proximoID) || !registro.setEliminado(false) ||
            !registro.setFechaCreacion(ahora) ||
            !registro.setFechaUltimaModificacion(ahora)) return false;

        std::fstream archivo(ruta, std::ios::binary | std::ios::in | std::ios::out);
        if (!archivo) return false;
        archivo.seekp(posicion, std::ios::beg);
        archivo.write(reinterpret_cast<const char*>(&registro), sizeof(T));
        if (!archivo) return false;

        ++h.cantidadRegistros;
        ++h.registrosActivos;
        ++h.proximoID;
        return actualizarHeader(ruta, h);
    }

    template<typename T>
    static bool guardar(const char* ruta, T& registro, int& idAsignado) {
        if (!guardar(ruta, registro)) return false;
        idAsignado = registro.getId();
        return true;
    }

    template<typename T>
    static bool leerPorID(const char* ruta, int id, T& registro,
                          std::streamoff* posicionLeida = nullptr) {
        static_assert(std::is_trivially_copyable<T>::value,
                      "GestorArchivos requiere tipos trivialmente copiables");
        ArchivoHeader h{};
        std::streamoff posicion = 0;
        if (!leerHeader(ruta, h) || !headerValido(h) ||
            id <= 0 || id > h.cantidadRegistros) return false;
        if (!calcularPosicion<T>(id, posicion)) return false;
        std::ifstream archivo(ruta, std::ios::binary);
        if (!archivo) return false;
        archivo.seekg(posicion, std::ios::beg);
        archivo.read(reinterpret_cast<char*>(&registro), sizeof(T));
        if (!archivo) return false;
        if (posicionLeida) *posicionLeida = posicion;
        return true;
    }

    template<typename T>
    static bool sobrescribir(const char* ruta, const T& registro) {
        static_assert(std::is_trivially_copyable<T>::value,
                      "GestorArchivos requiere tipos trivialmente copiables");
        ArchivoHeader h{};
        if (!leerHeader(ruta, h) || !headerValido(h) ||
            registro.getId() <= 0 || registro.getId() > h.cantidadRegistros) return false;
        T copia = registro;
        if (!copia.setFechaUltimaModificacion(std::time(nullptr))) return false;
        std::streamoff posicion = 0;
        if (!calcularPosicion<T>(registro.getId(), posicion)) return false;
        std::fstream archivo(ruta, std::ios::binary | std::ios::in | std::ios::out);
        if (!archivo) return false;
        archivo.seekp(posicion, std::ios::beg);
        archivo.write(reinterpret_cast<const char*>(&copia), sizeof(T));
        return static_cast<bool>(archivo);
    }

    template<typename T>
    static bool marcarEliminado(const char* ruta, int id) {
        T registro;
        if (!leerPorID(ruta, id, registro) || registro.getEliminado()) return false;
        if (!registro.setEliminado(true)) return false;
        if (!sobrescribir(ruta, registro)) return false;
        ArchivoHeader h{};
        if (!leerHeader(ruta, h) || h.registrosActivos <= 0) return false;
        --h.registrosActivos;
        return actualizarHeader(ruta, h);
    }

    template<typename T>
    static int contarActivos(const char* ruta) {
        ArchivoHeader h{};
        return leerHeader(ruta, h) && headerValido(h) ? h.registrosActivos : -1;
    }

    template<typename T>
    static bool calcularPosicion(int id, std::streamoff& posicion) {
        if (id <= 0) return false;
        const std::streamoff indice = static_cast<std::streamoff>(id - 1);
        const std::streamoff tamHeader = static_cast<std::streamoff>(sizeof(ArchivoHeader));
        const std::streamoff tamRegistro = static_cast<std::streamoff>(sizeof(T));
        if (indice > ((std::numeric_limits<std::streamoff>::max)() - tamHeader) / tamRegistro)
            return false;
        posicion = tamHeader + indice * tamRegistro;
        return true;
    }

    template<typename T, typename Callback>
    static bool recorrer(const char* ruta, Callback callback) {
        ArchivoHeader h{};
        if (!leerHeader(ruta, h) || !headerValido(h)) return false;
        for (int id = 1; id <= h.cantidadRegistros; ++id) {
            T registro;
            if (!leerPorID(ruta, id, registro)) return false;
            if (!callback(registro)) break;
        }
        return true;
    }

private:
    static bool headerValido(const ArchivoHeader& h) {
        return h.cantidadRegistros >= 0 &&
               h.cantidadRegistros < (std::numeric_limits<int>::max)() &&
               h.proximoID == h.cantidadRegistros + 1 &&
               h.registrosActivos >= 0 &&
               h.registrosActivos <= h.cantidadRegistros &&
               h.version == 1;
    }
};

#endif
