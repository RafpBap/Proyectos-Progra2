# Sistema de Gestión de Taller Mecánico

Programa de consola en C++ para administrar un taller mecánico: vehículos de clientes, mecánicos, inventario de repuestos y órdenes de servicio. Toda la memoria es dinámica (`new`/`delete[]`) y los arreglos crecen automáticamente; no se usan `vector`, `map` ni otros contenedores de la STL.

## Integrantes

| Nombre | Cédula |
|--------|--------|
| Andrés Carmenates | 32.175.642 |
| Rafael Baptista | 33.105.275 |

## Estructura del repositorio

```
Proyecto.cpp          Código fuente (un solo archivo)
README.md             Este documento
pruebas/entrada.txt   Entradas de prueba para los casos de uso
pruebas/salida.txt    Salida real del programa ejecutado con esa entrada
```

## Compilar y ejecutar

Requiere un compilador con soporte de C++11 (`std::to_string`, `nullptr`).

En Windows (MinGW), `Proyecto.cpp` está guardado en UTF-8 y `normalizarTexto` busca secuencias UTF-8 (`á`, `ñ`, ...). Para mostrar los acentos en la consola Windows, compila los literales para Windows-1252. Desde la raíz del repositorio, cierra `proyecto.exe` si está abierto y ejecuta:

```powershell
g++ -std=c++11 -Wall -Wextra -finput-charset=UTF-8 -fexec-charset=CP1252 "Proyecto 1\Proyecto.cpp" -o "Proyecto 1\proyecto.exe"
& ".\Proyecto 1\proyecto.exe"
```

El sistema carga automáticamente `taller.bin` al iniciar y guarda los datos al salir. El archivo se crea en el directorio desde donde se ejecuta el programa. La persistencia serializa los campos de cada registro y los detalles de las órdenes; no escribe directamente los objetos ni sus punteros. Si el archivo está dañado o tiene una versión incompatible, el programa muestra un error y no lo sobrescribe.

Para reproducir las pruebas:

```bash
./proyecto < pruebas/entrada.txt > pruebas/salida.txt
```

Al llegar al final de la entrada, `leerEntero` devuelve `false` y el programa libera la memoria y termina limpiamente. Las fechas de la salida corresponden al día en que se ejecutó.

## Descripción del sistema

Menú principal:

1. **Vehículos**: registrar, buscar (ID, placa exacta o parte del nombre del propietario, sin distinguir mayúsculas ni acentos), actualizar, eliminar y listar.
2. **Mecánicos**: registrar, buscar por ID y listar, mostrando cuántas órdenes abiertas tiene cada uno.
3. **Inventario**: registrar repuestos, buscar (ID, código, nombre), registrar entradas, cambiar precio, eliminar y listar con alerta `BAJO STOCK`.
4. **Órdenes de servicio**: abrir, agregar y quitar repuestos, cerrar, anular, ver detalle y listar por estado o por vehículo.

### Reglas de negocio principales

- Placa alfanumérica de 6 o 7 caracteres, única. Año entre 1950 y 2027. Cédula con formato opcional `V-`, `E-` o `J-` seguido solo de dígitos.
- Especialidades válidas: `MOTOR`, `FRENOS`, `ELECTRICIDAD`, `SUSPENSION`, `GENERAL`. La cédula del mecánico es única.
- Código de repuesto único, precio mayor que 0, stock y stock mínimo no negativos.
- Un vehículo solo puede tener **una orden ABIERTA** a la vez. Un mecánico puede tener como máximo **3 órdenes abiertas**.
- El kilometraje de ingreso no puede ser menor al último registrado del vehículo, y al abrir la orden se actualiza.
- Agregar un repuesto a una orden descuenta stock. Quitarlo o anular la orden lo devuelve.
- Cerrar una orden exige al menos un repuesto o mano de obra mayor que 0.
- No se puede eliminar un vehículo con órdenes ni un repuesto que aparezca en el detalle de alguna orden.
- Estados de una orden: `ABIERTA` → `CERRADA` o `ANULADA` (se puede anular una orden abierta o cerrada). Una orden `ANULADA` no cambia más.
- Todo registro admite escribir `CANCELAR` para abortar, y las acciones destructivas piden confirmación `S/N`.

## Estructuras de datos y relaciones

```
SistemaTaller
 ├── Taller taller                       (datos fijos del taller)
 ├── Vehiculo*       vehiculos      [numVehiculos  / capacidadVehiculos]
 ├── Mecanico*       mecanicos      [numMecanicos  / capacidadMecanicos]
 ├── Repuesto*       repuestos      [numRepuestos  / capacidadRepuestos]
 ├── OrdenServicio*  ordenes        [numOrdenes    / capacidadOrdenes]
 │       └── DetalleOrden* detalles [numDetalles    / capacidadDetalles]   (uno por orden)
 └── siguienteIdVehiculo / Mecanico / Repuesto / Orden   (contadores de ID)

Relaciones (por ID, nunca por puntero):

  Vehiculo  1 ────< OrdenServicio >──── 1  Mecanico
                         │
                         │ 1
                         ▼
                    DetalleOrden  >──── 1  Repuesto
                    (idRepuesto, cantidad, precioUnitario copiado)
```

- `OrdenServicio` guarda `idVehiculo` e `idMecanico`, y cada `DetalleOrden` guarda `idRepuesto`. Se usan IDs y no punteros porque los arreglos se reubican al crecer (ver pregunta 1).
- `DetalleOrden.precioUnitario` es una **copia** del precio del repuesto en el momento de agregarlo (ver pregunta 2).
- Cada arreglo empieza con capacidad 4 (`detalles` con 2) y **duplica** su capacidad cuando se llena.
- Los IDs se asignan con contadores que nunca retroceden, así que un ID eliminado no se reutiliza.
- Las funciones `listar...` y `buscar...Por(Propietario|Nombre|Estado|Vehiculo)` devuelven un arreglo dinámico de punteros (`Tipo**`) que **el llamador debe liberar con `delete[]`**.

## Separación entre lógica y presentación

El archivo tiene dos capas, indicadas con comentarios:

**Lógica** (`LÓGICA: VEHÍCULOS`, `MECÁNICOS`, `REPUESTOS`, `ÓRDENES DE SERVICIO`). Contiene las reglas de negocio y la manipulación de memoria. **Ninguna función de esta capa usa `cin` ni `cout`.** Recibe datos ya leídos y devuelve el resultado como puntero (`nullptr` si falla), `bool` o el enum `Resultado` (`EXITO`, `NO_EXISTE`, `DATO_INVALIDO`, `DUPLICADO`, `TIENE_REFERENCIAS`, `LIMITE_ALCANZADO`, `STOCK_INSUFICIENTE`, `ESTADO_INVALIDO`, `ORDEN_VACIA`, `SIN_MEMORIA`, `DESBORDAMIENTO`).

**Presentación** (`CAPA DE PRESENTACIÓN`: `leer*`, `mostrar*`, `menu*`). Pide datos, valida el formato de lo escrito, pide confirmación, llama a la lógica e interpreta el `Resultado` para mostrar un mensaje al usuario.

Esta separación permite:

- Probar la lógica sin menús, o reemplazar la consola por otra interfaz sin tocar las reglas.
- Mantener las reglas en un solo lugar. Los menús repiten algunas comprobaciones solo para dar un mensaje más específico; la decisión final siempre la toma la lógica (por ejemplo, `abrirOrden` vuelve a verificar todo).

## Documentación de funciones

Todas reciben `SistemaTaller* s` como primer parámetro. Un `s` nulo se trata como dato inválido o inexistente.

### Mecánicos

| Función | Descripción | Retorno |
|---|---|---|
| `buscarMecanicoPorID(s, id)` | Búsqueda lineal por ID. | `Mecanico*` o `nullptr` |
| `buscarMecanicoPorCedula(s, cedula)` | Búsqueda lineal por cédula exacta. | `Mecanico*` o `nullptr` |
| `agregarMecanico(s, datos, &creado)` | Valida nombre, cédula y especialidad; rechaza cédula repetida; amplía el arreglo si está lleno; asigna ID y fecha de ingreso. Devuelve por `creado` el puntero al nuevo registro. | `EXITO`, `DATO_INVALIDO`, `DUPLICADO`, `SIN_MEMORIA` |
| `contarOrdenesAbiertasMecanico(s, id)` | Cuenta las órdenes `ABIERTA` del mecánico (usada para el límite de 3). | `int` |
| `listarMecanicos(s, &cantidad)` | Arreglo de punteros a todos los mecánicos. | `Mecanico**` (liberar con `delete[]`) o `nullptr` |

### Repuestos

| Función | Descripción | Retorno |
|---|---|---|
| `buscarRepuestoPorID(s, id)` | Búsqueda por ID. | `Repuesto*` o `nullptr` |
| `buscarRepuestoPorCodigo(s, codigo)` | Búsqueda por código exacto. | `Repuesto*` o `nullptr` |
| `buscarRepuestosPorNombre(s, texto, &cantidad)` | Coincidencias parciales sin distinguir mayúsculas ni acentos. | `Repuesto**` o `nullptr` |
| `agregarRepuesto(s, datos, &creado)` | Valida textos, precio finito y mayor que 0, stock y mínimo no negativos; rechaza código repetido; amplía si hace falta. | `EXITO`, `DATO_INVALIDO`, `DUPLICADO`, `SIN_MEMORIA` |
| `listarRepuestos(s, &cantidad)` | Arreglo de punteros a todos los repuestos. | `Repuesto**` o `nullptr` |
| `registrarEntradaRepuesto(s, id, cantidad)` | Suma unidades al stock; protege contra desbordamiento de `int`. | `EXITO`, `NO_EXISTE`, `DATO_INVALIDO`, `DESBORDAMIENTO` |
| `cambiarPrecioRepuesto(s, id, precio)` | Cambia el precio vigente. No afecta órdenes ya registradas. | `EXITO`, `NO_EXISTE`, `DATO_INVALIDO` |
| `eliminarRepuesto(s, id)` | Elimina y compacta el arreglo, salvo que alguna orden lo referencie. | `EXITO`, `NO_EXISTE`, `TIENE_REFERENCIAS` |

### Órdenes de servicio

| Función | Descripción | Retorno |
|---|---|---|
| `buscarOrdenPorID(s, id)` | Búsqueda por ID. | `OrdenServicio*` o `nullptr` |
| `buscarOrdenAbiertaPorVehiculo(s, idVehiculo)` | Devuelve la orden `ABIERTA` del vehículo, si existe. | `OrdenServicio*` o `nullptr` |
| `abrirOrden(s, idVeh, idMec, falla, km, &creada)` | Valida falla (1 a 199 caracteres) y kilometraje; comprueba que vehículo y mecánico existan, que el vehículo no tenga otra orden abierta, que el mecánico tenga menos de 3 y que el km no baje. Reserva el arreglo de detalles (capacidad 2) y actualiza el km del vehículo. | `EXITO`, `DATO_INVALIDO`, `NO_EXISTE`, `ESTADO_INVALIDO`, `LIMITE_ALCANZADO`, `SIN_MEMORIA` |
| `agregarRepuestoAOrden(s, idOrden, idRep, cant)` | Solo en órdenes `ABIERTA`. Verifica stock, descuenta del inventario y agrega una línea con el precio actual. Si el repuesto ya está en la orden, **suma a la línea existente**. Amplía `detalles` si está lleno. | `EXITO`, `NO_EXISTE`, `ESTADO_INVALIDO`, `DATO_INVALIDO`, `STOCK_INSUFICIENTE`, `DESBORDAMIENTO`, `SIN_MEMORIA` |
| `quitarRepuestoDeOrden(s, idOrden, idRep)` | Solo en órdenes `ABIERTA`. Retira la línea completa, devuelve las unidades al stock y compacta el arreglo. | `EXITO`, `NO_EXISTE`, `ESTADO_INVALIDO`, `DESBORDAMIENTO` |
| `cerrarOrden(s, idOrden, manoObra)` | Exige mano de obra finita y no negativa, y que la orden no esté vacía (sin repuestos y mano de obra 0). Registra fecha de cierre y estado `CERRADA`. | `EXITO`, `NO_EXISTE`, `ESTADO_INVALIDO`, `DATO_INVALIDO`, `ORDEN_VACIA` |
| `anularOrden(s, idOrden)` | Anula una orden `ABIERTA` o `CERRADA`. Primero verifica que todos los repuestos existan y que no haya desbordamiento, y **solo entonces** devuelve el stock, para no dejar una anulación a medias. | `EXITO`, `NO_EXISTE`, `ESTADO_INVALIDO`, `DESBORDAMIENTO` |
| `calcularTotalOrden(orden)` | Mano de obra + Σ(`cantidad` × `precioUnitario`). | `float` |
| `listarOrdenesPorEstado(s, estado, &cant)` | Órdenes con el estado dado. | `OrdenServicio**` o `nullptr` |
| `listarOrdenesPorVehiculo(s, idVeh, &cant)` | Historial de un vehículo. | `OrdenServicio**` o `nullptr` |

Funciones de soporte de memoria: `inicializarSistema`, `liberarSistema`, `ampliarVehiculos`, `ampliarMecanicos`, `ampliarRepuestos` y `ampliarOrdenes`. Las reservas de los arreglos del sistema usan `new (nothrow)` y devuelven `false` si no hay memoria. `OrdenServicio` administra su arreglo `detalles`: `reservarDetalles` y `agregarDetalle` también usan `new (nothrow)`, y el destructor libera el arreglo. Sus operaciones de copia hacen una copia profunda; las de movimiento transfieren la propiedad.

## Preguntas de análisis

### 1. ¿Qué pasa con los punteros al redimensionar el arreglo de vehículos?

`ampliarVehiculos` reserva un arreglo nuevo del doble de tamaño, copia los elementos, libera el arreglo viejo con `delete[]` y apunta `s->vehiculos` al nuevo. Cualquier `Vehiculo*` obtenido antes (de `buscarVehiculoPorID`, `buscarVehiculoPorPlaca`, `agregarVehiculo` o dentro de un `Vehiculo**` de `listarVehiculos`) queda **colgante** (*dangling*): apunta a memoria liberada, y usarlo es comportamiento indefinido.

Por eso el diseño evita guardar punteros a largo plazo:

- Las órdenes referencian al vehículo por `idVehiculo`, no por puntero. Cuando hace falta el vehículo se vuelve a buscar por ID (`mostrarOrden`, `mostrarListaOrdenes`).
- Los punteros devueltos se usan de inmediato y luego se descartan (por ejemplo, `mostrarVehiculo(creado)` justo después de `agregarVehiculo`). Los arreglos `Tipo**` se liberan con `delete[]` apenas se muestran.

La regla vale para los cuatro arreglos principales: **ningún puntero obtenido antes de una inserción debe usarse después de ella.** En la prueba, el 5.º vehículo (`TU654VW`) fuerza el paso de capacidad 4 a 8, y los cuatro anteriores se siguen consultando bien porque se vuelven a buscar por ID.

### 2. ¿Por qué la orden conserva el precio histórico?

Al agregar un repuesto, `agregarRepuestoAOrden` crea un `DetalleOrden` con `precioUnitario = repuesto->precio`. Es una **copia del valor** (un `float`), no una referencia al repuesto. Si después se llama a `cambiarPrecioRepuesto`, solo cambia `Repuesto::precio`; las líneas ya creadas conservan el precio con el que se vendieron. Así los totales de órdenes cerradas no cambian con el tiempo, lo cual es necesario para la facturación y la contabilidad.

Evidencia en `pruebas/salida.txt`: el repuesto `R-001` costaba 12.50 cuando se agregó a la orden #1 y esa línea sigue en 12.50 después de subirlo a 15.00. En la orden #2, abierta después del cambio, la misma pieza figura a 15.00.

Un detalle de diseño: si ya existe la línea del repuesto y se agregan más unidades, estas **se suman a la línea existente con su precio original**, incluso si el precio vigente cambió entre una adición y otra.

### 3. ¿Qué pasa con los detalles cuando crece el arreglo de órdenes?

Cada `OrdenServicio` es dueña de su arreglo dinámico `detalles` y su destructor lo libera. La copia de una orden crea un arreglo independiente con sus propios detalles; el movimiento, en cambio, transfiere el puntero y deja la orden original vacía. Cuando `ampliarOrdenes` crea un arreglo mayor, mueve las órdenes al nuevo arreglo y luego libera el anterior. Así no se comparte accidentalmente la propiedad ni se liberan los mismos detalles dos veces.

Consecuencias:

- La orden cambia de dirección al crecer el arreglo, pero conserva sus detalles al transferir su propiedad.
- Un `OrdenServicio*` obtenido antes del redimensionamiento queda colgante, igual que en la pregunta 1.
- `liberarSistema` libera el arreglo de órdenes con `delete[]`; el destructor de cada orden libera sus propios detalles.
- `agregarDetalle` amplía automáticamente el arreglo de detalles cuando se llena (de 2 a 4, y así). La clase no expone el puntero del arreglo; los detalles se consultan por índice y se modifican mediante sus operaciones.

En la prueba, la orden #1 recibe 3 repuestos distintos (la capacidad de `detalles` pasa de 2 a 4) y después se abre la orden #5, que fuerza el paso de 4 a 8 órdenes. La orden #1 se muestra con sus tres líneas intactas, y el programa termina sin errores de memoria.

## Pruebas

`pruebas/entrada.txt` contiene las respuestas que se escribirían en el teclado, una por línea. `pruebas/salida.txt` es lo que el programa imprimió con esa entrada. Cubre ocho casos de uso:

| # | Caso de uso | Qué se verifica |
|---|---|---|
| 1 | Registrar y gestionar vehículos | Registro, `CANCELAR`, placa inválida y duplicada, año inválido, búsqueda por propietario con acentos (`pérez`) y por placa, actualización, ID inexistente, redimensionamiento al 5.º vehículo |
| 2 | Registrar mecánicos | Registro, cédula duplicada, especialidad inválida, búsqueda y listado |
| 3 | Inventario de repuestos | Registro, código duplicado, precio negativo, entrada de mercancía (válida e inválida), búsquedas, `BAJO STOCK`, eliminación, redimensionamiento |
| 4 | Abrir orden | Vehículo con orden abierta, kilometraje menor, entidad inexistente, límite de 3 órdenes por mecánico, redimensionamiento de órdenes |
| 5 | Agregar y quitar repuestos | Descuento de stock, stock insuficiente, cantidad inválida, suma a línea existente, crecimiento de `detalles`, precio histórico tras cambiar el precio |
| 6 | Cerrar orden | Orden vacía rechazada, cierre con mano de obra, orden cerrada no modificable |
| 7 | Anular / cancelar | Cancelación con `N`, anulación con devolución de stock, doble anulación rechazada |
| 8 | Consultas e integridad | Listado por estado e historial de vehículo, eliminar vehículo o repuesto con referencias, estado final de inventario, salida con confirmación |

La prueba incluida se ejecutó con el compilador disponible y su salida coincide con `pruebas/salida.txt`. No se pudo verificar AddressSanitizer/UndefinedBehaviorSanitizer en este entorno porque la instalación de MinGW no incluye las bibliotecas de esos sanitizadores.

## Corrección realizada durante la revisión

Al probar el listado de órdenes por estado se encontró un error en `menuListarOrdenes`. El arreglo `estados` era `{"", "ABIERTA", "CERRADA", "ANULADA"}` pero se indexaba con la opción del menú (2, 3 o 4), de modo que "ABIERTAS" mostraba las CERRADAS, "CERRADAS" mostraba las ANULADAS y "ANULADAS" leía fuera del arreglo (comportamiento indefinido). Se corrigió con un solo cambio, sin agregar funciones:

```cpp
const char* estados[] = {"", "", "ABIERTA", "CERRADA", "ANULADA"};
```

## Limitaciones conocidas

- `taller.bin` usa un formato binario local y no está pensado para intercambiar datos entre arquitecturas o compiladores distintos.
- `confirmar` acepta `SÍ` con tilde solo si se escribe en mayúscula exacta; `S`, `SI`, `N` y `NO` funcionan en cualquier caso.
- Los montos usan `float`, suficiente para el proyecto, aunque un sistema real usaría enteros en centavos o `decimal`.
