proc AgregarDigito digito
    push esi
    cmp byte [resultadoReciente], 1
    jne continuarDigito

    mov dword [posicion], 0
    mov byte [expresion], 0
    mov byte [resultadoReciente], 0

continuarDigito:
    mov eax, [posicion]
    cmp eax, 98
    jge finAgregarDigito
    mov esi, eax
    xor ecx, ecx

contarDigitos:
    cmp esi, 0
    je verificarLimite

    dec esi
    mov dl, [expresion + esi]

    cmp dl, '+'
    je verificarLimite
    cmp dl, '-'
    je verificarLimite
    cmp dl, 'x'
    je verificarLimite
    cmp dl, '/'
    je verificarLimite
    cmp dl, '%'
    je verificarLimite

    cmp dl, '.'
    je contarDigitos

    inc ecx
    jmp contarDigitos

verificarLimite:
    cmp ecx, 19
    jge finAgregarDigito
    mov esi, [posicion]

buscarDecimalDigito:
    cmp esi, 0
    je escribirDigito

    dec esi
    mov dl, [expresion + esi]

    cmp dl, '.'
    je contarDecimalDigito
    cmp dl, '+'
    je escribirDigito
    cmp dl, '-'
    je escribirDigito
    cmp dl, 'x'
    je escribirDigito
    cmp dl, '/'
    je escribirDigito
    cmp dl, '%'
    je escribirDigito

    jmp buscarDecimalDigito

contarDecimalDigito:
    mov ecx, [posicion]
    sub ecx, esi
    dec ecx
    cmp ecx, 2
    jge finAgregarDigito

escribirDigito:
    mov eax, [posicion]
    mov ecx, [digito]
    add ecx, '0'
    mov [expresion + eax], cl
    inc eax
    mov [posicion], eax
    mov byte [expresion + eax], 0
    stdcall ActualizarPantallas

finAgregarDigito:
    pop esi
    ret
endp

proc AgregarPunto
    push esi
    mov esi, [posicion]
    cmp esi, 0
    je finAgregarPunto
    mov al, [expresion + esi - 1]
    cmp al, '0'
    jl finAgregarPunto
    cmp al, '9'
    jg finAgregarPunto
buscarPunto:
    cmp esi, 0
    je escribirPunto
    dec esi
    mov al, [expresion + esi]
    cmp al, '.'
    je finAgregarPunto
    cmp al, '+'
    je escribirPunto
    cmp al, '-'
    je escribirPunto
    cmp al, 'x'
    je escribirPunto
    cmp al, '/'
    je escribirPunto
    cmp al, '%'
    je escribirPunto
    jmp buscarPunto
escribirPunto:
    stdcall AgregarCaracter, '.'
finAgregarPunto:
    pop esi
    ret
endp

proc AgregarCaracter caracter
    mov eax, [posicion]
    cmp eax, 98
    jge finAgregarCaracter
    mov ecx, [caracter]
    mov [expresion + eax], cl
    inc eax
    mov [posicion], eax
    mov byte [expresion + eax], 0
    stdcall ActualizarPantallas
finAgregarCaracter:
    ret
endp

proc AgregarOperador operador
    mov eax, [posicion]

    cmp eax, 0
    jne revisarOperadorAnterior

    cmp dword [operador], '-'
    jne finAgregarOperador

    stdcall AgregarCaracter, '-'
    jmp finAgregarOperador

revisarOperadorAnterior:
    mov cl, [expresion + eax - 1]

    cmp cl, '+'
    je comprobarSignoNegativo

    cmp cl, '-'
    je comprobarSignoNegativo

    cmp cl, 'x'
    je comprobarSignoNegativo

    cmp cl, '/'
    je comprobarSignoNegativo

    cmp cl, '%'
    je comprobarPorcentajeAnterior

    mov ecx, [operador]
    stdcall AgregarCaracter, ecx
    jmp finAgregarOperador

comprobarPorcentajeAnterior:
    cmp dword [operador], '%'
    je permitirPorcentajeDoble

    ; Un operador aritmetico puede continuar despues de un porcentaje final.
    mov cl, [expresion + eax - 2]
    cmp cl, '0'
    jl finAgregarOperador
    cmp cl, '9'
    jg finAgregarOperador
    mov ecx, [operador]
    stdcall AgregarCaracter, ecx
    jmp finAgregarOperador

permitirPorcentajeDoble:
    ; Acepta exactamente un segundo % consecutivo, como en 8%%9.
    cmp byte [expresion + eax - 2], '%'
    je finAgregarOperador
    stdcall AgregarCaracter, '%'
    jmp finAgregarOperador

comprobarSignoNegativo:
    cmp dword [operador], '-'
    jne finAgregarOperador
    cmp eax, 1
    je agregarNegativo

    mov cl, [expresion + eax - 2]

    cmp cl, '+'
    je finAgregarOperador
    cmp cl, '-'
    je finAgregarOperador
    cmp cl, 'x'
    je finAgregarOperador
    cmp cl, '/'
    je finAgregarOperador
    cmp cl, '%'
    je finAgregarOperador

agregarNegativo:
    stdcall AgregarCaracter, '-'

finAgregarOperador:
    mov byte [resultadoReciente], 0
    ret
endp

proc BorrarTodo
    mov dword [posicion], 0
    mov byte [expresion], 0
    mov byte [resultadoReciente], 0
    mov byte [estadoCalculo], 0
    mov byte [resultado_texto], '0'
    mov byte [resultado_texto+1], 0
    stdcall ActualizarPantallas
    ret
endp

proc Retroceder
    mov eax, [posicion]
    cmp byte [resultadoReciente], 1
    jne retrocesoNormal

    mov byte [resultadoReciente], 0
    stdcall BorrarTodo
    ret
retrocesoNormal:
    cmp eax, 0
    je terminar_retroceder
    dec eax
    mov [posicion], eax
    mov byte [expresion + eax], 0
    stdcall ActualizarPantallas
terminar_retroceder:
    ret
endp
