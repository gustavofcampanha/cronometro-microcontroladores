; Cronômetro Digital - EdSim51 
; Gustavo Franzin Campanha - 12717700
ORG 0000H

SW0 EQU P2.0  ; Botão para modo rápido
SW1 EQU P2.1  ; Botão para modo lento

START:
    MOV P1, #0FFH  ; Display desligado
    MOV R0, #00H   ; Contador = 0
    MOV R1, #00H   ; Estado parado

; Aguardar botão para iniciar
AGUARDA_INICIO:
    JNB SW0, MODO_RAPIDO
    JNB SW1, MODO_LENTO
    SJMP AGUARDA_INICIO

MODO_RAPIDO:
    MOV R1, #01H
; Espera soltar botão
ESPERA_SOLTA_SW0:
    JB SW0, CONTINUA_EXECUCAO
    SJMP ESPERA_SOLTA_SW0

MODO_LENTO:
    MOV R1, #02H
; Espera soltar botão
ESPERA_SOLTA_SW1:
    JB SW1, CONTINUA_EXECUCAO
    SJMP ESPERA_SOLTA_SW1

CONTINUA_EXECUCAO:

LOOP_CONTAGEM:
    MOV A, R0
    MOV DPTR, #TABELA_DISPLAY
    MOVC A, @A+DPTR
    MOV P1, A

; Delay conforme modo
    MOV A, R1
    CJNE A, #01H, USA_DELAY_LENTO
    ACALL DELAY_250MS
    SJMP VERIFICA_BOTOES

USA_DELAY_LENTO:
    ACALL DELAY_1S

VERIFICA_BOTOES:
    JNB SW0, MODO_RAPIDO
    JNB SW1, MODO_LENTO

    INC R0
    CJNE R0, #0AH, LOOP_CONTAGEM
    MOV R0, #00H
    SJMP LOOP_CONTAGEM

;Tabela de 7 segmentos 
TABELA_DISPLAY:
    DB 0C0H ; 0
    DB 0F9H ; 1
    DB 0A4H ; 2
    DB 0B0H ; 3
    DB 099H ; 4
    DB 092H ; 5
    DB 082H ; 6
    DB 0F8H ; 7
    DB 080H ; 8
    DB 090H ; 9

; Delays
DELAY_250MS:
    MOV R2, #20
D1: MOV R3, #255
D2: MOV R4, #255
D3: DJNZ R4, D3
    DJNZ R3, D2
    DJNZ R2, D1
    RET

DELAY_1S:
    MOV R2, #80
D4: MOV R3, #255
D5: MOV R4, #255
D6: DJNZ R4, D6
    DJNZ R3, D5
    DJNZ R2, D4
    RET

END
