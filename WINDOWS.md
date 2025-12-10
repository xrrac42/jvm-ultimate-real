# 🪟 Guia Rápido para Windows

## 🎯 Compilação no Windows

### Opção 1: PowerShell (Recomendado)

```powershell
# Executar o script de build
.\build.ps1
```

**Pré-requisitos:** GCC instalado (MinGW, MSYS2 ou TDM-GCC)

### Opção 2: WSL (Windows Subsystem for Linux)

```bash
# Abrir WSL (Ubuntu)
wsl

# Navegar para o projeto
cd /mnt/c/Users/Carlos\ Xavier/Desktop/SB/Java-Virtual-Machine-JVM-made_with_C/Java-Virtual-Machine-JVM-made_with_C

# Compilar
make clean
make
```

---

## 📦 Instalar GCC no Windows

### MSYS2 (Recomendado)

1. Baixe: https://www.msys2.org/
2. Instale e abra "MSYS2 MINGW64"
3. Execute:
```bash
pacman -Syu
pacman -S mingw-w64-x86_64-gcc make
```

4. Adicione ao PATH:
   - `C:\msys64\mingw64\bin`

### TDM-GCC (Mais simples)

1. Baixe: https://jmeubank.github.io/tdm-gcc/
2. Instale (marque "Add to PATH")
3. Reinicie o terminal

### Verificar instalação

```powershell
gcc --version
```

---

## 🚀 Uso Básico

### Visualizar arquivo .class

```powershell
.\visualizador-bytecode.exe Example.class
```

### Executar bytecode

```powershell
.\visualizador-bytecode.exe -x Example.class
```

### Exportar JSON

```powershell
.\visualizador-bytecode.exe -j Example.class > saida.json
```

### Compilar e testar seu próprio Java

```powershell
# 1. Criar arquivo Java
@"
public class Hello {
    public static void main(String[] args) {
        System.out.println("Hello from JVM!");
    }
}
"@ | Out-File -Encoding ASCII Hello.java

# 2. Compilar com javac
javac Hello.java

# 3. Visualizar
.\visualizador-bytecode.exe Hello.class

# 4. Executar
.\visualizador-bytecode.exe -x Hello.class
```

---

## 🔧 Troubleshooting

### Erro: "gcc não encontrado"

**Solução:** Instale o GCC (veja acima) ou use WSL

### Erro: "javac não encontrado"

**Solução:** Instale Java JDK
```powershell
# Verificar se já tem Java
java -version

# Se não tiver, baixe: https://adoptium.net/
```

### Erro de compilação: "cannot find -lm"

**Solução:** Use MinGW-w64 64-bit em vez da versão 32-bit

### PowerShell bloqueia execução de scripts

```powershell
# Permitir execução (uma vez)
Set-ExecutionPolicy -ExecutionPolicy Bypass -Scope Process

# Depois execute
.\build.ps1
```

---

## 📂 Estrutura de Arquivos no Windows

```
C:\Users\Carlos Xavier\Desktop\SB\Java-Virtual-Machine-JVM-made_with_C\
└── Java-Virtual-Machine-JVM-made_with_C\
    ├── include\          # Headers
    ├── src\              # Código fonte
    ├── tests\            # Testes
    ├── build.ps1         # Script de build (Windows)
    ├── makefile          # Build (Linux/WSL)
    └── visualizador-bytecode.exe  # Executável (após compilar)
```

---

## ⚡ Atalhos Úteis

### Build rápido (PowerShell)

```powershell
# Limpar e compilar
Remove-Item src\*.o -ErrorAction SilentlyContinue; .\build.ps1
```

### Testar com arquivo de exemplo

```powershell
# Se existir tests\samples\Example.class
.\visualizador-bytecode.exe tests\samples\Example.class
```

### Ver ajuda

```powershell
.\visualizador-bytecode.exe -h
```

---

## 🎓 Dicas

1. **Use PowerShell 7** (mais moderno): https://github.com/PowerShell/PowerShell
2. **VS Code** funciona bem com C no Windows (com extensão C/C++)
3. **WSL** é mais fácil se você conhece Linux
4. **Git Bash** também funciona com make (se tiver MinGW)

---

## 📚 Documentação Completa

- **README.md** - Visão geral
- **GUIA_COMPLETO.md** - Tutorial detalhado
- **MAPA_COMPONENTES.md** - Arquitetura
- **MUDANCAS_UNIFICACAO.md** - Histórico de mudanças

---

**Última atualização:** Dezembro 2025
