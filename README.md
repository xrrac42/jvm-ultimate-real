# ☕ Java Virtual Machine (JVM) em C

**Implementação de uma JVM simplificada em C** - Visualizador de bytecode + Interpretador funcional

[![C99](https://img.shields.io/badge/C-C99-blue.svg)](https://en.wikipedia.org/wiki/C99)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)
[![Tests](https://img.shields.io/badge/tests-15%2F15%20passing-brightgreen.svg)](tests/samples/)

---

## 🎯 O que é este projeto?

Uma implementação educacional da Java Virtual Machine que:
- ✅ **Lê e parseia** arquivos `.class` (bytecode Java)
- ✅ **Visualiza** a estrutura interna (constant pool, métodos, atributos)
- ✅ **Interpreta e executa** bytecode Java (~180 opcodes implementados)
- ✅ **Gerencia memória** (stack de operandos + heap de objetos)
- ✅ **Suporta** int, long, float, double, arrays, objetos, interfaces

**📊 Status:** 15/15 testes passando (100%) ✨

---

## 🚀 Início Rápido

### **Windows (PowerShell)**

```powershell
# 1. Instalar MinGW-w64 (GCC para Windows)
# Download: https://winlibs.com/ ou https://www.mingw-w64.org/

# 2. Compilar
.\build.bat

# 3. Executar
.\jvm.exe -run tests/samples/Example.class
```

### **Linux/Ubuntu**

```bash
# 1. Instalar dependências
sudo apt update
sudo apt install build-essential gcc make

# 2. Compilar
make clean && make

# 3. Executar
./jvm -run tests/samples/Example.class
```

---

## 📖 Modos de Uso

### **1. 🔍 Modo Visualização (Pretty Print)**
Exibe a estrutura interna do arquivo `.class` sem executar.

```bash
# Windows
.\jvm.exe tests/samples/Example.class

# Linux
./jvm tests/samples/Example.class
```

**Saída:** Mostra magic number, versão, constant pool, métodos, campos, bytecode disassembly.

**Use para:** Classes sem método `main` (Carta.class, Jogador.class, Somar.class, etc.)

---

### **2. ▶️ Modo Execução**
Executa o método `main` do arquivo `.class`.

```bash
# Windows
.\jvm.exe -run tests/samples/fatorial.class

# Linux
./jvm -run tests/samples/fatorial.class
```

**Flags disponíveis:**
- **`-run`** - Executa normalmente
- **`-debug`** - Executa com logs detalhados (mostra cada opcode executado)

**Exemplo com debug:**
```bash
.\jvm.exe -debug tests/samples/fibonacci.class
```

---

### **3. 📊 Modo JSON**
Exporta informações em formato JSON.

```bash
# Windows
.\jvm.exe -json tests/samples/Example.class > output.json

# Linux
./jvm -json tests/samples/Example.class > output.json
```

---

## 🧪 Testes Disponíveis

### ✅ **Testes que Executam (têm método main)**

| Arquivo | Descrição | Como rodar |
|---------|-----------|------------|
| `Example.class` | Operações básicas | `.\jvm.exe -run tests/samples/Example.class` |
| `fatorial.class` | Cálculo fatorial recursivo | `.\jvm.exe -run tests/samples/fatorial.class` |
| `fibonacci.class` | Sequência Fibonacci | `.\jvm.exe -run tests/samples/fibonacci.class` |
| `FibonacciRec.class` | Fibonacci recursivo | `.\jvm.exe -run tests/samples/FibonacciRec.class` |
| `lookupswitch.class` | Switch esparso | `.\jvm.exe -run tests/samples/lookupswitch.class` |
| `tableswitch.class` | Switch denso | `.\jvm.exe -run tests/samples/tableswitch.class` |
| `TestInterpreter.class` | Teste geral | `.\jvm.exe -run tests/samples/TestInterpreter.class` |
| `double_cast.class` | Conversões de tipos | `.\jvm.exe -run tests/samples/double_cast.class` |
| `double_logico.class` | Operadores lógicos | `.\jvm.exe -run tests/samples/double_logico.class` |
| `double_aritmetica.class` | Aritmética double | `.\jvm.exe -run tests/samples/double_aritmetica.class` |
| `method_test.class` | Chamadas de métodos | `.\jvm.exe -run tests/samples/method_test.class` |
| `multi.class` | Arrays multidimensionais | `.\jvm.exe -run tests/samples/multi.class` |
| `interface_test.class` | Implementação de interfaces | `.\jvm.exe -run tests/samples/interface_test.class` |
| `vetor2.class` | Operações com arrays | `.\jvm.exe -run tests/samples/vetor2.class` |
| `vetor_8.class` | Arrays de floats | `.\jvm.exe -run tests/samples/vetor_8.class` |

### 👁️ **Arquivos para Visualização Apenas (sem main)**

| Arquivo | Descrição | Como ver |
|---------|-----------|----------|
| `Carta.class` | Classe auxiliar | `.\jvm.exe tests/samples/Carta.class` |
| `Jogador.class` | Classe auxiliar | `.\jvm.exe tests/samples/Jogador.class` |
| `Somar.class` | Interface | `.\jvm.exe tests/samples/Somar.class` |
| `soma_certo.class` | Implementação | `.\jvm.exe tests/samples/soma_certo.class` |
| `soma_errado.class` | Implementação | `.\jvm.exe tests/samples/soma_errado.class` |

---

## 📋 Executar Todos os Testes

### Windows (PowerShell)
```powershell
Get-ChildItem tests/samples/*.class | Where-Object { 
    $_.Name -match "Example|fatorial|fibonacci|switch|Test|double|method|multi|interface|vetor" 
} | ForEach-Object { 
    Write-Host "`n=== $($_.Name) ===" -ForegroundColor Cyan
    .\jvm.exe -run $_.FullName 
}
```

### Linux (Bash)
```bash
for file in tests/samples/{Example,fatorial,fibonacci,FibonacciRec,*switch,Test*,double_*,method_*,multi,interface_*,vetor*}.class; do
    echo -e "\n=== $(basename $file) ==="
    ./jvm -run "$file"
done
```

---

## 🏗️ Estrutura do Código

```
├── include/              # Headers (.h)
│   ├── classfile.h      # Parser de .class
│   ├── execute.h        # Interpretador
│   ├── heap_manager.h   # Gerenciamento de heap
│   └── ...
├── src/                 # Implementação (.c)
│   ├── classfile.c      # Leitura/parse do .class
│   ├── execute.c        # Interpretador de bytecode (~180 opcodes)
│   ├── heap_manager.c   # Alocação de objetos/arrays
│   ├── print.c          # Pretty print
│   ├── json.c           # Exportação JSON
│   └── main.c           # Entry point
├── tests/samples/       # Arquivos .class para teste
├── build.bat            # Script de build (Windows)
└── makefile             # Build (Linux)
```

---

## 🔧 Opcodes Implementados

**Total: ~180 opcodes** incluindo:

### Pilha
`ICONST`, `LCONST`, `FCONST`, `DCONST`, `BIPUSH`, `SIPUSH`, `LDC`, `LDC_W`, `LDC2_W`, `ACONST_NULL`, `DUP`, `DUP2`, `POP`, `SWAP`

### Variáveis Locais
`ILOAD`, `LLOAD`, `FLOAD`, `DLOAD`, `ALOAD`, `ISTORE`, `LSTORE`, `FSTORE`, `DSTORE`, `ASTORE`, `IINC`

### Aritmética
`IADD`, `LADD`, `FADD`, `DADD`, `ISUB`, `LSUB`, `FSUB`, `DSUB`, `IMUL`, `LMUL`, `FMUL`, `DMUL`, `IDIV`, `LDIV`, `FDIV`, `DDIV`, `IREM`, `LREM`, `FREM`, `DREM`, `INEG`, `LNEG`, `FNEG`, `DNEG`

### Conversões
`I2L`, `I2F`, `I2D`, `I2B`, `I2C`, `I2S`, `L2I`, `L2F`, `L2D`, `F2I`, `F2L`, `F2D`, `D2I`, `D2L`, `D2F`

### Comparações
`LCMP`, `FCMPL`, `FCMPG`, `DCMPL`, `DCMPG`, `IFEQ`, `IFNE`, `IFLT`, `IFGE`, `IFGT`, `IFLE`, `IF_ICMPEQ`, `IF_ICMPNE`, `IF_ICMPLT`, `IF_ICMPGE`, `IF_ICMPGT`, `IF_ICMPLE`

### Controle de Fluxo
`GOTO`, `GOTO_W`, `TABLESWITCH`, `LOOKUPSWITCH`, `IRETURN`, `LRETURN`, `FRETURN`, `DRETURN`, `ARETURN`, `RETURN`

### Arrays
`NEWARRAY`, `ANEWARRAY`, `MULTIANEWARRAY`, `IALOAD`, `LALOAD`, `FALOAD`, `DALOAD`, `AALOAD`, `BALOAD`, `CALOAD`, `SALOAD`, `IASTORE`, `LASTORE`, `FASTORE`, `DASTORE`, `AASTORE`, `BASTORE`, `CASTORE`, `SASTORE`, `ARRAYLENGTH`

### Objetos
`NEW`, `GETSTATIC`, `PUTSTATIC`, `GETFIELD`, `PUTFIELD`

### Métodos
`INVOKEVIRTUAL`, `INVOKESPECIAL`, `INVOKESTATIC`, `INVOKEINTERFACE`

---

## 🐛 Troubleshooting

### Windows: `gcc: command not found`
Instale MinGW-w64 ou use WSL (Windows Subsystem for Linux).

### Linux: `undefined reference to ...`
```bash
make clean && make
```

### Teste falha
```bash
# Ver saída detalhada
.\jvm.exe -debug tests/samples/Example.class

# Comparar com esperado
diff output.txt tests/golden/Example.pretty.golden
```

---

## 📚 Documentação Adicional

Para mais detalhes, consulte os arquivos na pasta `notes/`:
- `GUIA_USO.md` - Guia detalhado de uso
- `GUIA_RAPIDO.md` - Referência rápida
- `RELATORIO_INTEGRACAO.md` - Detalhes da integração interpretador/visualizador

---


---

## 📄 Licença

MIT License - veja [LICENSE](LICENSE) para detalhes.

---

## ✨ Créditos

Desenvolvido como projeto de **Software Básico** - Implementação completa de JVM em C99.

**Status do Projeto:** ✅ Funcional - 15/15 testes passando (100%)

---

**🚀 Pronto para começar?** Execute `.\build.bat` (Windows) ou `make` (Linux) e teste com `.\jvm.exe -run tests/samples/fibonacci.class`!

---

## 🏗️ Arquitetura Simplificada

```
Arquivo .class
     ↓
┌─────────────────┐
│  Parser         │ ← classfile.c
│  (.class)       │
└────────┬────────┘
         │
    ┌────┴────┐
    │         │
    ▼         ▼
┌────────┐ ┌──────────────┐
│ Print  │ │ Interpretador│ ← execute.c
└────────┘ └──────┬───────┘
                  │
          ┌───────┴────────┐
          │                │
          ▼                ▼
    ┌─────────┐      ┌─────────┐
    │ Stack   │      │  Heap   │
    └─────────┘      └─────────┘
```

**Fluxo:**
1. **Parser** lê o `.class` e monta estruturas em memória
2. **Modo Visualização**: Imprime estrutura (constant pool, métodos, etc.)
3. **Modo Execução**: Interpretador executa bytecode usando Stack + Heap

---

## 💻 Para Desenvolvedores

### Adicionar novo opcode

Edite `src/execute.c`:

```c
// 1. Criar handler
static int handle_meu_opcode(Frame *frame, const CliOptions *options) {
    // Sua lógica aqui
    frame->pc += 1;  // Avançar PC
    return 0;
}

// 2. Registrar no dispatch table (função init_dispatch_table)
opcode_handlers[0xXX] = handle_meu_opcode;
```

### Debugar execução

```bash
# Modo debug mostra cada opcode executado
.\jvm.exe -debug tests/samples/Example.class

# Saída:
# [DEBUG] [PC=0] Opcode: 0x03 | Stack depth: 0
# [DEBUG] ICONST_0
# [DEBUG] [PC=1] Opcode: 0x3C | Stack depth: 1
# [DEBUG] ISTORE_1
# ...
```

---

## 📞 Suporte

**Problemas comuns:**

| Problema | Solução |
|----------|---------|
| `gcc: command not found` | Instale MinGW (Windows) ou `build-essential` (Linux) |
| `undefined reference` | Execute `make clean && make` |
| `Método 'main' não encontrado` | Use modo visualização (sem `-run`) |
| Loop infinito | Arquivo precisa de múltiplas classes (ex: Belote.class) |

---

## 📜 Licença

MIT License - Projeto acadêmico de Software Básico

---

**Desenvolvido com ☕ em C99** | 15/15 testes passando ✅
4. Teste com arquivo .class correspondente

**Exemplo:**
```c
case 0x60: // iadd
    b = stack_pop(&frame->operand_stack);
    a = stack_pop(&frame->operand_stack);
    stack_push(&frame->operand_stack, a + b);
    break;
```

---

## 📚 Documentação

| Arquivo | Conteúdo |
|---------|----------|
| **README.md** (este) | Visão geral e início rápido |
| **GUIA_COMPLETO.md** | Tutorial detalhado de uso |
| **MAPA_COMPONENTES.md** | Arquitetura e componentes |
| **notes/** | Documentos de desenvolvimento |

---

## 🐛 Troubleshooting

### "gcc: command not found"
```bash
# Linux/WSL
sudo apt install gcc make

# Windows: Instalar MinGW ou usar WSL
```

### Erro ao compilar em 32 bits
```bash
# Ubuntu/Debian
sudo apt install gcc-multilib
```

### "Permission denied" ao executar
```bash
chmod +x visualizador-bytecode
```

---

## 🤝 Contribuindo

Este é um projeto acadêmico, mas contribuições são bem-vindas!

1. Fork o projeto
2. Crie sua branch (`git checkout -b feature/nova-funcionalidade`)
3. Commit suas mudanças (`git commit -am 'Adiciona nova funcionalidade'`)
4. Push para a branch (`git push origin feature/nova-funcionalidade`)
5. Abra um Pull Request

---

## 📖 Referências

- [JVM Specification (SE 8)](https://docs.oracle.com/javase/specs/jvms/se8/html/)
- [Class File Format](https://docs.oracle.com/javase/specs/jvms/se8/html/jvms-4.html)
- [Bytecode Instructions](https://docs.oracle.com/javase/specs/jvms/se8/html/jvms-6.html)

---

## 👥 Autores

Projeto desenvolvido para a disciplina de **Software Básico**.

**Organização e unificação:** Dezembro 2025

---

## 📄 Licença

Este projeto é de código aberto. Consulte o arquivo [LICENSE](LICENSE) para detalhes.

---

## ⭐ Status do Projeto

✅ **Estrutura unificada e organizada**
- Código fonte consolidado
- Headers centralizados em `include/`
- Documentação completa
- Build funcional (Linux/Windows)
- Testes de integração

**Próximos passos sugeridos:**
- [ ] Implementar mais instruções JVM
- [ ] Melhorar garbage collection
- [ ] Suporte a exceções
- [ ] Profiler de performance
# Compila e cria o executável 'test_stack'
gcc -c -std=c99 -Wall -Wextra -Iinclude src/stack.c -o src/stack.o
gcc -std=c99 -Iinclude -o test_stack src/test_stack.c src/stack.c src/jvm.c src/classfile.c src/attributes.c src/io.c

# Executa os testes
./test_stack
```

### Parte 2: Teste de Empilhamento (Stack Flow)

Testa operações básicas de manipulação de pilha (assumindo que o binário `teststacks` já existe):

```bash
./teststacks
```

### Parte 3: Teste de Fluxo de Execução

Testa o fluxo de execução principal e as interações com o gerenciador de memória:

```bash
gcc -g test_pessoa3.c exec_flow.c memory_manager_mock.c class_manager_mock.c -o test_flow
./test_flow
```

### Parte 4: Teste de Gerenciamento de Heap

Testa a implementação do gerenciador de memória (Heap), que simula a alocação de objetos:

```bash
gcc -g test_pessoa4.c heap_manager.c class_loader_mock.c -o test_heap_manager
./test_heap_manager
```
