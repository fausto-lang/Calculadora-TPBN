proc DlgProc hWnd, uMsg, wParam, lParam
    push ebx
    mov eax, [uMsg]
    cmp eax, WM_INITDIALOG
    je inicializar
    cmp eax, WM_COMMAND
    je comando
    cmp eax, WM_CLOSE
    je cerrar
    xor eax, eax
    jmp finalizar

inicializar:
    mov eax, [hWnd]
    mov [pWnd], eax
    mov byte [resultado_texto], '0'
    mov byte [resultado_texto+1], 0
    invoke GetDlgItem, [pWnd], ventana_operacion
    invoke SendMessageA, eax, EM_SETREADONLY, 1, 0
    invoke GetDlgItem, [pWnd], ventana_operacion
    invoke SetWindowLongA, eax, GWL_WNDPROC, EditProc
    mov [procedimientoOriginal], eax
    mov byte [expresion], 0
    stdcall ActualizarPantallas
    mov eax, 1
    jmp finalizar

comando:
    mov eax, [wParam]
    and eax, 0FFFFh
    cmp eax, salir_btn
    je cerrar
    cmp eax, cero
    je digito_0
    cmp eax, uno
    je digito_1
    cmp eax, dos
    je digito_2
    cmp eax, tres
    je digito_3
    cmp eax, cuatro
    je digito_4
    cmp eax, cinco
    je digito_5
    cmp eax, seis
    je digito_6
    cmp eax, siete
    je digito_7
    cmp eax, ocho
    je digito_8
    cmp eax, nueve
    je digito_9
    cmp eax, suma
    je operador_suma
    cmp eax, resta
    je operador_resta
    cmp eax, multiplicacion
    je operador_multiplicacion
    cmp eax, division
    je operador_division
    cmp eax, porcentaje
    je operador_porcentaje
    cmp eax, punto
    je operador_punto
    cmp eax, igual_btn
    je operador_igual
    cmp eax, borrar_btn
    je borrar
    cmp eax, retroceder_btn
    je retroceder
    xor eax, eax
    jmp finalizar

digito_0:
    stdcall AgregarDigito, 0
    jmp comando_procesado
digito_1:
    stdcall AgregarDigito, 1
    jmp comando_procesado
digito_2:
    stdcall AgregarDigito, 2
    jmp comando_procesado
digito_3:
    stdcall AgregarDigito, 3
    jmp comando_procesado
digito_4:
    stdcall AgregarDigito, 4
    jmp comando_procesado
digito_5:
    stdcall AgregarDigito, 5
    jmp comando_procesado
digito_6:
    stdcall AgregarDigito, 6
    jmp comando_procesado
digito_7:
    stdcall AgregarDigito, 7
    jmp comando_procesado
digito_8:
    stdcall AgregarDigito, 8
    jmp comando_procesado
digito_9:
    stdcall AgregarDigito, 9
    jmp comando_procesado

operador_suma:
    stdcall AgregarOperador, '+' 
    jmp comando_procesado
operador_resta:
    stdcall AgregarOperador, '-'
    jmp comando_procesado
operador_multiplicacion:
    stdcall AgregarOperador, 'x'
    jmp comando_procesado
operador_division:
    stdcall AgregarOperador, '/'
    jmp comando_procesado
operador_porcentaje:
    stdcall AgregarOperador, '%'
    jmp comando_procesado
operador_punto:
    stdcall AgregarPunto
    jmp comando_procesado
operador_igual:
    stdcall ProcesarOperacion

    cmp byte [estadoCalculo], 2
    je mostrarError

    cmp byte [estadoCalculo], 1
    jne comando_procesado

    stdcall MostrarResultadoDecimal
    push esi
    push edi

    mov esi, pantalla
    mov edi, expresion
    mov ecx, 0

copiarResultado:
    mov al, [esi]
    cmp al, 0
    je terminarCopia

    mov [edi], al
    inc esi
    inc edi
    inc ecx
    jmp copiarResultado

terminarCopia:
    mov byte [edi], 0
    mov [posicion], ecx

    pop edi
    pop esi
    
    mov byte [resultadoReciente], 1
    jmp comando_procesado

mostrarError:
    invoke SetDlgItemText, [pWnd], ventana_resultado, mensajeError
    jmp comando_procesado
borrar:
    stdcall BorrarTodo
    jmp comando_procesado
retroceder:
    stdcall Retroceder
    jmp comando_procesado
comando_procesado:
    stdcall ActualizarResultadoEnVivo
    mov eax, 1
    jmp finalizar

cerrar:
    invoke EndDialog, [hWnd], 0
    mov eax, 1
    jmp finalizar

finalizar:
    pop ebx
    ret
endp

proc ActualizarResultadoEnVivo

    stdcall ProcesarOperacion

    cmp byte [estadoCalculo], 1
    je mostrarResultadoVivo

    cmp byte [estadoCalculo], 2
    je mostrarErrorVivo

    ret

mostrarResultadoVivo:
    stdcall MostrarResultadoDecimal
    ret

mostrarErrorVivo:
    invoke SetDlgItemText, [pWnd], ventana_resultado, mensajeError
    ret

endp

proc EditProc hEdit, uMsg, wParam, lParam
    mov eax, [uMsg]
    cmp eax, WM_KEYDOWN
    je bloquearEntrada
    cmp eax, WM_KEYUP
    je bloquearEntrada
    cmp eax, WM_CHAR
    je bloquearEntrada
    cmp eax, WM_SYSKEYDOWN
    je bloquearEntrada
    cmp eax, WM_SYSKEYUP
    je bloquearEntrada
    cmp eax, WM_SYSCHAR
    je bloquearEntrada
    cmp eax, WM_PASTE
    je bloquearEntrada
    cmp eax, WM_CUT
    je bloquearEntrada
    cmp eax, WM_CLEAR
    je bloquearEntrada
    cmp eax, WM_UNDO
    je bloquearEntrada
    invoke CallWindowProcA, [procedimientoOriginal], [hEdit], [uMsg], [wParam], [lParam]
    ret

bloquearEntrada:
    xor eax, eax
    ret
endp
