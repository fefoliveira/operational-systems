# Projeto C - Threads e Processos

## Estrutura do projeto

```
projeto/
├── Makefile
├── README.md
└── src/
    ├── programa.c
    ├── fork_example.c
    └── thread_example.c
```

## Como usar

### Compilar e executar um programa:

```bash
make programa
```

Executa: `clear && clang src/programa.c -o programa -pthread && ./programa`

### Limpar executáveis:

```bash
make clean
```

### Exemplo:

```bash
make fork_example     # Compila e roda src/fork_example.c
make thread_example   # Compila e roda src/thread_example.c
```

## Requisitos

- clang
- make

---

_O Makefile automaticamente detecta e compila qualquer arquivo .c na pasta src/._
