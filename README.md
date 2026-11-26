# 📦 Sistema de Controle de Estoque em C (CLI)

Sistema de gerenciamento de estoque via terminal desenvolvido em **Linguagem C**, com persistência de dados em arquivo texto (`estoque.txt`).

## 🚀 Funcionalidades
- **Cadastro de Produtos:** Registro com ID automático, nome, quantidade e preço unitário.
- **Relatório Financeiro:** Listagem formatada em tabela com cálculo de subtotal por item e valor total parado em estoque.
- **Persistência de Dados:** Salvamento e carregamento automático em arquivo `.txt` para manter os registros entre execuções.
- **Validação de Limite:** Controle de capacidade máxima do vetor de itens.

## 🛠️ Conceitos Aplicados
- Estruturas de dados heterogêneas (`struct`) e vetores
- Passagem de parâmetros por referência utilizando **Ponteiros** (`*` e `&`)
- Modularização de código com funções (`void` e retornos tipados)
- Manipulação e persistência de arquivos (`FILE *`, `fopen`, `fprintf`, `fscanf`)

## 📸 Demonstração no Terminal
![Demonstração do Sistema de Estoque](demo.jpeg)

## 💻 Como Compilar e Executar
```bash
gcc portifolio.c -o portifolio
./portifolio