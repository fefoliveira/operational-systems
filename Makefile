# Regra padrão para compilar e executar qualquer programa .c
%: src/%.c
	clear && clang $< -o $@ && ./$@

.PHONY: clean

clean:
	rm -f $(shell find . -maxdepth 1 -type f -executable -not -name "Makefile")