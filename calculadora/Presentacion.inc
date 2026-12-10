proc ActualizarPantallas
    invoke SetDlgItemText, [pWnd], ventana_operacion, expresion
    invoke SetDlgItemText, [pWnd], ventana_resultado, expresion
    ret
endp

proc MostrarResultadoDecimal
    push eax
    push ebx
    push esi

    mov eax, [acumulador]
    mov esi, signoPositivo

    cmp eax, 0
    jge separarResultado

    mov esi, signoNegativo
    neg eax

separarResultado:
    xor edx, edx
    mov ebx, 100
    div ebx

    mov [parteIntResultado], eax
    mov [parteDoubleResul], edx

    cmp edx, 0
    je mostrarEntero

    cinvoke wsprintf, pantalla, formatoResultado, esi, [parteIntResultado], [parteDoubleResul]
    jmp mostrarPantalla

mostrarEntero:
    cinvoke wsprintf, pantalla, formatoEntero, esi, [parteIntResultado]

mostrarPantalla:
    invoke SetDlgItemText, [pWnd], ventana_resultado, pantalla

    pop esi
    pop ebx
    pop eax
    ret
endp