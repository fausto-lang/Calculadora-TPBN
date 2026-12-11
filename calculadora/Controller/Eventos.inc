proc DlgProc hWnd, uMsg, wParam, lParam
    push ebx
    mov eax, [uMsg]
    cmp eax, WM_CTLCOLORDLG
    je colorearFondo
    cmp eax, WM_CTLCOLOREDIT
    je colorearPantalla
    cmp eax, WM_CTLCOLORSTATIC
    je colorearPantalla
    cmp eax, WM_DRAWITEM
    je dibujarBoton
    cmp eax, WM_INITDIALOG
    je inicializar
    cmp eax, WM_COMMAND
    je comando
    cmp eax, WM_CLOSE
    je cerrar
    cmp eax, WM_DESTROY
    je liberarColores
    xor eax, eax
    jmp finalizar

colorearFondo:
    mov eax, [brochaFondo]
    jmp finalizar

colorearPantalla:
    invoke SetBkColor, [wParam], 002A1C12h
    invoke SetTextColor, [wParam], 00FFFFFFh
    mov eax, [brochaPantalla]
    jmp finalizar

dibujarBoton:
    stdcall DibujarBotonRedondeado, [lParam]
    mov eax, 1
    jmp finalizar

inicializar:
    mov eax, [hWnd]
    mov [pWnd], eax
    invoke CreateSolidBrush, 003A2417h
    test eax, eax
    jz errorCrearColores
    mov [brochaFondo], eax
    invoke CreateSolidBrush, 002A1C12h
    test eax, eax
    jz errorCrearColores
    mov [brochaPantalla], eax
    invoke CreateSolidBrush, 00D18534h
    test eax, eax
    jz errorCrearColores
    mov [brochaBotonOperacion], eax
    invoke CreateSolidBrush, 00A86724h
    test eax, eax
    jz errorCrearColores
    mov [brochaBotonPresionado], eax
    invoke CreatePen, 0, 1, 00A86724h
    test eax, eax
    jz errorCrearColores
    mov [lapizBoton], eax
    invoke CreateSolidBrush, 00E9A50Eh
    test eax, eax
    jz errorCrearColores
    mov [brochaBotonIgual], eax
    invoke CreateSolidBrush, 00B8790Ah
    test eax, eax
    jz errorCrearColores
    mov [brochaBotonIgualPresionado], eax
    invoke CreatePen, 0, 1, 00E9A50Eh
    test eax, eax
    jz errorCrearColores
    mov [lapizBotonIgual], eax
    invoke CreateSolidBrush, 00503725h
    test eax, eax
    jz errorCrearColores
    mov [brochaBotonNeutro], eax
    invoke CreateSolidBrush, 003C4A32h
    test eax, eax
    jz errorCrearColores
    mov [brochaBotonNeutroPresionado], eax
    invoke CreatePen, 0, 1, 003C4A32h
    test eax, eax
    jz errorCrearColores
    mov [lapizBotonNeutro], eax
    mov byte [resultado_texto], '0'
    mov byte [resultado_texto+1], 0
    invoke GetDlgItem, [pWnd], ventana_operacion
    invoke SendMessageA, eax, EM_SETREADONLY, 1, 0
    invoke GetDlgItem, [pWnd], ventana_operacion
    invoke SetWindowLongA, eax, GWL_WNDPROC, EditProc
    mov [procedimientoOriginal], eax
    mov byte [expresion], 0
    stdcall ActualizarPantallas
    mov ebx, 1000

redondearSiguiente:
    cmp ebx, 1023
    jge controlesRedondeados
    invoke GetDlgItem, [pWnd], ebx
    test eax, eax
    jz siguienteControl
    stdcall RedondearControl, eax
    test eax, eax
    jz errorCrearRedondeo

siguienteControl:
    inc ebx
    jmp redondearSiguiente

controlesRedondeados:
    mov eax, 1
    jmp finalizar

errorCrearColores:
    invoke MessageBoxA, [pWnd], errorColor, tituloVentana, MB_ICONERROR
    invoke EndDialog, [pWnd], 0
    mov eax, 1
    jmp finalizar

errorCrearRedondeo:
    invoke MessageBoxA, [pWnd], errorRedondeo, tituloVentana, MB_ICONERROR
    invoke EndDialog, [pWnd], 0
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

liberarColores:
    cmp dword [brochaFondo], 0
    je liberarPantalla
    invoke DeleteObject, [brochaFondo]
    mov dword [brochaFondo], 0
liberarPantalla:
    cmp dword [brochaPantalla], 0
    je liberarBoton
    invoke DeleteObject, [brochaPantalla]
    mov dword [brochaPantalla], 0
liberarBoton:
    cmp dword [brochaBotonOperacion], 0
    je liberarBotonPresionado
    invoke DeleteObject, [brochaBotonOperacion]
    mov dword [brochaBotonOperacion], 0
liberarBotonPresionado:
    cmp dword [brochaBotonPresionado], 0
    je liberarBotonIgualPresionado
    invoke DeleteObject, [brochaBotonPresionado]
    mov dword [brochaBotonPresionado], 0
liberarBotonIgualPresionado:
    cmp dword [brochaBotonIgualPresionado], 0
    je liberarBotonIgual
    invoke DeleteObject, [brochaBotonIgualPresionado]
    mov dword [brochaBotonIgualPresionado], 0
liberarBotonIgual:
    cmp dword [brochaBotonIgual], 0
    je liberarLapiz
    invoke DeleteObject, [brochaBotonIgual]
    mov dword [brochaBotonIgual], 0
liberarLapiz:
    cmp dword [lapizBoton], 0
    je liberarLapizIgual
    invoke DeleteObject, [lapizBoton]
    mov dword [lapizBoton], 0
liberarLapizIgual:
    cmp dword [lapizBotonIgual], 0
    je liberarLapizNeutro
    invoke DeleteObject, [lapizBotonIgual]
    mov dword [lapizBotonIgual], 0
liberarLapizNeutro:
    cmp dword [lapizBotonNeutro], 0
    je liberarBrochaNeutraPresionada
    invoke DeleteObject, [lapizBotonNeutro]
    mov dword [lapizBotonNeutro], 0
liberarBrochaNeutraPresionada:
    cmp dword [brochaBotonNeutroPresionado], 0
    je liberarBrochaNeutra
    invoke DeleteObject, [brochaBotonNeutroPresionado]
    mov dword [brochaBotonNeutroPresionado], 0
liberarBrochaNeutra:
    cmp dword [brochaBotonNeutro], 0
    je coloresLiberados
    invoke DeleteObject, [brochaBotonNeutro]
    mov dword [brochaBotonNeutro], 0
coloresLiberados:
    xor eax, eax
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
