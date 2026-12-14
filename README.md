# Cronômetro Digital: PIC18F4550 (C) e 8051 (Assembly)

O mesmo cronômetro de 0 a 9 com display de 7 segmentos e duas velocidades, implementado em duas arquiteturas: **PIC18F4550 em C**, com timer e interrupções, e **8051 em Assembly**, com laços de atraso. Projeto da disciplina Aplicação de Microprocessadores (EESC-USP).

<!-- Coloque aqui um GIF ou foto do cronômetro funcionando no kit EasyPIC v7 ou no SimulIDE -->

## Funcionamento

- O display mostra 0 a 9 em loop.
- Um botão seleciona a base de tempo de cerca de 1 s e o outro a de cerca de 0,25 s.

## Versão PIC18F4550 (C)

Toda a lógica roda em interrupções; o `while(1)` do `main` fica vazio.

| Recurso | Configuração |
| --- | --- |
| Timer0 | modo 8 bits, prescaler 1:32 (`T0CON = 0b11000100`) |
| Base de tempo | 248 estouros do Timer0 ≈ 1 s; 62 estouros ≈ 0,25 s |
| INT0 (RB0) e INT1 (RB1) | botões, borda de descida, trocam a base de tempo |
| PORTD | segmentos do display (tabela de 10 padrões) |
| ADCON1 / CMCON | portas digitais, comparadores desligados |

Ferramentas: mikroC PRO for PIC, kit EasyPIC v7 e simulador SimulIDE.

## Versão 8051 (Assembly)

- `R0` guarda o dígito e `R1` o modo (rápido ou lento).
- Os botões SW0 e SW1 (P2.0 e P2.1) escolhem o modo; o display em P1 é atualizado por tabela de códigos de 7 segmentos (ânodo comum).
- Simulado no EdSim51.

## Comparação

| | PIC18F4550 | 8051 |
| --- | --- | --- |
| Arquitetura | Harvard, RISC | CISC |
| Linguagem | C | Assembly |
| Temporização | Timer0 + interrupção | laço de atraso |
| Leitura dos botões | interrupções externas | polling |

## Estrutura

```
pic18f4550/Projeto2.c                    código em C
pic18f4550/Projeto2.simu                 circuito no SimulIDE
8051/Projeto_Timer.asm                   código em Assembly
docs/Relatorio_Projeto1_8051.pdf         relatório da versão 8051
docs/Relatorio_Projeto2_PIC18F4550.pdf   relatório da versão PIC
```

## Autores

A versão 8051 foi feita individualmente. A versão PIC18F4550 foi feita em grupo com Gabriel Breda Coelho e Gustavo Breda Coelho.

Gustavo Franzin Campanha, Engenharia Elétrica (ênfase em Eletrônica), EESC-USP
[LinkedIn](https://linkedin.com/in/gustavofcampanha)
