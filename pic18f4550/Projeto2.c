// Projeto 2 - Cronômetro Digital com Timer e Interrupções

// Variáveis globais
unsigned short digito = 0;      // Dígito atual a ser exibido no display
unsigned short contador = 0;    // Conta os estouros do Timer0
unsigned short estourar = 248;  // Quantidade de estouros para gerar o tempo de 1s

// Função para exibir o dígito atual no display de 7 segmentos
void mostrar_display() {
    const unsigned char tabela_display[10] = {
        0b00111111, // 0
        0b00000110, // 1
        0b01011011, // 2
        0b01001111, // 3
        0b01100110, // 4
        0b01101101, // 5
        0b01111101, // 6
        0b00000111, // 7
        0b01111111, // 8
        0b01101111  // 9
    };

    PORTD = tabela_display[digito];      // Atualiza PORTD com o padrão do dígito atual
    digito = (digito + 1) % 10;           // Incrementa o dígito e volta para 0 após 9
}

// Rotina de interrupção
void interrupt() {
    // Interrupção do Timer0
    if (INTCON.TMR0IF) {
        TMR0L = 0;               // Reinicia o valor do Timer0
        INTCON.TMR0IF = 0;       // Limpa a flag de interrupção

        contador++;              // Incrementa o contador de estouros
        if (contador >= estourar) {
            contador = 0;        // Reinicia contador
            mostrar_display();   // Atualiza o display
        }
    }

    // Interrupção externa INT0 (RB0 pressionado)
    if (INTCON.INT0IF) {
        estourar = 248;          // Define base de tempo para ~1 segundo
        INTCON.INT0IF = 0;       // Limpa flag da interrupção INT0
    }

    // Interrupção externa INT1 (RB1 pressionado)
    if (INTCON3.INT1IF) {
        estourar = 62;           // Define base de tempo para ~0,25 segundo
        INTCON3.INT1IF = 0;      // Limpa flag da interrupção INT1
    }
}

// Função principal
void main() {
    // Configuração dos módulos analógicos e comparadores
    ADCON1 = 0x0F;    // Todas as portas como digitais
    CMCON = 0x07;     // Desativa os comparadores analógicos

    // Configuração das portas
    TRISB = 0xFF;     // Porta B como entrada (botões)
    TRISD = 0x00;     // Porta D como saída (display)
    PORTD = 0x00;     // Inicializa o display desligado

    // Configura bordas de descida para interrupções externas
    INTCON2.INTEDG0 = 0; // INT0 na borda de descida
    INTCON2.INTEDG1 = 0; // INT1 na borda de descida

    // Limpa e habilita interrupções externas
    INTCON.INT0IF = 0;
    INTCON3.INT1IF = 0;
    INTCON.INT0IE = 1;
    INTCON3.INT1IE = 1;

    // Configura Timer0
    T0CON = 0b11000100;
    TMR0L = 0;

    // Habilita interrupção do Timer0 e interrupções globais
    INTCON.TMR0IE = 1;
    INTCON.TMR0IF = 0;
    INTCON.GIE = 1;
    INTCON.PEIE = 1;

    // Loop principal vazio: toda a lógica é baseada em interrupção
    while (1) {
        // Não faz nada - espera interrupções
    }
}
