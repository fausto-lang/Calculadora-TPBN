proc SumarNumeros
    mov eax, [acumulador]
    add eax, [numeroActual]
    jo errorSuma
    mov [acumulador], eax
    ret

errorSuma:
    mov byte [estadoCalculo], 2
    ret
endp

proc RestarNumeros
    mov eax, [acumulador]
    sub eax, [numeroActual]
    jo errorResta
    mov [acumulador], eax
    ret

errorResta:
    mov byte [estadoCalculo], 2
    ret
endp

proc MultiNumeros
    ; Los operandos usan dos decimales implicitos.
    ; Producto de 64 bits y division entre 100 para conservar la escala.
    mov eax, [acumulador]
    imul dword [numeroActual]

    ; INT_MAX * 100 = 00000031:FFFFFF9C
    cmp edx, 31h
    jg errorMultiplicacion
    jl comprobarLimiteInferior
    cmp eax, 0FFFFFF9Ch
    ja errorMultiplicacion
    jmp dividirProducto

comprobarLimiteInferior:
    ; INT_MIN * 100 = FFFFFFCE:00000000
    cmp edx, 0FFFFFFCEh
    jl errorMultiplicacion
    jg dividirProducto
    cmp eax, 0
    jne errorMultiplicacion

dividirProducto:
    idiv dword [escalaDecimal]
    mov [acumulador], eax
    ret

errorMultiplicacion:
    mov byte [estadoCalculo], 2
    ret
endp

proc DividirNumeros
    push ebx
    push esi
    
    mov ebx, [numeroActual]
    cmp ebx, 0
    je errorDivision
    mov esi, [acumulador]
    xor esi, ebx
    mov eax, [acumulador]
    imul dword [escalaDecimal]
    cmp edx, 0
    jge numeradorPositivo

    neg eax
    adc edx, 0
    neg edx

numeradorPositivo:
    cmp ebx, 0
    jge divisorPositivo
    neg ebx

divisorPositivo:
    cmp ebx, 0
    jl dividirSeguro

    cmp edx, ebx
    jge errorDivision

dividirSeguro:
    div ebx
    test esi, 80000000h
    jnz resultadoNegativo

    test eax, 80000000h
    jnz errorDivision
    jmp guardarDivision

resultadoNegativo:
    test eax, 80000000h
    jz aplicarNegativo

    cmp eax, 80000000h
    jne errorDivision

aplicarNegativo:
    neg eax

guardarDivision:
    mov [acumulador], eax
    pop esi
    pop ebx
    ret

errorDivision:
    mov byte [estadoCalculo], 2
    pop esi
    pop ebx
    ret
endp

proc CalcularModulo
    cmp dword [numeroActual], 0
    je errorModulo

    mov eax, [acumulador]
    cmp eax, 80000000h
    jne realizarModulo
    cmp dword [numeroActual], -1
    je errorModulo

realizarModulo:
    mov eax, [acumulador]
    cdq
    idiv dword [numeroActual]
    mov [acumulador], edx
    ret

errorModulo:
    mov byte [estadoCalculo], 2
    ret
endp

proc EvaluarOperacion
    mov al, [operadorPendiente]

    cmp al, '+'
    je evaluarSuma

    cmp al, '-'
    je evaluarResta

    cmp al, 'x'
    je evaluarMultiplicacion

    cmp al, '/'
    je evaluarDivision

    cmp al, '%'
    je evaluarModulo

    ret

evaluarSuma:
    stdcall SumarNumeros
    ret

evaluarResta:
    stdcall RestarNumeros
    ret

evaluarMultiplicacion:
    stdcall MultiNumeros
    ret

evaluarDivision:
    stdcall DividirNumeros
    ret

evaluarModulo:
    stdcall CalcularModulo
    ret
endp

proc IdentificarOperador
    push esi

    mov esi, 0
    mov byte [operadorPendiente], 0

buscarOperadorIdentificacion:
    mov al, [expresion + esi]

    cmp al, 0
    je finIdentificar

    cmp al, '+'
    je guardarOperador

    cmp al, '-'
    je guardarOperador

    cmp al, 'x'
    je guardarOperador

    cmp al, '/'
    je guardarOperador

    cmp al, '%'
    je guardarOperador

    inc esi
    jmp buscarOperadorIdentificacion

guardarOperador:
    mov [operadorPendiente], al

finIdentificar:
    pop esi
    ret
endp

proc CalcularExpresion
    stdcall LeerPrimerEntero
    mov eax, [numeroActual]
    mov [acumulador], eax
    stdcall IdentificarOperador

    cmp byte [operadorPendiente], 0
    je finCalcular

    stdcall LeerSegundoEntero

    stdcall EvaluarOperacion

finCalcular:
    ret
endp

proc ValidarOperacion
    push esi

    mov byte [operacionValida], 0
    mov esi, 0

validarNumero:
    mov al, [expresion + esi]
    cmp al, '-'
    jne comprobarDigito
    inc esi

comprobarDigito:
    mov al, [expresion + esi]
    cmp al, '0'
    jl finValidacion
    cmp al, '9'
    jg finValidacion

recorrerDigitos:
    mov al, [expresion + esi]

    cmp al, '0'
    jl comprobarPunto
    cmp al, '9'
    jg comprobarPunto

    inc esi
    jmp recorrerDigitos

comprobarPunto:
    cmp al, '.'
    jne comprobarOperador

    inc esi
    mov al, [expresion + esi]
    cmp al, '0'
    jl finValidacion
    cmp al, '9'
    jg finValidacion

    inc esi
    mov al, [expresion + esi]

    cmp al, '0'
    jl comprobarOperador
    cmp al, '9'
    jg comprobarOperador

    inc esi
    mov al, [expresion + esi]
    cmp al, '0'
    jl comprobarOperador
    cmp al, '9'
    jle finValidacion

comprobarOperador:
    mov al, [expresion + esi]

    cmp al, 0
    je expresionCorrecta

    cmp al, '+'
    je siguienteNumero

    cmp al, '-'
    je siguienteNumero

    cmp al, 'x'
    je siguienteNumero

    cmp al, '/'
    je siguienteNumero

    cmp al, '%'
    je siguienteNumero

    jmp finValidacion

siguienteNumero:
    inc esi
    jmp validarNumero

expresionCorrecta:
    mov byte [operacionValida], 1

finValidacion:
    pop esi
    ret
endp

proc ProcesarOperacion
    mov byte [estadoCalculo], 0

    stdcall ValidarOperacion

    cmp byte [operacionValida], 1
    jnz finProcesar

    mov byte [estadoCalculo], 1

    stdcall EvaluarConPrecedencia

finProcesar:
    ret
endp

proc LeerPrimerEntero
    push esi
    push ebx

    mov dword [numeroActual], 0
    mov esi, 0

leerDigito:
    mov ecx, 0
    mov cl, [expresion + esi]

    cmp cl, '0'
    jl finLectura
    cmp cl, '9'
    jg finLectura

    sub cl, '0'

    mov eax, [numeroActual]
    mov ebx, 10
    mul ebx
    add eax, ecx

    mov [numeroActual], eax

    inc esi
    jmp leerDigito

finLectura:
    pop ebx
    pop esi
    ret
endp  

proc LeerSegundoEntero
    push esi
    push ebx

    mov dword [numeroActual], 0
    mov esi, 0

buscarOperador:
    mov al, [expresion + esi]

    cmp al, 0
    je finSegundoEntero

    cmp al, '+'
    je operadorEncontrado
    cmp al, '-'
    je operadorEncontrado
    cmp al, 'x'
    je operadorEncontrado
    cmp al, '/'
    je operadorEncontrado
    cmp al, '%'
    je operadorEncontrado

    inc esi
    jmp buscarOperador

operadorEncontrado:
    inc esi

leerSegundoDigito:
    mov ecx, 0
    mov cl, [expresion + esi]

    cmp cl, '0'
    jl finSegundoEntero
    cmp cl, '9'
    jg finSegundoEntero

    sub cl, '0'

    mov eax, [numeroActual]
    imul eax, 10
    add eax, ecx

    mov [numeroActual], eax

    inc esi
    jmp leerSegundoDigito

finSegundoEntero:
    pop ebx
    pop esi
    ret
endp

proc LeerEnteroDesdeIndice
    push esi
    push ebx

    mov dword [numeroActual], 0
    mov dword [parteDecimal], 0
    mov dword [cantidadDecimales], 0
    mov dword [signoNumero], 1

    mov esi, [indiceLectura]

    mov al, [expresion + esi]
    cmp al, '-'
    jne leerParteEntera

    mov dword [signoNumero], -1
    inc esi

leerParteEntera:
    mov ecx, 0
    mov cl, [expresion + esi]

    cmp cl, '0'
    jl comprobarPuntoDecimal
    cmp cl, '9'
    jg comprobarPuntoDecimal

    sub cl, '0'

    mov eax, [numeroActual]
    imul eax, 10
    add eax, ecx
    mov [numeroActual], eax

    inc esi
    jmp leerParteEntera

comprobarPuntoDecimal:
    cmp cl, '.'
    jne finalizarNumero

    inc esi

    mov ecx, 0
    mov cl, [expresion + esi]

    cmp cl, '0'
    jl finalizarNumero
    cmp cl, '9'
    jg finalizarNumero

    sub cl, '0'
    mov [parteDecimal], ecx

    mov dword [cantidadDecimales], 1

    inc esi

    mov ecx, 0
    mov cl, [expresion + esi]

    cmp cl, '0'
    jl ajustarDecimal
    cmp cl, '9'
    jg ajustarDecimal

    sub cl, '0'

    mov eax, [parteDecimal]
    imul eax, 10
    add eax, ecx
    mov [parteDecimal], eax

    mov dword [cantidadDecimales], 2

    inc esi
    jmp finalizarNumero

ajustarDecimal:
    mov eax, [parteDecimal]
    imul eax, 10
    mov [parteDecimal], eax

finalizarNumero:
    mov eax, [numeroActual]
    imul eax, 100

    add eax, [parteDecimal]

    cmp dword [signoNumero], -1
    jne guardarNumero

    neg eax

guardarNumero:
    mov [numeroActual], eax
    mov [indiceLectura], esi

    pop ebx
    pop esi
    ret
endp

proc ProcesarTermino
	push esi
    stdcall LeerEnteroDesdeIndice

    mov eax, [numeroActual]
    mov [acumulador], eax

siguienteOperadorTermino:
    mov esi, [indiceLectura]
    mov al, [expresion + esi]

    cmp al, 'x'
    je multiplicarTermino

    cmp al, '/'
    je dividirTermino

    cmp al, '%'
    je moduloTermino

    jmp finProcesarTermino

multiplicarTermino:
    mov byte [operadorPendiente], 'x'
    jmp ejecutarTermino

dividirTermino:
    mov byte [operadorPendiente], '/'
    jmp ejecutarTermino

moduloTermino:
    mov byte [operadorPendiente], '%'

ejecutarTermino:
    inc esi
    mov [indiceLectura], esi

    stdcall LeerEnteroDesdeIndice

    stdcall EvaluarOperacion

    cmp byte [estadoCalculo], 2
    je finProcesarTermino

    jmp siguienteOperadorTermino

finProcesarTermino:
    mov eax, [acumulador]
    mov [resultadoTermino], eax

    pop esi
    ret
endp

proc EvaluarConPrecedencia
    push esi

    mov dword [indiceLectura], 0
    mov dword [resultadoTotal], 0
    mov byte [operadorTermino], '+'
    mov byte [estadoCalculo], 1

siguienteTermino:
    stdcall ProcesarTermino

    cmp byte [estadoCalculo], 2
    je finEvaluarPrecedencia

    mov eax, [resultadoTermino]

    cmp byte [operadorTermino], '-'
    je restarTermino

    add [resultadoTotal], eax
    jo errorPrecedencia
    jmp revisarSiguienteOperador

restarTermino:
    sub [resultadoTotal], eax
    jo errorPrecedencia

revisarSiguienteOperador:
    mov esi, [indiceLectura]
    mov al, [expresion + esi]

    cmp al, 0
    je finEvaluarPrecedencia

    cmp al, '+'
    je guardarSignoTermino

    cmp al, '-'
    je guardarSignoTermino

    jmp finEvaluarPrecedencia

guardarSignoTermino:
    mov [operadorTermino], al

    inc esi
    mov [indiceLectura], esi

    jmp siguienteTermino

errorPrecedencia:
    mov byte [estadoCalculo], 2
    jmp finEvaluarPrecedencia

finEvaluarPrecedencia:
    mov eax, [resultadoTotal]
    mov [acumulador], eax

    pop esi
    ret
endp
