# Analisador Léxico MicroPascal

## Descrição
Este projeto implementa um analisador léxico para a linguagem MicroPascal, conforme trabalho da disciplina Linguagens Formais, Autômatos e Compiladores.

## Como usar
1. Compile o analisador:
```bash
gcc -o analisador analisador.c
```
2. Execute:
```bash
./analisador
```
3. Os tokens serão salvos em `saida.lex` e a Tabela de Símbolos será exibida no terminal.

## Estrutura do Projeto
- `analisador.c` - código fonte do analisador léxico
- `teste*.pas` - programas MicroPascal corretos
- `erro*.pas` - programas com erros léxicos
- `saida*.lex` - tokens gerados
- `README.md` - este arquivo
- `relatorio.pdf` - relatório técnico com explicações e testes
