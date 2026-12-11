pantalla            rb 150
formatoResultado    db '%s%d.%02d', 0
formatoEntero       db '%s%d', 0
signoPositivo       db 0
signoNegativo       db '-', 0
resultado_texto     rb 150
mensajeError        db 'Error', 0
tituloVentana       db 'Calculadora', 0
errorColor          db 'No se pudieron preparar los colores de la ventana.', 0
errorRedondeo       db 'No se pudieron redondear todos los controles.', 0
brochaFondo         dd 0
brochaPantalla      dd 0
brochaBotonOperacion dd 0
brochaBotonPresionado dd 0
lapizBoton           dd 0
brochaBotonIgual     dd 0
brochaBotonIgualPresionado dd 0
lapizBotonIgual      dd 0
brochaBotonNeutro    dd 0
brochaBotonNeutroPresionado dd 0
lapizBotonNeutro     dd 0
brochaSeleccionada   dd 0
lapizSeleccionado    dd 0
colorTextoBoton      dd 0
textoBoton          rb 32
rectanguloBoton     rd 4
