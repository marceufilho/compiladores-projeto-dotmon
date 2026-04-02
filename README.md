# Scanner DotMon

Analisador lexico para a linguagem DotMon, escrito em C.

## O que faz

Le um arquivo `.dot`(Não enforçado ainda) com codigo DotMon e quebra o texto em **tokens** (palavras-chave, identificadores, numeros, strings, operadores, etc.), imprimindo cada token com sua linha e coluna.

## Compilar e rodar

```bash
gcc -o dotmon dotmon.c
./dotmon codigo-test-dotmon.txt
```

Saida esperada:
```
[1:1] KW_START        -> Start
[1:7] LBRACE          -> {
[2:5] TYPE_BABY       -> Baby
...
[12:3] KW_FINISH       -> Finish
[12:9] EOF             ->
```

## Testes

```bash
gcc -o test_scanner test_scanner.c
./test_scanner
```


## Estrutura

| Arquivo | Descricao |
|---------|-----------|
| `dotmon.c` | Scanner completo |
| `test_scanner.c` | Testes automatizados |
| `codigo-test-dotmon.txt` | Programa de teste em DotMon |
