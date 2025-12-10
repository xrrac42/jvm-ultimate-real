# 🗺️ Mapa de Componentes da JVM em C

Este documento mapeia TODOS os componentes do projeto e explica como eles se conectam.

---

## 📦 Módulos Principais

### 1️⃣ **Parser de Arquivos .class**

**Arquivos:**
- `include/classfile.h` + `src/classfile.c`
- `include/io.h` + `src/io.c`
- `include/attributes.h` + `src/attributes.c`

**Função:**
- Lê o arquivo `.class` binário
- Parseia magic number, versão, constant pool
- Extrai métodos, campos, atributos

**Fluxo:**
```
io.c → lê bytes do arquivo
  ↓
classfile.c → parseia estrutura .class
  ↓
attributes.c → processa atributos (Code, LineNumberTable, etc.)
```

---

### 2️⃣ **Motor de Execução (Interpretador)**

**Arquivos:**
- `include/execute.h` + `src/execute.c`
- `include/jvm.h` + `src/jvm.c`
- `include/exec_flow.h` (controle de fluxo)

**Função:**
- Executa bytecode Java instrução por instrução
- Implementa opcodes: iadd, iload, istore, invokevirtual, etc.
- Gerencia o fluxo de execução (loops, ifs, calls)

**Instruções Implementadas:**
```c
// Aritméticas
iadd, isub, imul, idiv, irem
ladd, lsub, lmul, ldiv, lrem
fadd, fsub, fmul, fdiv, frem
dadd, dsub, dmul, ddiv, drem

// Carregamento/Armazenamento
iload, istore, lload, lstore
fload, fstore, dload, dstore
aload, astore

// Controle de Fluxo
if_icmpeq, if_icmpne, if_icmplt, if_icmpge
ifeq, ifne, iflt, ifge
goto

// Invocações
invokevirtual, invokestatic, invokespecial
invokeinterface, invokedynamic

// Objetos/Arrays
new, newarray, anewarray
getfield, putfield
getstatic, putstatic
arraylength

// Stack
pop, pop2, dup, dup_x1, dup_x2, swap

// Retornos
ireturn, lreturn, freturn, dreturn, areturn, return
```

---

### 3️⃣ **Gerenciamento de Memória - Stack**

**Arquivos:**
- `src/stack.c` + `include/jvm_types.h`

**Função:**
- Implementa pilha de operandos (Operand Stack)
- Gerencia variáveis locais de cada frame
- Stack de frames de métodos (call stack)

**Estruturas:**
```c
typedef struct {
    StackValue *operands;     // Pilha de operandos
    int top;                  // Topo da pilha
    StackValue *locals;       // Variáveis locais
    int max_stack;            // Tamanho máximo
} StackFrame;
```

---

### 4️⃣ **Gerenciamento de Memória - Heap**

**Arquivos:**
- `include/heap_manager.h` + `src/heap_manager.c`

**Função:**
- Aloca objetos (`new`)
- Aloca arrays (`newarray`, `anewarray`)
- Gerencia referências de objetos
- Simula garbage collection (simplificado)

**Operações:**
```c
ObjectRef jvm_heap_new_object(ClassFile *class, size_t field_count);
ObjectRef jvm_heap_new_array(u1 type, u4 length);
void jvm_heap_put_field(ObjectRef obj, u2 index, StackValue value);
StackValue jvm_heap_get_field(ObjectRef obj, u2 index);
```

---

### 5️⃣ **Resolução de Referências**

**Arquivos:**
- `include/resolve.h` + `src/resolve.c`

**Função:**
- Resolve referências simbólicas do constant pool
- Converte índices em ponteiros/valores reais
- Suporta: classes, métodos, campos, strings

**Exemplo:**
```
Constant Pool[10] = MethodRef → "println"
  ↓ resolve
MethodInfo* → ponteiro para método real
```

---

### 6️⃣ **Disassembler (Visualizador)**

**Arquivos:**
- `include/disasm.h` + `src/disasm.c`
- `include/print.h` + `src/print.c`

**Função:**
- Converte bytecode em formato legível
- Imprime estrutura do .class (constant pool, métodos)
- Gera saída formatada (texto ou JSON)

**Exemplo de Saída:**
```
0: iconst_1         // Push 1 na stack
1: istore_0         // Armazena em local[0]
2: iload_0          // Carrega local[0]
3: ireturn          // Retorna inteiro
```

---

### 7️⃣ **Interface de Linha de Comando**

**Arquivos:**
- `include/cli.h` + `src/cli.c`
- `src/main.c`

**Função:**
- Processa argumentos da linha de comando
- Define modo de operação (visualizar, executar, JSON)
- Ponto de entrada do programa

**Opções:**
```
-h, --help       Ajuda
-j, --json       Saída JSON
-x, --execute    Executar bytecode
-v, --verbose    Modo detalhado
```

---

### 8️⃣ **Suporte JSON**

**Arquivos:**
- `include/json.h` + `src/json.c`

**Função:**
- Exporta estrutura do .class para JSON
- Útil para análise programática

**Exemplo:**
```json
{
  "magic": "CAFEBABE",
  "version": {
    "minor": 0,
    "major": 52
  },
  "constant_pool": [...],
  "methods": [...]
}
```

---

### 9️⃣ **Utilitários e Base**

**Arquivos:**
- `include/base.h` - Tipos básicos da JVM (u1, u2, u4, etc.)
- `include/jvm_types.h` - Tipos de dados JVM (StackValue, ObjectRef)
- `src/parse_code.c` - Parser de bytecode específico

**Tipos Básicos:**
```c
typedef uint8_t  u1;  // 1 byte
typedef uint16_t u2;  // 2 bytes
typedef uint32_t u4;  // 4 bytes
typedef uint64_t u8;  // 8 bytes
```

---

## 🔗 Diagrama de Dependências

```
main.c
  │
  ├─→ cli.c (processa args)
  │
  ├─→ classfile.c (carrega .class)
  │    ├─→ io.c (lê arquivo)
  │    ├─→ attributes.c (parseia atributos)
  │    └─→ resolve.c (resolve referências)
  │
  ├─→ disasm.c (disassembly)
  │    └─→ print.c (saída formatada)
  │
  └─→ jvm.c (execução)
       ├─→ execute.c (interpreta bytecode)
       ├─→ stack.c (pilha de operandos)
       └─→ heap_manager.c (heap de objetos)
```

---

## 📊 Estatísticas do Código

### Arquivos de Implementação (src/)
1. `main.c` - Entrada do programa
2. `cli.c` - Interface CLI
3. `io.c` - I/O de arquivos
4. `classfile.c` - Parser .class
5. `attributes.c` - Parser atributos
6. `parse_code.c` - Parser bytecode
7. `resolve.c` - Resolução de referências
8. `disasm.c` - Disassembler
9. `print.c` - Formatação de saída
10. `json.c` - Exportação JSON
11. `jvm.c` - Coordenação JVM
12. `stack.c` - Pilha de operandos
13. `heap_manager.c` - Gerenciamento heap
14. `execute.c` - Motor de execução

**Total: 14 módulos principais**

### Headers (include/)
Cada `.c` tem seu respectivo `.h` correspondente.

---

## 🚀 Como os Componentes Trabalham Juntos

### Exemplo: Executar `java Example`

1. **main.c** recebe comando: `./visualizador-bytecode -x Example.class`
2. **cli.c** parseia argumentos → modo = EXECUTE
3. **io.c** + **classfile.c** lêem e parseiam `Example.class`
4. **attributes.c** extrai o bytecode do método `main()`
5. **resolve.c** resolve referências (strings, métodos)
6. **jvm.c** inicializa VM (stack + heap)
7. **execute.c** executa bytecode:
   - Usa **stack.c** para operações de pilha
   - Usa **heap_manager.c** para criar objetos
8. **print.c** exibe saída (se houver `System.out.println`)

---

## 🧪 Arquivos de Teste (tests_old/)

**Conteúdo:**
- `test_*.c` - Testes unitários antigos
- `*_mock.c` - Mocks para testes isolados
- Código experimental/protótipos

**Nota:** Esses arquivos NÃO fazem parte do build principal. São mantidos para referência histórica.

---

## 📝 Notas Importantes

1. **Separação clara:**
   - `include/` = Interfaces (headers)
   - `src/` = Implementações
   - `tests/` = Testes de integração
   - `tests_old/` = Código legado

2. **Build:**
   - O `makefile` compila APENAS os arquivos em `src/`
   - Headers em `include/` são incluídos via `-Iinclude`

3. **Nomenclatura:**
   - Todos os headers públicos estão em `include/`
   - Nenhum header deve ficar em `src/`

---

## ✅ Checklist de Organização

- [x] Código fonte consolidado em `src/`
- [x] Headers públicos em `include/`
- [x] Testes em `tests/`
- [x] Código legado isolado em `tests_old/`
- [x] Makefile atualizado e funcional
- [x] Documentação clara (README + este arquivo)
- [x] Sem duplicação de código
- [x] Estrutura consistente

---

**Última atualização:** Dezembro 2025  
**Status:** ✅ Projeto unificado e organizado
