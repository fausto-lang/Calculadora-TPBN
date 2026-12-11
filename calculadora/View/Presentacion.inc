proc ActualizarPantallas
    invoke SetDlgItemText, [pWnd], ventana_operacion, expresion
    invoke SetDlgItemText, [pWnd], ventana_resultado, resultado_texto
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
    je mostrarResultadoEntero

    cinvoke wsprintf, pantalla, formatoResultado, esi, [parteIntResultado], [parteDoubleResul]
    jmp mostrarResultado

mostrarResultadoEntero:
    cinvoke wsprintf, pantalla, formatoEntero, esi, [parteIntResultado]

mostrarResultado:
    invoke SetDlgItemText, [pWnd], ventana_resultado, pantalla

    pop esi
    pop ebx
    pop eax
    ret
endp

proc DibujarBotonRedondeado pElemento
    push ebx
    push edi
    push esi

    mov esi, [pElemento]
    mov eax, [esi + 28]
    mov [rectanguloBoton], eax
    mov eax, [esi + 32]
    mov [rectanguloBoton + 4], eax
    mov eax, [esi + 36]
    mov [rectanguloBoton + 8], eax
    mov eax, [esi + 40]
    mov [rectanguloBoton + 12], eax

    mov eax, [esi + 4]
    cmp eax, igual_btn
    je botonIgual
    cmp eax, division
    je botonOperacion
    cmp eax, porcentaje
    je botonOperacion
    cmp eax, multiplicacion
    je botonOperacion
    cmp eax, resta
    je botonOperacion
    cmp eax, suma
    je botonOperacion
    cmp eax, borrar_btn
    je botonOperacion
    cmp eax, retroceder_btn
    je botonOperacion

    mov eax, [brochaBotonNeutro]
    mov edx, [lapizBotonNeutro]
    mov ecx, 00FFFFFFh
    test dword [esi + 16], ODS_SELECTED
    jz guardarEstiloBoton
    mov eax, [brochaBotonNeutroPresionado]
    jmp guardarEstiloBoton

botonOperacion:
    mov eax, [brochaBotonOperacion]
    mov edx, [lapizBoton]
    mov ecx, 00FFFFFFh
    test dword [esi + 16], ODS_SELECTED
    jz guardarEstiloBoton
    mov eax, [brochaBotonPresionado]
    jmp guardarEstiloBoton

botonIgual:
    mov eax, [brochaBotonIgual]
    mov edx, [lapizBotonIgual]
    mov ecx, 00FFFFFFh
    test dword [esi + 16], ODS_SELECTED
    jz guardarEstiloBoton
    mov eax, [brochaBotonIgualPresionado]

guardarEstiloBoton:
    mov [brochaSeleccionada], eax
    mov [lapizSeleccionado], edx
    mov [colorTextoBoton], ecx

    invoke FillRect, [esi + 24], rectanguloBoton, [brochaFondo]
    invoke SelectObject, [esi + 24], [brochaSeleccionada]
    mov ebx, eax
    invoke SelectObject, [esi + 24], [lapizSeleccionado]
    mov edi, eax
    invoke RoundRect, [esi + 24], [rectanguloBoton], [rectanguloBoton + 4], [rectanguloBoton + 8], [rectanguloBoton + 12], 24, 24
    invoke SelectObject, [esi + 24], edi
    invoke SelectObject, [esi + 24], ebx
    invoke SetBkMode, [esi + 24], TRANSPARENT
    invoke SetTextColor, [esi + 24], [colorTextoBoton]
    invoke GetWindowTextA, [esi + 20], textoBoton, 32
    invoke DrawTextA, [esi + 24], textoBoton, -1, rectanguloBoton, DT_CENTER or DT_VCENTER or DT_SINGLELINE

    pop esi
    pop edi
    pop ebx
    ret
endp

proc RedondearControl hControl
    push ebx
    push esi

    invoke GetWindowRect, [hControl], rectanguloBoton
    test eax, eax
    jz redondeoFallido

    mov eax, [rectanguloBoton + 8]
    sub eax, [rectanguloBoton]
    mov ebx, eax
    mov eax, [rectanguloBoton + 12]
    sub eax, [rectanguloBoton + 4]
    mov esi, eax

    invoke CreateRoundRectRgn, 0, 0, ebx, esi, 24, 24
    test eax, eax
    jz redondeoFallido
    mov ebx, eax

    invoke SetWindowRgn, [hControl], ebx, 1
    test eax, eax
    jnz redondeoCorrecto

    invoke DeleteObject, ebx
    jmp redondeoFallido

redondeoCorrecto:
    mov eax, 1
    jmp finalizarRedondeo

redondeoFallido:
    xor eax, eax

finalizarRedondeo:
    pop esi
    pop ebx
    ret
endp
