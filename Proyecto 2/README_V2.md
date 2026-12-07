# Proyecto 2 - Taller mecanico con persistencia

Integrantes:
- Andres Carmenates
- Rafael Baptista

## Compilacion y ejecucion

Requisitos: g++ con soporte C++17.

```powershell
cd "Proyecto 2"
g++ -std=c++17 -Wall -Wextra main.cpp Persistencia.cpp Logica.cpp -o taller.exe
.\taller.exe
```

Al iniciar se crean `datos/`, todos los `.bin`, `taller.bin` y los datos pre-poblados
si los archivos historicos estan vacios.

## Archivos y estructuras

Tamano obtenido con `sizeof` en el compilador MinGW usado:

| Tipo | sizeof |
|---|---:|
| `ArchivoHeader` | 16 |
| `Taller` | 360 |
| `Vehiculo` | 288 |
| `Mecanico` | 176 |
| `Repuesto` | 208 |
| `OrdenServicio` | 280 |
| `DetalleOrden` | 40 |

El detalle se almacena en `detalles.bin`, separado de `ordenes.bin`. Cada linea
tiene: id fisico, id de orden, id de repuesto, cantidad, precio historico, baja
logica y fechas. Esto mantiene registros del mismo tamano, permite calcular
direcciones y evita cargar todas las ordenes para consultar una linea.

`vehiculos.bin`, `mecanicos.bin`, `repuestos.bin`, `ordenes.bin` y
`detalles.bin` comienzan con `ArchivoHeader`, en este orden:
`cantidadRegistros`, `proximoID`, `registrosActivos` y `version`. Los archivos
se inicializan con `{0, 1, 0, 1}` solo cuando no existen; si ya existen no se
reinicializan. `taller.bin` es la excepcion: contiene un solo `Taller`, sin
header. Al iniciar se comprueba que los headers existentes tengan version 1,
contadores coherentes y un tamano de archivo compatible con su cantidad de
registros antes de permitir su uso.

Una orden sin detalle ocupa solo su registro: 280 bytes. Con 1 linea ocupa
280 bytes mas el header de detalle y una fila: `16 + 40 + 280 = 336` bytes
entre ambos archivos. Con 15 lineas ocupa `16 + 15*40 + 280 = 896` bytes.

## Acceso aleatorio

Formula usada:

```text
posicion = sizeof(ArchivoHeader) + (id - 1) * sizeof(Estructura)
```

El header esta en el offset cero y cada archivo de entidades (incluido
`detalles.bin`) lo sigue con registros de tamano fijo. El indice fisico de un
ID es `id - 1`: los IDs empiezan en 1, se asignan consecutivamente y los
registros no se mueven ni se reutilizan. Esta relacion deja de ser valida si se
compacta un archivo, se reasignan IDs o se permiten huecos sin conservar el
registro fisico.

Las lecturas por ID validan el header y calculan el offset directamente; usan
`seekg` para leer solo esa estructura. Las escrituras por ID calculan el mismo
offset y usan `seekp`; las altas escriben al final y actualizan el header.
Sobrescribir actualiza `fechaUltimaModificacion`, y el borrado logico actualiza
tambien `registrosActivos`. La busqueda por ID 5 de vehiculos muestra el offset
en bytes utilizado, incluyendo el header de 16 bytes. Las placas, cedulas y
nombres se buscan recorriendo registros, sin cargar el archivo completo en
memoria.

## Alternativas de detalle

Se considero guardar hasta 15 detalles dentro de `OrdenServicio` mediante
un arreglo fijo. Se descarto porque una orden real puede necesitar mas lineas,
desperdicia 15 registros si una orden tiene pocas lineas y obliga a copiar
todo el bloque al modificar una sola linea.

Se eligio `detalles.bin` separado. Para quitar una linea se devuelve su cantidad
completa al repuesto y se marca la fila como eliminada logicamente; no se mueve
ningun registro posterior.

## Firmas principales

Persistencia:

- `inicializarArchivo(ruta, tamRegistro)` crea `{0, 1, 0, 1}` si falta el
  archivo; si existe, valida el header y el tamano esperado sin modificarlo.
- `leerHeader(ruta, header)` lee solo los 16 bytes iniciales.
- `actualizarHeader(ruta, header)` sobrescribe solo la posicion cero.
- `guardarVehiculo/GuardarMecanico/...` asigna `proximoID`, escribe al final y
  actualiza el header; devuelve el ID por referencia.
- `leer.../sobrescribir.../eliminar...` usan el flujo correspondiente.
- `contar...Activos()` devuelve el contador del header.
- `contarDetallesActivos()` aplica el mismo conteo al archivo `detalles.bin`.
- `leerVehiculo(id, salida)`/sobrescribir/eliminar usan el flujo raw: no
  filtran eliminados ni aplican reglas de negocio. Si el ID no existe o esta
  eliminado, la diferencia la decide la capa de logica.

Logica:

- `abrirOrden(...)`, `agregarRepuesto(...)`, `quitarRepuesto(...)`,
  `cerrarOrden(...)` y `anularOrden(...)` devuelven `Resultado`, diferenciando
  validacion, estado, inexistencia, stock y errores de archivo.
- `registrarVehiculo(...)`, `registrarMecanico(...)` y
  `registrarRepuesto(...)` reciben una copia fija y devuelven duplicado,
  dato invalido, exito o error de archivo.
- Las busquedas y listados leen una estructura por iteracion y devuelven copia
  a memoria; ninguna usa punteros a archivos o `SistemaTaller`.
- `obtenerVehiculoPorID` distingue `NO_EXISTE` de `ELIMINADO`. `main.cpp`
  calcula e informa la posicion exacta usada:
  `sizeof(ArchivoHeader) + (id - 1) * sizeof(Vehiculo)`.

## Operaciones compuestas

Al agregar una linea se escribe primero el detalle y despues el stock del
repuesto. Si el proceso se interrumpe entre ambas escrituras puede quedar stock
sin descontar aunque exista la linea. Se eligio este orden porque la linea
faltante es mas facil de detectar con integridad que un stock ya descontado sin
detalle. Para quitar una linea se escribe primero el stock revertido y despues
la baja logica del detalle.

## Preguntas de analisis

1. Si se escribe con `write` una `OrdenServicio` del Proyecto 1 que contiene
   `DetalleOrden*`, el archivo guardaria solo la direccion del puntero, no las
   lineas. Al reiniciar no seria valida y leerla no permitiria acceder a los
   detalles. El puntero pertenece al proceso anterior y puede apuntar a memoria
   inexistente. Por eso las estructuras binarias deben ser POD sin punteros.

2. Ya descrito arriba: entre detalle y stock queda una linea sin descuento si se
   interrumpe despues del detalle; el orden inverso deja stock descontado sin
   linea. El orden elegido facilita verificar la consistencia por IDs de detalle
   y stock.

3. Una baja fisica eliminaria el registro y por tanto el nombre no estaria
   disponible para reconstruir el historico de sus ordenes cerradas o anuladas.
   Las ordenes anclarian IDs que apuntarian a registros inexistentes. La baja
   logica conserva el mecánico y su historial, solo impide nuevas operaciones.

## Mantenimiento y reportes

- Verificacion de integridad recorre headers, registros, referencias y stock.
- Respaldos copian byte a byte todos los archivos `.bin` de `datos/` dentro de
  una carpeta `backup_AAAA-MM-DD_HH-MM`.
- Reportes de historial, repuestos usados y facturacion por mecanico leen los
  archivos registro por registro.
