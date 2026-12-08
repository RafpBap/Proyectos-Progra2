#include "GestorArchivos.hpp"
#include "../taller/Taller.hpp"
#include <filesystem>

bool GestorArchivos::inicializar(const char* ruta) {
    std::filesystem::create_directories("datos");
    std::ifstream existente(ruta, std::ios::binary);
    if (existente) {
        ArchivoHeader h{};
        existente.seekg(0, std::ios::beg);
        existente.read(reinterpret_cast<char*>(&h), sizeof(h));
        return static_cast<bool>(existente) && headerValido(h);
    }
    ArchivoHeader inicial{0, 1, 0, 1};
    std::ofstream archivo(ruta, std::ios::binary | std::ios::trunc);
    if (!archivo) return false;
    archivo.write(reinterpret_cast<const char*>(&inicial), sizeof(inicial));
    return static_cast<bool>(archivo);
}

bool GestorArchivos::inicializarTaller(const char* ruta) {
    std::ifstream existente(ruta,std::ios::binary);
    if(existente) {
        existente.close();
        std::error_code ec;
        return std::filesystem::file_size(ruta,ec)==sizeof(Taller)&&!ec;
    }
    Taller taller("Autoservicio El Lago","J-00000000-0",
                  "Direccion pendiente","0000-0000000");
    const std::time_t ahora=std::time(nullptr);
    taller.setFechaCreacion(ahora);
    taller.setFechaUltimaModificacion(ahora);
    return escribirTaller(ruta,taller);
}

bool GestorArchivos::leerHeader(const char* ruta, ArchivoHeader& header) {
    std::ifstream archivo(ruta, std::ios::binary);
    if (!archivo) return false;
    archivo.read(reinterpret_cast<char*>(&header), sizeof(header));
    return static_cast<bool>(archivo);
}

bool GestorArchivos::actualizarHeader(const char* ruta, const ArchivoHeader& header) {
    std::fstream archivo(ruta, std::ios::binary | std::ios::in | std::ios::out);
    if (!archivo) return false;
    archivo.seekp(0, std::ios::beg);
    archivo.write(reinterpret_cast<const char*>(&header), sizeof(header));
    return static_cast<bool>(archivo);
}

bool GestorArchivos::leerTaller(const char* ruta, Taller& taller) {
    std::ifstream archivo(ruta, std::ios::binary);
    if (!archivo) return false;
    archivo.read(reinterpret_cast<char*>(&taller), sizeof(taller));
    return static_cast<bool>(archivo);
}

bool GestorArchivos::escribirTaller(const char* ruta, const Taller& taller) {
    std::ofstream archivo(ruta, std::ios::binary | std::ios::trunc);
    if (!archivo) return false;
    archivo.write(reinterpret_cast<const char*>(&taller), sizeof(taller));
    return static_cast<bool>(archivo);
}

