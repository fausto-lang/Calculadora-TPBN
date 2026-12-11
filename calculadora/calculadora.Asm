format PE GUI 4.0
entry inicio

include 'Win32a.inc'
include 'Controller/Ids.inc'

section '.data' data readable writeable
include 'Controller/Estado.inc'
include 'Model/Estado.inc'
include 'View/Estado.inc'
section '.code' code readable executable

inicio:
    invoke GetModuleHandle, 0
    invoke DialogBoxParam, eax, ventana_1, 0, DlgProc, 0
    invoke ExitProcess, 0

include 'calculadora.Inc'

section '.idata' import data readable writeable

library kernel, 'KERNEL32.DLL', \
        user,   'USER32.DLL', \
        gdi,    'GDI32.DLL'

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
       SendMessageA,    'SendMessageA', \
       MessageBoxA,     'MessageBoxA', \
       GetWindowTextA,  'GetWindowTextA', \
       DrawTextA,       'DrawTextA', \
       FillRect,        'FillRect', \
       GetWindowRect,   'GetWindowRect', \
       SetWindowRgn,    'SetWindowRgn'

import gdi, \
       CreateSolidBrush, 'CreateSolidBrush', \
       CreatePen,        'CreatePen', \
       DeleteObject,     'DeleteObject', \
       SetBkColor,       'SetBkColor', \
       SetTextColor,     'SetTextColor', \
       SetBkMode,        'SetBkMode', \
       SelectObject,     'SelectObject', \
       RoundRect,        'RoundRect', \
       CreateRoundRectRgn, 'CreateRoundRectRgn'

section '.rsrc' resource from 'calculadora.res' data readable
