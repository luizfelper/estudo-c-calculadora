#!/usr/bin/env bash
# Testes simples da calculadora: compara a saída com o esperado.
set -u
BIN="${1:-./calculadora}"
falhas=0

verificar() {
    local esperado="$1"; shift
    local obtido
    obtido="$("$BIN" "$@" 2>/dev/null)"
    if [ "$obtido" = "$esperado" ]; then
        echo "ok   - calculadora $* = $esperado"
    else
        echo "FALHA - calculadora $*: esperado '$esperado', obtido '$obtido'"
        falhas=$((falhas + 1))
    fi
}

verificar_erro() {
    if "$BIN" "$@" >/dev/null 2>&1; then
        echo "FALHA - calculadora $*: deveria dar erro"
        falhas=$((falhas + 1))
    else
        echo "ok   - calculadora $* (erro esperado)"
    fi
}

verificar 5    2 + 3
verificar 7    10 - 3
verificar 42   6 '*' 7
verificar 2.5  10 / 4
verificar 1    10 % 3
verificar 1024 2 '^' 10
verificar -5   0 - 5
verificar "calculadora 1.0.0" --version

verificar_erro 1 / 0
verificar_erro 1 '?' 2
verificar_erro abc + 2
verificar_erro 1 +

if [ "$falhas" -eq 0 ]; then
    echo "Todos os testes passaram."
else
    echo "$falhas teste(s) falharam."
    exit 1
fi
