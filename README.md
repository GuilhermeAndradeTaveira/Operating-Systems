# Operating Systems

## Motivação

Este repositório contém projetos desenvolvidos ao longo dos meus estudos sobre sistemas operacionais e seu funcionamento. O material utilizado em grande parte dos meus estudos é o **Operating Systems: Three Easy Pieces**, escrito por Remzi Arpaci-Dusseau e Andrea Arpaci-Dusseau.

## Projetos

### Multi-Level Feedback Queue (MLFQ)

Este algoritmo é um escalonador (scheduler) que surge para resolver o desequilíbrio entre **responsividade** e **eficiência** na execução de processos em sistemas operacionais. Sua lógica consiste na utilização de filas de prioridade para organizar os processos. Existem algumas regras importantes desse escalonador:

1. **Priority(A) > Priority(B) → A roda** (fila superior tem prioridade)
2. **Priority(A) == Priority(B) → Round Robin** (alternância justa)
3. **Processo novo → entra na fila de maior prioridade** (Q0)
4. **Esgotou allotment → desce de fila** (penaliza CPU-bound)
5. **Priority boost periódico → todos voltam pra Q0** (previne starvation)

Esse escalonador foi responsável por influenciar a criação de diversos outros, dada sua forma inovadora de gerenciar os jobs no sistema.

## Funcionalidades

### Multi-Level Feedback Queue (MLFQ)

- **3 níveis de filas** com prioridades diferentes
- **Quantum configurável** por fila (time slices variáveis)
- **Allotment-based demotion** (Regra 4: desce de fila ao esgotar tempo total)
- **Priority boost** periódico (Regra 5: previne starvation)
- **Round Robin** dentro de cada fila (Regra 2)
- **Trace detalhado** de execução

## Como Utilizar

### Multi-Level Feedback Queue (MLFQ)

1. Defina os processos na `main()` no array `processes`
2. Defina em quantos ticks terá o boost e o número de processos (limite padrão é 10)
3. Compile com: `gcc -Wall MLFQ.c -o <nome-que-escolher>`
4. Execute: `./<nome-que-escolher>`

## Referências

- **Operating Systems: Three Easy Pieces** - Remzi Arpaci-Dusseau e Andrea Arpaci-Dusseau
  - [Versão online gratuita](https://pages.cs.wisc.edu/~remzi/OSTEP/)
