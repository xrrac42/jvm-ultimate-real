# 📚 Índice de Documentação - JVM em C

**Bem-vindo ao projeto JVM em C!** Use este índice para navegar pela documentação.

---

## 🚀 Começar Agora

### 1️⃣ **Primeira Vez Aqui?**
👉 Leia: **[README.md](README.md)**
- Visão geral do projeto
- Como compilar
- Uso básico
- Exemplos rápidos

### 2️⃣ **Usuário Windows?**
👉 Leia: **[WINDOWS.md](WINDOWS.md)**
- Como instalar GCC no Windows
- Compilar com PowerShell
- Troubleshooting específico do Windows
- Uso do WSL

---

## 📖 Documentação Detalhada

### 🎓 **Tutorial Completo**
👉 Arquivo: **[GUIA_COMPLETO.md](GUIA_COMPLETO.md)**
- Estrutura completa do projeto
- Todos os comandos explicados
- Troubleshooting extenso
- Componentes principais
- Referências da JVM Specification

**Ideal para:** Entender o projeto em profundidade

---

### 🗺️ **Arquitetura e Componentes**
👉 Arquivo: **[MAPA_COMPONENTES.md](MAPA_COMPONENTES.md)**
- Mapeamento de TODOS os módulos
- Diagrama de dependências
- Como os componentes se conectam
- Lista de instruções JVM implementadas
- Estatísticas do código

**Ideal para:** Desenvolver, modificar ou estudar o código

---

### 📝 **Histórico de Mudanças**
👉 Arquivo: **[MUDANCAS_UNIFICACAO.md](MUDANCAS_UNIFICACAO.md)**
- O que foi mudado na unificação
- Antes e depois da reorganização
- Arquivos movidos/removidos
- Benefícios alcançados

**Ideal para:** Entender a evolução do projeto

---

## 🎯 Por Onde Começar?

### Se você quer...

| Objetivo | Arquivo Recomendado | Tempo |
|----------|---------------------|-------|
| **Compilar e testar rapidamente** | [README.md](README.md) | 5 min |
| **Entender como usar todas as funcionalidades** | [GUIA_COMPLETO.md](GUIA_COMPLETO.md) | 20 min |
| **Modificar ou adicionar código** | [MAPA_COMPONENTES.md](MAPA_COMPONENTES.md) | 30 min |
| **Compilar no Windows** | [WINDOWS.md](WINDOWS.md) | 10 min |
| **Entender mudanças recentes** | [MUDANCAS_UNIFICACAO.md](MUDANCAS_UNIFICACAO.md) | 10 min |

---

## 📁 Estrutura de Arquivos

```
Java-Virtual-Machine-JVM-made_with_C/
├── 📄 README.md                  ← Início aqui!
├── 📄 GUIA_COMPLETO.md           ← Tutorial detalhado
├── 📄 MAPA_COMPONENTES.md        ← Arquitetura
├── 📄 MUDANCAS_UNIFICACAO.md     ← Histórico
├── 📄 WINDOWS.md                 ← Guia Windows
├── 📄 INDICE.md                  ← Este arquivo
│
├── 📂 include/                   ← Headers (.h)
├── 📂 src/                       ← Código (.c)
├── 📂 tests/                     ← Testes integração
├── 📂 tests_old/                 ← Código legado
├── 📂 notes/                     ← Notas antigas
│
├── ⚙️ makefile                   ← Build Linux/WSL
├── ⚙️ build.ps1                  ← Build Windows
└── ⚙️ build.bat                  ← Build alternativo
```

---

## 🔍 Busca Rápida

### Conceitos Principais

| Conceito | Onde Encontrar |
|----------|----------------|
| **Constant Pool** | GUIA_COMPLETO.md → Componentes |
| **Bytecode disassembly** | README.md → Exemplos |
| **Execução de instruções** | MAPA_COMPONENTES.md → Motor de Execução |
| **Stack de operandos** | MAPA_COMPONENTES.md → Stack |
| **Heap de objetos** | MAPA_COMPONENTES.md → Heap |
| **Parser .class** | MAPA_COMPONENTES.md → Parser |

### Tarefas Comuns

| Tarefa | Onde Encontrar |
|--------|----------------|
| **Compilar projeto** | README.md → Compilação |
| **Adicionar instrução JVM** | GUIA_COMPLETO.md → Desenvolvimento |
| **Executar testes** | README.md → Testes |
| **Resolver erros de compilação** | GUIA_COMPLETO.md → Troubleshooting |
| **Exportar JSON** | README.md → Uso Básico |

---

## 🎓 Trilha de Aprendizado Sugerida

### Nível 1: Iniciante (1 dia)
1. ✅ Ler README.md
2. ✅ Compilar o projeto
3. ✅ Testar com arquivo .class de exemplo
4. ✅ Executar testes (`make test`)

### Nível 2: Intermediário (2-3 dias)
1. ✅ Ler GUIA_COMPLETO.md
2. ✅ Criar e executar seu próprio .java
3. ✅ Explorar saída JSON
4. ✅ Ler código de um módulo (ex: `src/disasm.c`)

### Nível 3: Avançado (1 semana)
1. ✅ Ler MAPA_COMPONENTES.md completamente
2. ✅ Entender fluxo completo (parser → executor)
3. ✅ Adicionar nova instrução JVM
4. ✅ Modificar heap ou stack
5. ✅ Estudar JVM Specification

---

## 🌐 Recursos Externos

### Especificação da JVM
- [JVM Specification SE 8](https://docs.oracle.com/javase/specs/jvms/se8/html/)
- [Class File Format](https://docs.oracle.com/javase/specs/jvms/se8/html/jvms-4.html)
- [Bytecode Instructions](https://docs.oracle.com/javase/specs/jvms/se8/html/jvms-6.html)

### Ferramentas Úteis
- [javap](https://docs.oracle.com/javase/8/docs/technotes/tools/windows/javap.html) - Disassembler oficial Java
- [JD-GUI](http://java-decompiler.github.io/) - Decompilador visual
- [Bytecode Viewer](https://bytecodeviewer.com/) - Visualizador de bytecode

---

## 💡 Dicas de Navegação

1. **Use Ctrl+F** para buscar termos específicos nos arquivos .md
2. **Links internos** funcionam no GitHub e em editores Markdown
3. **Diagramas** estão em formato ASCII (copie/cole no editor)
4. **Exemplos de código** podem ser copiados diretamente

---

## 🤔 FAQ Rápido

**P: Por onde começo?**
R: Leia [README.md](README.md) → Compile → Execute um exemplo

**P: Como adiciono uma nova instrução?**
R: Veja seção "Desenvolvimento" em [GUIA_COMPLETO.md](GUIA_COMPLETO.md)

**P: Onde está o código do parser?**
R: `src/classfile.c` - detalhes em [MAPA_COMPONENTES.md](MAPA_COMPONENTES.md)

**P: Como funciona a execução?**
R: Veja "Motor de Execução" em [MAPA_COMPONENTES.md](MAPA_COMPONENTES.md)

**P: Não compila no Windows!**
R: Leia [WINDOWS.md](WINDOWS.md)

---

## ✅ Checklist do Desenvolvedor

Antes de começar a modificar o código:

- [ ] Li o README.md
- [ ] Compilei o projeto com sucesso
- [ ] Executei os testes (`make test`)
- [ ] Li MAPA_COMPONENTES.md
- [ ] Entendo a estrutura include/src
- [ ] Conheço as ferramentas (gcc, make, gdb)

---

## 📞 Estrutura de Suporte

1. **Erros de compilação** → [GUIA_COMPLETO.md](GUIA_COMPLETO.md#troubleshooting)
2. **Dúvidas de uso** → [README.md](README.md)
3. **Entender arquitetura** → [MAPA_COMPONENTES.md](MAPA_COMPONENTES.md)
4. **Problemas Windows** → [WINDOWS.md](WINDOWS.md)

---

**Documentação atualizada:** Dezembro 2025  
**Status:** ✅ Completo e unificado

*Feliz codificação! 🚀*
