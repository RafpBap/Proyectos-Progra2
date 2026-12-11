# Proyecto 3 - Taller mecanico modular

## Integrantes

| Nombre | Cédula |
|--------|--------|
| Andrés Carmenates | 32.175.642 |
| Rafael Baptista | 33.105.275 |

## Compilar y ejecutar

Requiere MinGW/MSYS2 con `g++` y GNU Make. Desde la raiz del repositorio:

```powershell
cd "Proyecto 3"
mingw32-make clean
mingw32-make
.\taller.exe
```

El `Makefile` compila cada `.cpp` por separado con C++17, `-Wall` y `-Wextra`,
genera dependencias para recompilacion incremental y enlaza `taller.exe`.
`mingw32-make clean` elimina los objetos, dependencias y ejecutable generados.

## Organizacion

La carpeta entregable es `Proyecto 3/`:

```text
Proyecto 3/
|-- taller/
|-- vehiculos/
|-- mecanicos/
|-- repuestos/
|-- ordenes/
|-- persistencia/
|-- interfaz/
|-- utilidades/
|-- datos/
|-- pruebas/
|-- main.cpp
|-- Makefile
`-- README_V3.md
```

- `taller/`: entidad `Taller`, mantenimiento, integridad, respaldos y reportes.
- `vehiculos/`, `mecanicos/`, `repuestos/` y `ordenes/`: entidades y operaciones
  propias de cada dominio.
- `persistencia/`: `ArchivoHeader` y `GestorArchivos`, incluida la implementacion
  de todos los templates.
- `interfaz/`: menus, lectura de consola y presentacion.
- `utilidades/`: validaciones de formato, formatos de fecha y resultados.
- `datos/`: los seis archivos binarios copiados de `Proyecto 2/datos/`.
- `pruebas/`: entradas, salidas reales, diferencias, compilaciones de
  experimentos y la prueba de setters.

`main.cpp` inicializa los archivos y delega a `Interfaz`; no contiene menus ni
abre archivos. Las operaciones de dominio resuelven validaciones entre
registros. `Persistencia` solo lee y escribe bytes; no conoce `cin`, `cout` ni
las reglas del taller.

## Entidades y formato binario

Los campos conservan los tipos, arreglos y orden de `Proyecto 2/Entidades.h`.
Cada clase mantiene sus campos privados, constructores por defecto y de datos,
getters `const`, setters booleanos y `estaCompleto()`. Un setter que rechaza un
valor no modifica el atributo anterior. `placa` y `codigo` no se pueden editar.
Las clases no tienen destructores ni constructores de copia personalizados,
punteros, `std::string` ni funciones virtuales.

| Tipo | `sizeof` |
|---|---:|
| `ArchivoHeader` | 16 |
| `Taller` | 360 |
| `Vehiculo` | 288 |
| `Mecanico` | 176 |
| `Repuesto` | 208 |
| `OrdenServicio` | 280 |
| `DetalleOrden` | 40 |

Los tamaños de las seis entidades se verifican en sus headers mediante
`static_assert(sizeof(...))` y
`static_assert(std::is_trivially_copyable<...>::value)`. `Taller` se guarda
como un unico registro de 360 bytes en `taller.bin`, sin header. Los otros
cinco archivos tienen un header de 16 bytes con `cantidadRegistros`,
`proximoID`, `registrosActivos` y `version`. Un archivo nuevo recibe
`{0, 1, 0, 1}`; uno existente no se reinicializa.

Todas las entidades con header comparten la interfaz minima de
`getId`/`setId`, `getEliminado`/`setEliminado` y getters/setters para
`fechaCreacion` y `fechaUltimaModificacion`. La ID cero se reserva para un
objeto aun no persistido; los registros guardados reciben IDs consecutivas
desde 1. Los registros no se compactan ni se reutilizan.

## Persistencia y acceso aleatorio

El acceso por ID calcula una sola vez, en `GestorArchivos<T>`, el desplazamiento
del registro:

```text
posicion = sizeof(ArchivoHeader) + (id - 1) * sizeof(T)
```

El header esta en el byte cero y los registros tienen tamano fijo. Por eso el
indice fisico de una ID es `id - 1`. Compactar, reordenar registros, reasignar
IDs o introducir huecos fisicos invalidaria esa relacion. Una baja es logica:
el registro se conserva en su posicion y el contador de activos se actualiza.

`GestorArchivos` implementa inicializacion/lectura/actualizacion del header,
`guardar`, `leerPorID`, `sobrescribir`, `marcarEliminado`, `contarActivos` y
`recorrer`. `leerPorID` devuelve tambien los registros dados de baja para que
la capa de dominio pueda distinguir `ELIMINADO` de `NO_EXISTE`. `recorrer`
mantiene un registro a la vez en memoria y permite detener la lectura cuando el
callback devuelve `false`. Las busquedas por placa, codigo o nombre y los
reportes usan ese recorrido.

Una orden ocupa un registro de 280 bytes. Cada linea ocupa un `DetalleOrden`
de 40 bytes en `detalles.bin`; los dos archivos mantienen sus propios headers.
Por tanto, el espacio total en disco atribuible a una orden con una linea es
`16 + 280 + 16 + 40 = 352` bytes; con 15 lineas es
`16 + 280 + 16 + 15 * 40 = 912` bytes. No se cuenta el espacio reservado para
otras ordenes del mismo archivo.

Se descarto incrustar 15 detalles fijos dentro de cada orden: una orden con
pocas lineas reservaria espacio sin usar y modificar una linea obligaria a
reescribir el registro grande. El archivo separado permite cambiar una linea
de forma independiente. Para quitar una linea se devuelve su cantidad al
stock y se marca el detalle como eliminado, sin mover los registros posteriores.
Las operaciones compuestas validan estado, IDs, limites, cantidades y stock
antes de iniciar escrituras.

## Utilidades y validacion

La validacion se divide en tres niveles: `Validaciones` comprueba formatos
(placa, cedula, fecha y texto); los setters comprueban reglas internas de cada
entidad; las operaciones de dominio verifican duplicados, referencias, estados,
stock y restricciones entre archivos. `Validaciones` y `Formatos` son clases
estaticas no instanciables y no conocen entidades ni persistencia.

## Pruebas ejecutadas

Los archivos `salida_*_v3.txt` contienen ejecuciones reales de las entradas de
`Proyecto 2/pruebas/`; las salidas de referencia se guardan con sufijo `_v2` y
`diff_*.txt` contiene la comparacion real. Las doce ejecuciones terminaron con
codigo 0. No todas las
comparaciones son identicas: los diffs conservan las diferencias de salida y
de comportamiento observadas en los fixtures existentes. En particular, el
Proyecto 3 imprime posiciones numericas en bytes, mientras algunos resultados
anteriores muestran la expresion de calculo; algunos fixtures tambien terminan
entradas de registro sin completar todos sus campos.

Los dos diffs mas extensos no demuestran que los casos de ordenes hayan pasado:

- Los fixtures de Proyecto 2 fueron capturados con lecturas dentro de
  argumentos de funciones; en el MinGW usado, las solicitudes aparecian en
  orden inverso (`Kilometraje`, `Falla`, `ID mecanico`, `ID vehiculo`). La
  interfaz V3 lee cada campo explicitamente en orden (`ID vehiculo`,
  `ID mecanico`, `Falla`, `Kilometraje`), sin depender del orden de evaluacion
  no especificado de argumentos. Por eso las mismas lineas de entrada ya no
  corresponden a los mismos campos.
- En `entrada_3a.txt`, `15000` queda como ID de mecanico en V3 y no existe en
  los datos (hay cuatro mecanicos); la apertura se rechaza y las opciones
  restantes quedan desfasadas respecto al menu principal.
- `entrada_4.txt` pretende probar 15 lineas, pero entrega `16000` en el campo
  `Falla` y `Orden con quince lineas` cuando se solicita el kilometraje entero.
  La lectura validada de Proyecto 3 informa `Entrada invalida` y no abre la
  orden; las entradas posteriores tambien quedan desfasadas. La salida V2
  termina antes porque su lectura de `cin` deja el flujo en estado de fallo,
  mientras V3 detecta el dato invalido y se recupera para seguir leyendo.

Por tanto, `diff_3a.txt` y `diff_4.txt` registran diferencias reales causadas
por entradas que no ejercitan correctamente esos escenarios; no deben
presentarse como evidencia de una prueba exitosa de apertura o de 15 detalles.
Para la defensa, conviene corregir las entradas para el orden explicito de V3 y
volver a generar ambas salidas y sus diffs; en particular, `entrada_4.txt` no
verifica actualmente el limite de 15 lineas.

Pruebas dirigidas:

1. `salida_caso1_compatibilidad.txt` lista los ocho vehiculos y consulta una
   orden con cuatro detalles, leidos directamente de los binarios copiados.
2. `salida_caso2_acceso.txt` registra seis vehiculos, da de baja la ID 3 y
   busca las IDs 5 y 3. La ID 5 se lee en el byte 1168; la ID 3 en el byte 592
   y se informa como eliminada.
3. `verificacion_entidades.cpp` prueba el rechazo del año 1900 conservando
   2020 y el rechazo de un repuesto con precio cero. El hash SHA-256 de
   `repuestos.bin` antes y despues de la operacion invalida es identico; el
   contador de activos permanece en cero. El ejecutable de prueba se construyo
   y ejecuto en un directorio temporal, no sobre los datos entregables.
4. `experimento_string_error.txt` captura la compilacion fallida al agregar
   temporalmente un `std::string` a `Vehiculo`: el compilador informa un tamano
   de 320 en lugar de 288 y falla la asercion de trivial-copyability. El cambio
   se retiro.
5. `test_make_clean_make.txt` registra una compilacion completa desde limpio.
   `test_make_incremental.txt` muestra que al modificar temporalmente
   `repuestos/Repuesto.cpp` se recompilo ese objeto y se volvio a enlazar; no se
   recompilaron los demas. El cambio temporal se retiro.
6. `experimento_validaciones_error.txt` captura el error real de compilar
   `Validaciones v;`: `use of deleted function 'Validaciones::Validaciones()'`.
   La linea temporal se retiro.

### Preguntas de analisis

1. **¿Por que los templates estan implementados en el `.hpp`?** Cada unidad de
   traduccion que usa `GestorArchivos<T>` necesita ver la definicion para
   instanciarla con su tipo. Al mover temporalmente `contarActivos<T>` a
   `GestorArchivos.cpp`, el enlazador informo:
   `undefined reference to int GestorArchivos::contarActivos<Vehiculo>(char const*)`.
   El resultado completo esta en `experimento_template_linker.txt`.
2. **¿Que pasa al agregar un destructor definido por el usuario o una funcion
   virtual?** El destructor hace fallar
   `is_trivially_copyable<Vehiculo>`. La funcion virtual falla esa misma
   asercion y cambia el tamano observado a 296 bytes. Ambos experimentos
   temporales se registraron en `experimento_destructor_virtual.txt` y se
   revirtieron. Una clase no trivial o con otro layout no puede escribirse como
   el registro binario original.

## Integridad y datos entregables

La verificacion de integridad recorrio los archivos copiados y reporto 8
vehiculos, 4 mecanicos, 15 repuestos, 10 ordenes, cero problemas y
`SISTEMA INTEGRO`. Los seis `.bin` se dejan intactos respecto a
`Proyecto 2/datos/`; las pruebas que escriben usan copias temporales. Antes de
entregar, ejecutar `mingw32-make clean` para no incluir `.o`, `.d` ni
`taller.exe`.
