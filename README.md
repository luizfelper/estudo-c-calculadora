# estudo-c-calculadora

Calculadora simples de linha de comando escrita em C, criada para estudos:
compilação com `gcc`, `Makefile`, tratamento de argumentos e publicação de
release no GitHub com o binário compilado.

## Uso

```bash
./calculadora <numero1> <operador> <numero2>
./calculadora --help
./calculadora --version
```

Operadores suportados: `+`, `-`, `*`, `/`, `%` (resto da divisão) e
`^` (potência).

Exemplos:

```bash
$ ./calculadora 2 + 3
5
$ ./calculadora 10 / 4
2.5
$ ./calculadora 2 '^' 10
1024
```

> No shell, `*` e `^` podem precisar de aspas: `./calculadora 6 '*' 7`.

Erros (divisão por zero, número ou operador inválido) são reportados no
`stderr` com código de saída diferente de zero.

## Compilar

Requer `gcc` e `make`:

```bash
make          # gera o binário ./calculadora
make test     # compila e roda os testes em tests/test.sh
make clean    # remove o binário
```

Compilação manual equivalente:

```bash
gcc -Wall -Wextra -std=c11 -O2 -o calculadora src/main.c -lm
```

## Baixar o binário pronto

Na página de **Releases** deste repositório há binários compilados para
Windows 10 (x64) e Linux x86_64.

### Windows 10

Baixe `calculadora-windows-x64.exe` da release mais recente. Não precisa
instalar nada (é um executável único, sem DLLs extras). Como é um programa
de linha de comando, rode pelo Prompt de Comando ou PowerShell:

1. Abra a pasta onde baixou o arquivo.
2. Clique na barra de endereço, digite `cmd` e pressione Enter
   (ou abra o Prompt de Comando e use `cd` até a pasta).
3. Execute:

```bat
calculadora-windows-x64.exe 2 + 3
calculadora-windows-x64.exe 10 / 4
calculadora-windows-x64.exe --help
```

> Se o Windows SmartScreen avisar que o programa é desconhecido (ele não
> tem assinatura digital), clique em **Mais informações → Executar assim
> mesmo**.

Para compilar no Windows você mesmo, com MinGW-w64 instalado:

```bat
gcc -Wall -Wextra -std=c11 -O2 -static -o calculadora.exe src\main.c -lm
```

### Linux

Baixe `calculadora-linux-x86_64`, dê permissão de execução e rode:

```bash
chmod +x calculadora-linux-x86_64
./calculadora-linux-x86_64 2 + 3
```

## Estrutura

```
.
├── src/main.c       # código-fonte
├── tests/test.sh    # testes de exemplo
├── Makefile
└── README.md
```

## Licença

MIT — veja [LICENSE](LICENSE).
