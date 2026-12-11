	proc ProbarProcesamiento
    
    mov byte [expresion], '2'
    mov byte [expresion+1], '.'
    mov byte [expresion+2], '5'
    mov byte [expresion+3], 'x'
    mov byte [expresion+4], '3'
    mov byte [expresion+5], 0

    stdcall ProcesarOperacion

    invoke SetDlgItemInt, [pWnd], ventana_operacion, [acumulador], 0

    ret
endp

proc ProbarMostrarDecimal
    mov dword [acumulador], 300

    stdcall MostrarResultadoDecimal

    ret
endp

proc ProbarLecturaDecimal
    
	mov byte [expresion], '-'
	mov byte [expresion+1], '1'
	mov byte [expresion+2], '.'
	mov byte [expresion+3], '2'
	mov byte [expresion+4], '5'
	mov byte [expresion+5], 0

    mov dword [indiceLectura], 0

    stdcall LeerEnteroDesdeIndice
    invoke SetDlgItemInt, [pWnd], ventana_operacion, [numeroActual], 1

    ret
endp

proc ProbarPrecedencia
    mov byte [expresion], '7'
    mov byte [expresion+1], '.'
    mov byte [expresion+2], '5'
    mov byte [expresion+3], '/'
    mov byte [expresion+4], '2'
    mov byte [expresion+5], '.'
    mov byte [expresion+6], '5'
    mov byte [expresion+7], 0

    stdcall EvaluarConPrecedencia

    invoke SetDlgItemInt, [pWnd], ventana_operacion, [acumulador], 0

    ret
endp

proc ProbarTermino
    mov byte [expresion], '3'
    mov byte [expresion+1], 'x'
    mov byte [expresion+2], '4'
    mov byte [expresion+3], 0

    mov dword [indiceLectura], 0
    mov byte [estadoCalculo], 1

    stdcall ProcesarTermino

    invoke SetDlgItemInt, [pWnd], ventana_operacion, [resultadoTermino], 1

    ret
endp

proc ProbarLecturaIndice
    mov byte [expresion], '1'
    mov byte [expresion+1], '2'
    mov byte [expresion+2], '+'
    mov byte [expresion+3], '3'
    mov byte [expresion+4], 'x'
    mov byte [expresion+5], '4'
    mov byte [expresion+6], 0

    mov dword [indiceLectura], 3

    stdcall LeerEnteroDesdeIndice

    invoke SetDlgItemInt, [pWnd], ventana_operacion, [numeroActual], 0

    ret
endp
