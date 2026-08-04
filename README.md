# Sistemas Operacionais

Este repositório reúne exemplos e exercícios desenvolvidos durante a disciplina de **Sistemas Operacionais**. Todos os códigos estão relacionados aos assuntos estudados na disciplina e servem como material prático para explorar criação de processos, programação concorrente com threads e mecanismos de sincronização.

## Conteúdos

- **Processos:** criação de processos com `fork()`, relação entre processos pai e filho e busca paralela com múltiplos processos.
- **Threads:** criação e espera de threads POSIX (`pthreads`) e busca paralela com múltiplas threads.
- **Sincronização:** proteção de regiões críticas, mutexes, semáforos e o problema do produtor-consumidor.

## Estrutura do projeto

```text
.
├── src/
│   ├── processos/
│   │   ├── fork.c
│   │   ├── fork-2.c
│   │   └── prog-concorrente-ex-fork.c
│   ├── threads/
│   │   ├── thread.c
│   │   ├── thread-2.c
│   │   └── prog-concorrente-ex-threads.c
│   └── sincronizacao/
│       ├── mecanismos-de-sinc.c
│       ├── mutex-1.c
│       ├── mutex-2.c
│       ├── mutex-2.1.c
│       └── semaforo.c
├── build/                # Executáveis .out gerados localmente
├── Makefile              # Automação da compilação e execução
└── README.md
```

A pasta `build/` é criada automaticamente durante a compilação e não é versionada.

## Requisitos

- Sistema operacional compatível com POSIX, como Linux;
- `clang`;
- `make`;
- biblioteca POSIX Threads (`pthread`).

## Como usar

Para compilar todos os programas:

```bash
make
```

Para listar os programas disponíveis:

```bash
make list
```

Para compilar e executar apenas um programa, informe o caminho exibido por `make list`. Por exemplo:

```bash
make run PROGRAM=processos/fork
make run PROGRAM=threads/thread
make run PROGRAM=sincronizacao/mutex-1
```

Os executáveis são armazenados em `build/`, mantendo a mesma divisão por módulos e usando a extensão `.out`.

Para remover todos os arquivos gerados pela compilação:

```bash
make clean
```

## Observação

Os programas têm finalidade acadêmica. Alguns exemplos demonstram concorrência e, por isso, a ordem das mensagens pode variar entre execuções. O exemplo `processos/fork-2` também cria muitos processos simultaneamente e deve ser executado com cautela.
