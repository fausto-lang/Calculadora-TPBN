format PE GUI 4.0
entry inicio

include 'Win32a.inc'

ventana_1           equ 1
ventana_operacion   equ 1001
ventana_resultado   equ 1002
cero                equ 1022
uno                 equ 1014
dos                 equ 1013
tres                equ 1012
cuatro              equ 1018
cinco               equ 1017
seis                equ 1016
siete               equ 1010
ocho                equ 1009
nueve               equ 1008
suma                equ 1011
resta               equ 1015
multiplicacion      equ 1007
division            equ 1005
porcentaje          equ 1006
punto               equ 1021
igual_btn           equ 1020
retroceder_btn      equ 1004
borrar_btn          equ 1003
salir_btn           equ 1000
WM_CHAR             equ 0102h
WM_KEYDOWN          equ 0100h
WM_KEYUP            equ 0101h
WM_SYSKEYDOWN       equ 0104h
WM_SYSKEYUP         equ 0105h
WM_SYSCHAR          equ 0106h
WM_PASTE            equ 0302h
WM_CUT              equ 0300h
WM_CLEAR            equ 0303h
WM_UNDO             equ 0304h
GWL_WNDPROC         equ -4
EM_SETREADONLY      equ 00CFh

section '.data' data readable writeable
pWnd                dd 0
procedimientoOriginal dd 0
acumulador          dd 0
numeroActual        dd 0
operadorPendiente   db 0
operacionValida     db 0
estadoCalculo       db 0
expresion           rb 100
pantalla            rb 150
posicion            dd 0
indiceLectura       dd 0
signoNumero         dd 1
parteDecimal        dd 0
cantidadDecimales   dd 0
escalaDecimal       dd 100
parteIntResultado   dd 0
parteDoubleResul    dd 0
formatoResultado    db '%s%d.%02d', 0
formatoEntero       db '%s%d', 0
signoPositivo       db 0
signoNegativo       db '-', 0
resultadoTotal      dd 0
resultadoTermino    dd 0
operadorTermino     db 0
resultado_texto 	rb 150
mensajeError 		db 'Error', 0
resultadoReciente	db 0
section '.code' code readable executable

inicio:
    invoke GetModuleHandle, 0
    invoke DialogBoxParam, eax, ventana_1, 0, DlgProc, 0
    invoke ExitProcess, 0

include 'calculadora.Inc'

section '.idata' import data readable writeable

library kernel, 'KERNEL32.DLL', \
        user,   'USER32.DLL'

import kernel, \
       GetModuleHandle, 'GetModuleHandleA', \
       ExitProcess,     'ExitProcess'

import user, \
       DialogBoxParam, 'DialogBoxParamA', \
       EndDialog,      'EndDialog', \
       SetDlgItemText, 'SetDlgItemTextA', \
       SetDlgItemInt,  'SetDlgItemInt', \
       wsprintf,       'wsprintfA', \
       GetDlgItem,      'GetDlgItem', \
       SetWindowLongA,  'SetWindowLongA', \
       CallWindowProcA, 'CallWindowProcA', \
       SendMessageA,    'SendMessageA'

section '.rsrc' resource from 'calculadora.res' data readable
