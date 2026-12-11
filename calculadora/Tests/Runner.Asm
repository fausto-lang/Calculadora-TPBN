format PE GUI 4.0
entry inicioPruebas

include 'Win32a.inc'

section '.data' data readable writeable
include 'Controller/Estado.inc'
include 'Model/Estado.inc'

numeroPrueba dd 0
casoSuma db '2+3',0
casoRestaNegativa db '5-8',0
casoMultiplicacion db '2.5x4',0
casoDivision db '7.5/2.5',0
casoPorcentajeSimple db '10%',0
casoPorcentajeSuma db '10+10%',0
casoPorcentajeResta db '10-10%',0
casoPorcentajeMultiplicacion db '10x10%',0
casoPorcentajeDivision db '10/10%',0
casoPorcentajeDoble db '8%%9',0
casoPrecedencia db '2+3x4',0
casoPrecedenciaDivision db '7.5/2.5+1',0
casoDecimalNegativo db '-1.25x2',0
casoPorcentajeAntesSuma db '10%+10',0
casoPorcentajeEnCadena db '10+10%x2',0
casoDivisionTruncada db '1/3',0
casoMultiplicacionNegativa db '2x-3',0
casoSumaDecimal db '1.25+2.5',0
casoRestaDecimal db '1-2.25',0
casoDivisionNegativa db '-7.5/2.5',0
casoPrecedenciaMixta db '3x4+5',0
casoDivisionMultiplicacion db '20/4x2',0
casoPorcentajeConDecimal db '12.5+10%',0
casoPorcentajeNegativo db '-10x10%',0
casoPorcentajeFactorMasSuma db '10x10%+2',0
casoInvalidOperadores db '10++2',0
casoInvalidDecimales db '2.123+1',0
casoInvalidFinal db '1/',0
casoPorcentajeTriple db '8%%%9',0
casoDivisionCero db '1/0',0
casoCeroEntreCero db '0/0',0
casoOverflowSuma db '20000000+20000000',0
casoOverflowMultiplicacion db '50000x50000',0

section '.code' code readable executable
include 'Model/Operaciones.inc'
include 'Controller/Entrada.inc'

proc ActualizarPantallas
    ret
endp

proc ComprobarCaso pExpresion, valorEsperado, estadoEsperado
    push esi
    push edi
    inc dword [numeroPrueba]
    mov esi, [pExpresion]
    mov edi, expresion

copiarCaso:
    mov al, [esi]
    mov [edi], al
    inc esi
    inc edi
    cmp al, 0
    jne copiarCaso

    stdcall ProcesarOperacion
    mov eax, [estadoEsperado]
    cmp byte [estadoCalculo], al
    jne casoFallido
    cmp al, 1
    jne casoCorrecto
    mov eax, [valorEsperado]
    cmp [acumulador], eax
    jne casoFallido

casoCorrecto:
    xor eax, eax
    jmp finalizarCaso

casoFallido:
    mov eax, [numeroPrueba]

finalizarCaso:
    pop edi
    pop esi
    ret
endp

proc ComprobarEntradaPorcentaje
    push esi
    push edi
    inc dword [numeroPrueba]
    mov byte [expresion], '1'
    mov byte [expresion+1], '0'
    mov byte [expresion+2], '%'
    mov byte [expresion+3], 0
    mov dword [posicion], 3
    mov byte [resultadoReciente], 0
    stdcall AgregarOperador, '+'
    cmp byte [expresion+3], '+'
    jne entradaFallida
    stdcall AgregarDigito, 1
    stdcall AgregarDigito, 0
    stdcall ProcesarOperacion
    cmp byte [estadoCalculo], 1
    jne entradaFallida
    cmp dword [acumulador], 1010
    jne entradaFallida

    mov byte [expresion], '8'
    mov byte [expresion+1], '%'
    mov byte [expresion+2], 0
    mov dword [posicion], 2
    stdcall AgregarOperador, '%'
    stdcall AgregarDigito, 9
    stdcall ProcesarOperacion
    cmp byte [estadoCalculo], 1
    jne entradaFallida
    cmp dword [acumulador], 0
    jne entradaFallida
    xor eax, eax
    jmp finalizarEntrada

entradaFallida:
    mov eax, [numeroPrueba]

finalizarEntrada:
    pop edi
    pop esi
    ret
endp

inicioPruebas:
    stdcall ComprobarCaso, casoSuma, 500, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoRestaNegativa, -300, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoMultiplicacion, 1000, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoDivision, 300, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoPorcentajeSimple, 10, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoPorcentajeSuma, 1100, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoPorcentajeResta, 900, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoPorcentajeMultiplicacion, 100, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoPorcentajeDivision, 10000, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoPorcentajeDoble, 0, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoPrecedencia, 1400, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoPrecedenciaDivision, 400, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoDecimalNegativo, -250, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoPorcentajeAntesSuma, 1010, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoPorcentajeEnCadena, 1200, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoDivisionTruncada, 33, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoMultiplicacionNegativa, -600, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoSumaDecimal, 375, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoRestaDecimal, -125, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoDivisionNegativa, -300, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoPrecedenciaMixta, 1700, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoDivisionMultiplicacion, 1000, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoPorcentajeConDecimal, 1375, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoPorcentajeNegativo, -100, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoPorcentajeFactorMasSuma, 300, 1
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoInvalidOperadores, 0, 0
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoInvalidDecimales, 0, 0
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoInvalidFinal, 0, 0
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoPorcentajeTriple, 0, 0
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoDivisionCero, 0, 2
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoCeroEntreCero, 0, 2
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoOverflowSuma, 0, 2
    test eax, eax
    jnz salir
    stdcall ComprobarCaso, casoOverflowMultiplicacion, 0, 2
    test eax, eax
    jnz salir
    stdcall ComprobarEntradaPorcentaje

salir:
    invoke ExitProcess, eax

section '.idata' import data readable writeable
library kernel, 'KERNEL32.DLL'
import kernel, ExitProcess, 'ExitProcess'

