# 🎯 Guia Completo - JVM em C

## 📋 Índice
1. [Visão Geral](#visão-geral)
2. [Estrutura do Projeto](#estrutura-do-projeto)
3. [Compilação](#compilação)
4. [Uso](#uso)
5. [Arquitetura](#arquitetura)
6. [Componentes Principais](#componentes-principais)

---

## 🔍 Visão Geral

Este projeto implementa uma **Java Virtual Machine (JVM)** simplificada em C, capaz de:
- ✅ Ler e analisar arquivos `.class` (bytecode Java)
- ✅ Visualizar a estrutura interna dos bytecodes
- ✅ Executar instruções Java básicas
- ✅ Gerenciar memória (Stack e Heap)
- ✅ Exportar informações em formato JSON

**Objetivo:** Projeto acadêmico para compreender o funcionamento interno da JVM.

---

## 📁 Estrutura do Projeto

```
Java-Virtual-Machine-JVM-made_with_C/
├── include/              # Headers (.h) - Declarações de funções e tipos
│   ├── attributes.h      # Definições de atributos do .class
│   ├── classfile.h       # Estrutura do arquivo .class
│   ├── execute.h         # Motor de execução de bytecode
│   ├── heap_manager.h    # Gerenciamento de heap (objetos)
│   ├── jvm_types.h       # Tipos básicos da JVM
│   └── ...
├── src/                  # Código fonte (.c) - Implementações
│   ├── main.c            # Ponto de entrada do programa
│   ├── cli.c             # Interface de linha de comando
│   ├── classfile.c       # Parser do arquivo .class
│   ├── execute.c         # Executor de instruções
│   ├── heap_manager.c    # Implementação do heap
│   ├── stack.c           # Implementação da pilha de operandos
│   └── ...
├── tests/                # Testes e exemplos
│   ├── samples/          # Arquivos .class de exemplo
│   └── golden/           # Saídas esperadas (golden files)
├── tests_old/            # Código de teste antigo (mocks, protótipos)
├── makefile              # Automação da compilação
├── build.ps1             # Script de build para Windows
└── README.md             # Documentação principal
```

**Diretórios Principais:**
- **`include/`**: Cabeçalhos com definições de tipos e protótipos de funções
- **`src/`**: Implementações de todos os módulos da JVM
- **`tests/`**: Casos de teste para validação
- **`tests_old/`**: Código legado/experimental (não é parte do build principal)

---

## 🔨 Compilação

### Linux/WSL (Recomendado)

```bash
# Instalar dependências
sudo apt update
sudo apt install build-essential gcc make default-jdk

# Compilar o projeto
make clean
make

# Resultado: ./visualizador-bytecode
```

### Windows (PowerShell)

```powershell
# Usar o script de build
.\build.ps1

# OU compilar manualmente com MinGW/GCC instalado
make
```

**Flags de Compilação:**
- `-Wall -Wextra`: Avisos de código
- `-std=c99`: Padrão C99
- `-m32`: Compilar para 32 bits (compatibilidade JVM)
- `-g`: Informações de debug
- `-Iinclude`: Incluir headers do diretório include/

---

## 💻 Uso

### 1. Visualizar Bytecode (Modo Texto)

```bash
./visualizador-bytecode arquivo.class
```

**Saída:** Informações detalhadas sobre:
- Magic number
- Versão do Java
- Constant Pool
- Métodos e atributos
- Bytecode disassemblado

### 2. Exportar para JSON

```bash
./visualizador-bytecode -j arquivo.class > saida.json
```

### 3. Executar Bytecode (Interpretador)

```bash
./visualizador-bytecode -x arquivo.class
```

**Nota:** O interpretador executa o método `main()` se disponível.

### 4. Opções Disponíveis

```
-h, --help       Exibe ajuda
-j, --json       Formato de saída JSON
-x, --execute    Executa o bytecode
-v, --verbose    Modo verbose (debug)
```

---

## 🏗️ Arquitetura

### Fluxo de Execução

```
┌─────────────┐
│ arquivo.class│
└──────┬──────┘
       │
       ▼
┌─────────────────┐
│  classfile.c    │ ← Parser do .class
│  (io.c)         │
└──────┬──────────┘
       │
       ▼
┌─────────────────┐
│  attributes.c   │ ← Leitura de atributos
│  resolve.c      │
└──────┬──────────┘
       │
       ▼
┌─────────────────┐
│  execute.c      │ ← Motor de execução
│  (jvm.c)        │
└──────┬──────────┘
       │
       ├─────────────────┐
       │                 │
       ▼                 ▼
┌─────────────┐   ┌──────────────┐
│  stack.c    │   │ heap_manager.c│
│ (pilha)     │   │  (objetos)   │
└─────────────┘   └──────────────┘
```

---

## 🧩 Componentes Principais

### 1. **classfile.c / classfile.h**
- Lê e parseia o arquivo `.class`
- Carrega constant pool, métodos, atributos

### 2. **execute.c / execute.h**
- Motor principal de execução
- Implementa instruções JVM (iadd, iload, invokevirtual, etc.)
- Gerencia frames de execução

### 3. **stack.c / stack.h**
- Implementa pilha de operandos
- Operações: push, pop, peek
- Gerenciamento de variáveis locais

### 4. **heap_manager.c / heap_manager.h**
- Alocação de objetos (`new`, `newarray`)
- Gerenciamento de referências
- Simulação de heap da JVM

### 5. **attributes.c / attributes.h**
- Parser de atributos (.class)
- Code, LineNumberTable, StackMapTable, etc.

### 6. **disasm.c / disasm.h**
- Disassembler de bytecode
- Converte bytecode em formato legível

### 7. **cli.c / cli.h**
- Interface de linha de comando
- Processamento de argumentos

### 8. **jvm.c / jvm.h**
- Coordenação geral da JVM
- Inicialização e teardown

---

## 🧪 Testes

### Executar Testes de Integração

```bash
# Testar saída pretty (texto formatado)
make test-pretty

# Testar saída JSON
make test-json

# Atualizar golden files (se necessário)
make golden-update
```

**Arquivos de Teste:**
- `tests/samples/Example.class` - Arquivo de teste
- `tests/golden/` - Saídas esperadas

---

## 🔧 Troubleshooting

### Erro: "gcc não encontrado"
```bash
# Linux/WSL
sudo apt install gcc make

# Windows: Instalar MinGW ou usar WSL
```

### Erro: "Permission denied"
```bash
chmod +x visualizador-bytecode
```

### Erro de Compilação em 32 bits
```bash
# Instalar bibliotecas de 32 bits (Ubuntu)
sudo apt install gcc-multilib
```

---

## 📚 Referências

- [JVM Specification](https://docs.oracle.com/javase/specs/jvms/se8/html/)
- [Java Class File Format](https://docs.oracle.com/javase/specs/jvms/se8/html/jvms-4.html)
- [Bytecode Instructions](https://docs.oracle.com/javase/specs/jvms/se8/html/jvms-6.html)

---

## 👥 Contribuidores

Projeto desenvolvido para a disciplina de **Software Básico**.

**Estrutura unificada por:** GitHub Copilot (Dezembro 2025)

---

## 📝 Licença

Projeto acadêmico de código aberto. Consulte o arquivo `LICENSE` para mais detalhes.
