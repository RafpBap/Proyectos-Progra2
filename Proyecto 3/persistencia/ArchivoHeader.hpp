#ifndef TALLER_MECANICO_V3_ARCHIVO_HEADER_HPP
#define TALLER_MECANICO_V3_ARCHIVO_HEADER_HPP

struct ArchivoHeader {
    int cantidadRegistros;
    int proximoID;
    int registrosActivos;
    int version;
};

static_assert(sizeof(ArchivoHeader) == 16, "ArchivoHeader debe ocupar 16 bytes");

#endif
