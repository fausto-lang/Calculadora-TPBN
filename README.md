# Calculadora TPBN

Calculadora de escritorio para Windows, escrita en ensamblador x86 con FASM y la API Win32. La interfaz usa un dialogo de recursos de Windows y dibujo personalizado GDI. El proyecto separa la entrada, el modelo de calculo y la presentacion para que cada parte pueda evolucionar sin mezclar responsabilidades.

## Contenido

- [Requisitos](#requisitos)
- [Arquitectura](#arquitectura)
- [Flujo de una operacion](#flujo-de-una-operacion)
- [Modelo de calculo](#modelo-de-calculo)
- [Interfaz y dibujo](#interfaz-y-dibujo)
- [Compilar y ejecutar](#compilar-y-ejecutar)
- [Pruebas](#pruebas)
- [Guia para continuar el desarrollo](#guia-para-continuar-el-desarrollo)

## Requisitos

- Windows de 32 bits o 64 bits, con soporte para aplicaciones Win32.
- Flat Assembler (FASM) y su archivo de macros `Win32a.inc`.
- GoRC para compilar el recurso de dialogo `.rc` a `.res`.
- PowerShell para los comandos de compilacion incluidos abajo.

Las rutas de GoRC y FASM del ejemplo corresponden al entorno donde se ha compilado el proyecto. Si estan instalados en otra ubicacion, actualiza esas rutas y la variable `INCLUDE`.

## Arquitectura

El codigo principal esta en `calculadora/`. La organizacion sigue MVC:

```text
calculadora/
|-- calculadora.Asm
|-- calculadora.Inc
|-- calculadora.Rc
|-- calculadora.rap
|-- Controller/
|   |-- Entrada.inc
|   |-- Estado.inc
|   |-- Eventos.inc
|   `-- Ids.inc
|-- Model/
|   |-- Estado.inc
|   `-- Operaciones.inc
|-- View/
|   |-- Estado.inc
|   |-- Presentacion.inc
|   `-- Res/
|       `-- calculadoraDlg.rc
`-- Tests/
    `-- Pruebas.inc
```

### Punto de entrada y archivos de composicion

- `calculadora.Asm` define el ejecutable Win32, las secciones de datos y codigo, las importaciones de Windows y el punto de entrada. Inicia el dialogo con `DialogBoxParam`.
- `calculadora.Inc` incluye los modulos de eventos, entrada, operaciones, presentacion y pruebas.
- `calculadora.Rc` incluye el recurso activo `View/Res/calculadoraDlg.rc`.
- `calculadora.rap` contiene la configuracion del proyecto para RadASM y sus pasos de compilacion.
- La fuente del dialogo que usa el build es `View/Res/calculadoraDlg.rc`. Existe tambien `Res/calculadoraDlg.Rc`, legado del proyecto; no es el recurso incluido por `calculadora.Rc`.

### Controller

- `Controller/Ids.inc`: identificadores de controles y constantes de mensajes Win32.
- `Controller/Eventos.inc`: procedimiento `DlgProc`; recibe mensajes del dialogo, inicializa colores, despacha botones y libera objetos GDI.
- `Controller/Entrada.inc`: edicion de la expresion al pulsar digitos, punto, operadores, AC y retroceso.
- `Controller/Estado.inc`: estado de la ventana y de la entrada, como el manejador del dialogo, la posicion de escritura y si hay un resultado reciente.

El controlador traduce eventos de la interfaz a llamadas de entrada o de calculo. No contiene la implementacion de las operaciones aritmeticas.

### Model

- `Model/Estado.inc`: operandos, acumuladores, operadores pendientes, escala decimal y estado de validacion.
- `Model/Operaciones.inc`: lectura y validacion de la expresion, precedencia, aritmetica y deteccion de errores.

El modelo no dibuja controles ni llama a funciones de presentacion. Recibe la expresion y actualiza el estado del calculo.

### View

- `View/Presentacion.inc`: actualiza las pantallas, formatea el resultado, dibuja botones redondeados y aplica regiones redondeadas a los controles.
- `View/Estado.inc`: buffers de texto, formatos y handles de brochas y lapices GDI.
- `View/Res/calculadoraDlg.rc`: tamano del dialogo, controles, identificadores, estilos y posiciones.

Los botones usan dibujo personalizado (`WM_DRAWITEM`). `FillRect` limpia el rectangulo del control antes de dibujar el fondo redondeado con `RoundRect`. Los colores se expresan como `COLORREF` de Win32, en orden BGR.

## Flujo de una operacion

1. El recurso crea el dialogo y los controles.
2. `DlgProc` recibe `WM_COMMAND` y deriva el control pulsado.
3. `Entrada.inc` agrega el caracter u operador a `expresion`; `AC` y retroceso llaman sus rutinas respectivas.
4. Al pulsar `=`, el controlador llama a `ProcesarOperacion`.
5. El modelo valida y evalua la expresion. Si es valida, la vista formatea el resultado; si no, se muestra `Error`.
6. La vista actualiza las pantallas. El resultado se presenta al pulsar `=`, no como calculo en vivo mientras se escribe.

Los mensajes `WM_CTLCOLORDLG`, `WM_CTLCOLOREDIT` y `WM_CTLCOLORSTATIC` aplican los colores del fondo y de las pantallas. En `WM_INITDIALOG` se crean los recursos GDI y se redondean los controles.

## Modelo de calculo

- Los numeros se representan como enteros con dos decimales implicitos; la escala es `100`.
- La entrada limita cada numero a dos cifras decimales y restringe su longitud para evitar exceder el buffer de la expresion.
- Multiplicacion y division tienen precedencia sobre suma y resta. La evaluacion procesa primero los terminos multiplicativos y luego combina los terminos con `+` y `-`.
- Los operadores disponibles son suma (`+`), resta (`-`), multiplicacion (`x`), division (`/`) y porcentaje (`%`). `%` calcula el porcentaje del acumulado usando el numero siguiente; al final de una suma o resta aplica ese porcentaje al subtotal anterior. `%%` aplica el porcentaje dos veces; por ejemplo, `8%%9` da `0.00` con dos decimales.
- Se comprueban expresiones invalidas, division por cero y varios casos de desbordamiento.
- Los resultados enteros se muestran sin decimales (por ejemplo, `5`); los resultados con fraccion se muestran con dos decimales.

El estado `estadoCalculo` distingue un calculo correcto de uno con error. La validacion se hace al pulsar `=`.

## Interfaz y dibujo

La ventana y los controles se definen en `View/Res/calculadoraDlg.rc`; las medidas del recurso estan en unidades de dialogo, no en pixeles. Los botones tienen estilo owner-draw y sus identificadores se declaran en `Controller/Ids.inc`.

La paleta se inicializa en `Controller/Eventos.inc`; la seleccion del estilo normal o presionado se hace en `View/Presentacion.inc`. Para agregar un boton nuevo, manten sincronizados su ID, el recurso, el despacho de `WM_COMMAND` y la clasificacion de dibujo.

## Compilar y ejecutar

Ejecuta PowerShell desde la raiz del repositorio. Cierra primero cualquier instancia de `calculadora.exe`, ya que Windows puede bloquear el archivo durante la compilacion.

```powershell
Set-Location .\calculadora
$env:INCLUDE = "C:\Pack RadASM\fasm\INCLUDE"

& "C:\Pack RadASM\GoRC\GoRC.exe" /r calculadora.Rc
if ($LASTEXITCODE -ne 0) { throw "Fallo GoRC" }

& "C:\Pack RadASM\fasm\FASM.EXE" calculadora.Asm calculadora.exe
if ($LASTEXITCODE -ne 0) { throw "Fallo FASM" }

.\calculadora.exe
```

GoRC genera `calculadora.res` desde el recurso; FASM enlaza el ensamblador y ese recurso para generar `calculadora.exe`.

## Pruebas

`Tests/Runner.Asm` ejecuta 34 casos automatizados sobre el mismo modelo usado por la interfaz: operaciones, porcentajes, precedencia, decimales, signos, entradas invalidas, division por cero, desbordamientos y entrada por botones. Desde la raiz del repositorio:

```powershell
Set-Location .\calculadora
$env:INCLUDE = "C:\Pack RadASM\fasm\INCLUDE"
& "C:\Pack RadASM\fasm\FASM.EXE" Tests\Runner.Asm Tests\calculadora-tests.exe
if ($LASTEXITCODE -ne 0) { throw "Fallo al ensamblar las pruebas" }
& .\Tests\calculadora-tests.exe
if ($LASTEXITCODE -ne 0) { throw "Fallo el caso numero $LASTEXITCODE" }
```

El ejecutor finaliza con codigo `0` si todos pasan; si falla un caso, devuelve su numero. `Tests/Pruebas.inc` conserva rutinas auxiliares para depurar lectura decimal, precedencia y presentacion.

## Guia para continuar el desarrollo

1. Mantener la logica aritmetica en `Model/Operaciones.inc` y los datos del modelo en `Model/Estado.inc`.
2. Mantener el despacho de mensajes y la entrada del usuario en `Controller/`.
3. Mantener el dibujo, colores y actualizacion de pantallas en `View/`.
4. Al agregar controles, definir sus IDs en `Controller/Ids.inc` y sus estilos y coordenadas en `View/Res/calculadoraDlg.rc`.
5. Conservar el estilo owner-draw de los botones para que `WM_DRAWITEM` y el dibujo redondeado sigan funcionando.
6. Reconstruir el recurso y el ejecutable con GoRC y FASM despues de cambios.

El `.gitignore` del proyecto excluye el ejecutable, el recurso compilado, archivos temporales de RadASM y `Bak/`. Las copias de seguridad de `Bak/` se conservan localmente y no se versionan.
