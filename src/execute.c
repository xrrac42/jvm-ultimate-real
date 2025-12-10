#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "execute.h"
#include "attributes.h"
#include "resolve.h"
#include "heap_manager.h"

// Declaração da função do classfile.c
extern const char *cp_utf8(const CpInfo *cp, u2 cp_count, u2 idx);

/*
 * ====================================================================
 * HELPER: Busca de Método por Nome e Descritor
 * ====================================================================
 */

/**
 * @brief Busca um método no ClassFile pelo nome e descritor.
 */
static MethodInfo* find_method(ClassFile *class_file, const char *name, const char *descriptor) {
    for (u2 i = 0; i < class_file->methods_count; i++) {
        MethodInfo *method = &class_file->methods[i];
        
        // Obtém nome e descritor do método
        const char *method_name = cp_utf8(class_file->constant_pool, 
                                         class_file->constant_pool_count, 
                                         method->name_index);
        const char *method_desc = cp_utf8(class_file->constant_pool, 
                                         class_file->constant_pool_count, 
                                         method->descriptor_index);
        
        if (method_name && method_desc && 
            strcmp(method_name, name) == 0 && 
            strcmp(method_desc, descriptor) == 0) {
            return method;
        }
    }
    return NULL;
}

/*
 * ====================================================================
 * IMPLEMENTAÇÃO DOS MANIPULADORES DE OPCODE (DISPATCH TABLE)
 * ====================================================================
 * Cada manipulador:
 * - Lê operandos do bytecode
 * - Executa a operação
 * - Atualiza PC
 * - Retorna: 0 (sucesso), 1 (return), negativo (erro)
 */

// Manipulador padrão para opcodes não implementados
static int handle_unimplemented(Frame *frame, const CliOptions *options) {
    u1 opcode = *frame->pc;
    fprintf(stderr, "Erro: Opcode 0x%02X não implementado.\n", opcode);
    return -1;
}

// 0x00: NOP - Não faz nada
static int handle_nop(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] NOP\n");
    }
    frame->pc += 1;
    return 0;
}

// 0x01: ACONST_NULL - Empilha null
static int handle_aconst_null(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] ACONST_NULL\n");
    }
    *frame->stack_top = 0;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x02-0x08: ICONST_<i> - Empilha constante inteira
static int handle_iconst_m1(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ICONST_M1\n");
    *frame->stack_top = (Slot)(-1);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_iconst_0(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ICONST_0\n");
    *frame->stack_top = 0;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_iconst_1(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ICONST_1\n");
    *frame->stack_top = 1;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_iconst_2(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ICONST_2\n");
    *frame->stack_top = 2;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_iconst_3(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ICONST_3\n");
    *frame->stack_top = 3;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_iconst_4(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ICONST_4\n");
    *frame->stack_top = 4;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_iconst_5(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ICONST_5\n");
    *frame->stack_top = 5;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x10: BIPUSH - Empilha byte com sinal
static int handle_bipush(Frame *frame, const CliOptions *options) {
    int8_t value = (int8_t)(*(frame->pc + 1));
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] BIPUSH %d\n", value);
    }
    *frame->stack_top = (Slot)value;
    frame->stack_top++;
    frame->pc += 2;
    return 0;
}

// 0x11: SIPUSH - Empilha short com sinal
static int handle_sipush(Frame *frame, const CliOptions *options) {
    int16_t value = (int16_t)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] SIPUSH %d\n", value);
    }
    *frame->stack_top = (Slot)value;
    frame->stack_top++;
    frame->pc += 3;
    return 0;
}

// 0x12: LDC - Empilha constante do pool
static int handle_ldc(Frame *frame, const CliOptions *options) {
    u1 index = *(frame->pc + 1);
    
    if (index >= frame->class_file->constant_pool_count) {
        fprintf(stderr, "Erro: LDC index %d fora do constant pool (count=%d)\n", index, frame->class_file->constant_pool_count);
        return -1;
    }
    
    CpInfo *cp_entry = &frame->class_file->constant_pool[index];
    
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] LDC #%d tag=%d\n", index, cp_entry->tag);
    }
    
    if (cp_entry->tag == CONSTANT_Integer) {
        int32_t value = (int32_t)cp_entry->Num.bytes;
        if (options->execution_mode == MODE_DEBUG) {
            printf("[DEBUG]   Integer=%d\n", value);
        }
        *frame->stack_top = (Slot)value;
        frame->stack_top++;
        
    } else if (cp_entry->tag == CONSTANT_Float) {
        union {
            uint32_t i;
            float f;
        } u;
        u.i = cp_entry->Num.bytes;
        if (options->execution_mode == MODE_DEBUG) {
            printf("[DEBUG]   Float=%f\n", u.f);
        }
        *frame->stack_top = (Slot)u.i;
        frame->stack_top++;
        
    } else if (cp_entry->tag == CONSTANT_String) {
        // Carrega referência da string (o index para o UTF8)
        u2 string_index = cp_entry->String.string_index;
        if (options->execution_mode == MODE_DEBUG) {
            printf("[DEBUG]   String (ref=#%d)\n", string_index);
        }
        // Empilha o index da string (simplificação)
        *frame->stack_top = (Slot)string_index;
        frame->stack_top++;
        
    } else if (cp_entry->tag == CONSTANT_Class) {
        // Carrega referência da classe
        if (options->execution_mode == MODE_DEBUG) {
            printf("[DEBUG]   Class\n");
        }
        *frame->stack_top = (Slot)index;
        frame->stack_top++;
        
    } else {
        fprintf(stderr, "Erro: LDC index=#%d com tag não suportada: %d (expected String=8, Integer=3, Float=4, Class=7)\n", index, cp_entry->tag);
        return -1;
    }
    
    frame->pc += 2;
    return 0;
}

// 0x15: ILOAD - Carrega int de variável local (com índice)
static int handle_iload(Frame *frame, const CliOptions *options) {
    u1 index = *(frame->pc + 1);
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] ILOAD %d\n", index);
    }
    *frame->stack_top = frame->local_vars[index];
    frame->stack_top++;
    frame->pc += 2;
    return 0;
}

// 0x1A-0x1D: ILOAD_<n> - Carrega int de variável local
static int handle_iload_0(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ILOAD_0\n");
    *frame->stack_top = frame->local_vars[0];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_iload_1(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ILOAD_1\n");
    *frame->stack_top = frame->local_vars[1];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_iload_2(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ILOAD_2\n");
    *frame->stack_top = frame->local_vars[2];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_iload_3(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ILOAD_3\n");
    *frame->stack_top = frame->local_vars[3];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x16: LLOAD - Carrega long de variável local (64 bits = 2 slots)
static int handle_lload(Frame *frame, const CliOptions *options) {
    u1 index = *(frame->pc + 1);
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LLOAD %d\n", index);
    *frame->stack_top = frame->local_vars[index]; // low
    frame->stack_top++;
    *frame->stack_top = frame->local_vars[index + 1]; // high
    frame->stack_top++;
    frame->pc += 2;
    return 0;
}

// 0x18: DLOAD - Carrega double de variável local (64 bits = 2 slots)
static int handle_dload(Frame *frame, const CliOptions *options) {
    u1 index = *(frame->pc + 1);
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DLOAD %d\n", index);
    *frame->stack_top = frame->local_vars[index]; // low
    frame->stack_top++;
    *frame->stack_top = frame->local_vars[index + 1]; // high
    frame->stack_top++;
    frame->pc += 2;
    return 0;
}

// 0x1E-0x21: LLOAD_<n>
static int handle_lload_0(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LLOAD_0\n");
    *frame->stack_top = frame->local_vars[0];
    frame->stack_top++;
    *frame->stack_top = frame->local_vars[1];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_lload_1(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LLOAD_1\n");
    *frame->stack_top = frame->local_vars[1];
    frame->stack_top++;
    *frame->stack_top = frame->local_vars[2];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_lload_2(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LLOAD_2\n");
    *frame->stack_top = frame->local_vars[2];
    frame->stack_top++;
    *frame->stack_top = frame->local_vars[3];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_lload_3(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LLOAD_3\n");
    *frame->stack_top = frame->local_vars[3];
    frame->stack_top++;
    *frame->stack_top = frame->local_vars[4];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x26-0x29: DLOAD_<n>
static int handle_dload_0(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DLOAD_0\n");
    *frame->stack_top = frame->local_vars[0];
    frame->stack_top++;
    *frame->stack_top = frame->local_vars[1];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_dload_1(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DLOAD_1\n");
    *frame->stack_top = frame->local_vars[1];
    frame->stack_top++;
    *frame->stack_top = frame->local_vars[2];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_dload_2(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DLOAD_2\n");
    *frame->stack_top = frame->local_vars[2];
    frame->stack_top++;
    *frame->stack_top = frame->local_vars[3];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_dload_3(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DLOAD_3\n");
    *frame->stack_top = frame->local_vars[3];
    frame->stack_top++;
    *frame->stack_top = frame->local_vars[4];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x36: ISTORE - Armazena int em variável local (com índice)
static int handle_istore(Frame *frame, const CliOptions *options) {
    u1 index = *(frame->pc + 1);
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] ISTORE %d\n", index);
    }
    frame->stack_top--;
    frame->local_vars[index] = *frame->stack_top;
    frame->pc += 2;
    return 0;
}

// 0x3B-0x3E: ISTORE_<n> - Armazena int em variável local
static int handle_istore_0(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ISTORE_0\n");
    frame->stack_top--;
    frame->local_vars[0] = *frame->stack_top;
    frame->pc += 1;
    return 0;
}

static int handle_istore_1(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ISTORE_1\n");
    frame->stack_top--;
    frame->local_vars[1] = *frame->stack_top;
    frame->pc += 1;
    return 0;
}

static int handle_istore_2(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ISTORE_2\n");
    frame->stack_top--;
    frame->local_vars[2] = *frame->stack_top;
    frame->pc += 1;
    return 0;
}

static int handle_istore_3(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ISTORE_3\n");
    frame->stack_top--;
    frame->local_vars[3] = *frame->stack_top;
    frame->pc += 1;
    return 0;
}

// 0x37: LSTORE - Armazena long em variável local (64 bits = 2 slots)
static int handle_lstore(Frame *frame, const CliOptions *options) {
    u1 index = *(frame->pc + 1);
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LSTORE %d\n", index);
    frame->stack_top--;
    frame->local_vars[index + 1] = *frame->stack_top; // high
    frame->stack_top--;
    frame->local_vars[index] = *frame->stack_top; // low
    frame->pc += 2;
    return 0;
}

// 0x39: DSTORE - Armazena double em variável local (64 bits = 2 slots)
static int handle_dstore(Frame *frame, const CliOptions *options) {
    u1 index = *(frame->pc + 1);
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DSTORE %d\n", index);
    frame->stack_top--;
    frame->local_vars[index + 1] = *frame->stack_top; // high
    frame->stack_top--;
    frame->local_vars[index] = *frame->stack_top; // low
    frame->pc += 2;
    return 0;
}

// 0x3F-0x42: LSTORE_<n>
static int handle_lstore_0(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LSTORE_0\n");
    frame->stack_top--;
    frame->local_vars[1] = *frame->stack_top;
    frame->stack_top--;
    frame->local_vars[0] = *frame->stack_top;
    frame->pc += 1;
    return 0;
}

static int handle_lstore_1(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LSTORE_1\n");
    frame->stack_top--;
    frame->local_vars[2] = *frame->stack_top;
    frame->stack_top--;
    frame->local_vars[1] = *frame->stack_top;
    frame->pc += 1;
    return 0;
}

static int handle_lstore_2(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LSTORE_2\n");
    frame->stack_top--;
    frame->local_vars[3] = *frame->stack_top;
    frame->stack_top--;
    frame->local_vars[2] = *frame->stack_top;
    frame->pc += 1;
    return 0;
}

static int handle_lstore_3(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LSTORE_3\n");
    frame->stack_top--;
    frame->local_vars[4] = *frame->stack_top;
    frame->stack_top--;
    frame->local_vars[3] = *frame->stack_top;
    frame->pc += 1;
    return 0;
}

// 0x47-0x4A: DSTORE_<n>
static int handle_dstore_0(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DSTORE_0\n");
    frame->stack_top--;
    frame->local_vars[1] = *frame->stack_top;
    frame->stack_top--;
    frame->local_vars[0] = *frame->stack_top;
    frame->pc += 1;
    return 0;
}

static int handle_dstore_1(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DSTORE_1\n");
    frame->stack_top--;
    frame->local_vars[2] = *frame->stack_top;
    frame->stack_top--;
    frame->local_vars[1] = *frame->stack_top;
    frame->pc += 1;
    return 0;
}

static int handle_dstore_2(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DSTORE_2\n");
    frame->stack_top--;
    frame->local_vars[3] = *frame->stack_top;
    frame->stack_top--;
    frame->local_vars[2] = *frame->stack_top;
    frame->pc += 1;
    return 0;
}

static int handle_dstore_3(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DSTORE_3\n");
    frame->stack_top--;
    frame->local_vars[4] = *frame->stack_top;
    frame->stack_top--;
    frame->local_vars[3] = *frame->stack_top;
    frame->pc += 1;
    return 0;
}

// 0x57: POP - Remove topo da pilha
static int handle_pop(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] POP\n");
    frame->stack_top--;
    frame->pc += 1;
    return 0;
}

// 0x59: DUP - Duplica topo da pilha
static int handle_dup(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DUP\n");
    Slot value = *(frame->stack_top - 1);
    *frame->stack_top = value;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x5C: DUP2 - Duplica os 2 valores do topo (ou 1 valor de 64 bits)
static int handle_dup2(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DUP2\n");
    Slot value2 = *(frame->stack_top - 1);
    Slot value1 = *(frame->stack_top - 2);
    *frame->stack_top = value1;
    frame->stack_top++;
    *frame->stack_top = value2;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x60: IADD - Soma dois ints
static int handle_iadd(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] IADD\n");
    frame->stack_top--;
    Slot value2 = *frame->stack_top;
    frame->stack_top--;
    Slot value1 = *frame->stack_top;
    *frame->stack_top = (Slot)((int32_t)value1 + (int32_t)value2);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x64: ISUB - Subtrai dois ints
static int handle_isub(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ISUB\n");
    frame->stack_top--;
    Slot value2 = *frame->stack_top;
    frame->stack_top--;
    Slot value1 = *frame->stack_top;
    *frame->stack_top = (Slot)((int32_t)value1 - (int32_t)value2);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x68: IMUL - Multiplica dois ints
static int handle_imul(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] IMUL\n");
    frame->stack_top--;
    Slot value2 = *frame->stack_top;
    frame->stack_top--;
    Slot value1 = *frame->stack_top;
    *frame->stack_top = (Slot)((int32_t)value1 * (int32_t)value2);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x6C: IDIV - Divide dois ints
static int handle_idiv(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] IDIV\n");
    frame->stack_top--;
    int32_t value2 = (int32_t)*frame->stack_top;
    frame->stack_top--;
    int32_t value1 = (int32_t)*frame->stack_top;
    
    if (value2 == 0) {
        fprintf(stderr, "Erro: Divisão por zero!\n");
        return -1;
    }
    
    *frame->stack_top = (Slot)(value1 / value2);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x70: IREM - Resto da divisão
static int handle_irem(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] IREM\n");
    frame->stack_top--;
    int32_t value2 = (int32_t)*frame->stack_top;
    frame->stack_top--;
    int32_t value1 = (int32_t)*frame->stack_top;
    
    if (value2 == 0) {
        fprintf(stderr, "Erro: Divisão por zero!\n");
        return -1;
    }
    
    *frame->stack_top = (Slot)(value1 % value2);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x74: INEG - Negação
// 0x74: INEG - Nega inteiro
static int handle_ineg(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] INEG\n");
    frame->stack_top--;
    int32_t value = (int32_t)*frame->stack_top;
    *frame->stack_top = (Slot)(-value);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x76: FNEG - Nega float
static int handle_fneg(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] FNEG\n");
    frame->stack_top--;
    union { float f; uint32_t i; } u;
    u.i = (uint32_t)*frame->stack_top;
    u.f = -u.f;
    *frame->stack_top = (Slot)u.i;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x77: DNEG - Nega double
static int handle_dneg(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DNEG\n");
    frame->stack_top--;
    u4 high = *frame->stack_top;
    frame->stack_top--;
    u4 low = *frame->stack_top;
    union { double d; uint64_t l; } u;
    u.l = ((uint64_t)high << 32) | low;
    u.d = -u.d;
    *frame->stack_top = (Slot)(u.l & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(u.l >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x75: LNEG - Nega long
static int handle_lneg(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LNEG\n");
    frame->stack_top--;
    u4 high = *frame->stack_top;
    frame->stack_top--;
    u4 low = *frame->stack_top;
    int64_t value = ((int64_t)high << 32) | low;
    value = -value;
    *frame->stack_top = (Slot)(value & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(value >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x84: IINC - Incrementa variável local
static int handle_iinc(Frame *frame, const CliOptions *options) {
    u1 index = *(frame->pc + 1);
    int8_t const_val = (int8_t)(*(frame->pc + 2));
    int32_t old_val = (int32_t)frame->local_vars[index];
    int32_t new_val = old_val + const_val;
    frame->local_vars[index] = (Slot)new_val;
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] IINC %d %d (local[%d]: %d -> %d)\n", index, const_val, index, old_val, new_val);
    }
    frame->pc += 3;
    return 0;
}

// 0x63: DADD - Soma doubles
static int handle_dadd(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DADD\n");
    frame->stack_top--;
    u4 v2_high = *frame->stack_top;
    frame->stack_top--;
    u4 v2_low = *frame->stack_top;
    frame->stack_top--;
    u4 v1_high = *frame->stack_top;
    frame->stack_top--;
    u4 v1_low = *frame->stack_top;
    union { uint64_t l; double d; } u1, u2, result;
    u1.l = ((uint64_t)v1_high << 32) | v1_low;
    u2.l = ((uint64_t)v2_high << 32) | v2_low;
    result.d = u1.d + u2.d;
    *frame->stack_top = (Slot)(result.l & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(result.l >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x67: DSUB - Subtrai doubles
static int handle_dsub(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DSUB\n");
    frame->stack_top--;
    u4 v2_high = *frame->stack_top;
    frame->stack_top--;
    u4 v2_low = *frame->stack_top;
    frame->stack_top--;
    u4 v1_high = *frame->stack_top;
    frame->stack_top--;
    u4 v1_low = *frame->stack_top;
    union { uint64_t l; double d; } u1, u2, result;
    u1.l = ((uint64_t)v1_high << 32) | v1_low;
    u2.l = ((uint64_t)v2_high << 32) | v2_low;
    result.d = u1.d - u2.d;
    *frame->stack_top = (Slot)(result.l & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(result.l >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x6B: DMUL - Multiplica doubles
static int handle_dmul(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DMUL\n");
    frame->stack_top--;
    u4 v2_high = *frame->stack_top;
    frame->stack_top--;
    u4 v2_low = *frame->stack_top;
    frame->stack_top--;
    u4 v1_high = *frame->stack_top;
    frame->stack_top--;
    u4 v1_low = *frame->stack_top;
    union { uint64_t l; double d; } u1, u2, result;
    u1.l = ((uint64_t)v1_high << 32) | v1_low;
    u2.l = ((uint64_t)v2_high << 32) | v2_low;
    result.d = u1.d * u2.d;
    *frame->stack_top = (Slot)(result.l & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(result.l >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x6F: DDIV - Divide doubles
static int handle_ddiv(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DDIV\n");
    frame->stack_top--;
    u4 v2_high = *frame->stack_top;
    frame->stack_top--;
    u4 v2_low = *frame->stack_top;
    frame->stack_top--;
    u4 v1_high = *frame->stack_top;
    frame->stack_top--;
    u4 v1_low = *frame->stack_top;
    union { uint64_t l; double d; } u1, u2, result;
    u1.l = ((uint64_t)v1_high << 32) | v1_low;
    u2.l = ((uint64_t)v2_high << 32) | v2_low;
    result.d = u1.d / u2.d;
    *frame->stack_top = (Slot)(result.l & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(result.l >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x61: LADD - Soma longs
static int handle_ladd(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LADD\n");
    frame->stack_top--;
    u4 v2_high = *frame->stack_top;
    frame->stack_top--;
    u4 v2_low = *frame->stack_top;
    frame->stack_top--;
    u4 v1_high = *frame->stack_top;
    frame->stack_top--;
    u4 v1_low = *frame->stack_top;
    int64_t v1 = ((int64_t)v1_high << 32) | v1_low;
    int64_t v2 = ((int64_t)v2_high << 32) | v2_low;
    int64_t result = v1 + v2;
    *frame->stack_top = (Slot)(result & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(result >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x65: LSUB - Subtrai longs
static int handle_lsub(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LSUB\n");
    frame->stack_top--;
    u4 v2_high = *frame->stack_top;
    frame->stack_top--;
    u4 v2_low = *frame->stack_top;
    frame->stack_top--;
    u4 v1_high = *frame->stack_top;
    frame->stack_top--;
    u4 v1_low = *frame->stack_top;
    int64_t v1 = ((int64_t)v1_high << 32) | v1_low;
    int64_t v2 = ((int64_t)v2_high << 32) | v2_low;
    int64_t result = v1 - v2;
    *frame->stack_top = (Slot)(result & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(result >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x69: LMUL - Multiplica longs
static int handle_lmul(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LMUL\n");
    frame->stack_top--;
    u4 v2_high = *frame->stack_top;
    frame->stack_top--;
    u4 v2_low = *frame->stack_top;
    frame->stack_top--;
    u4 v1_high = *frame->stack_top;
    frame->stack_top--;
    u4 v1_low = *frame->stack_top;
    int64_t v1 = ((int64_t)v1_high << 32) | v1_low;
    int64_t v2 = ((int64_t)v2_high << 32) | v2_low;
    int64_t result = v1 * v2;
    *frame->stack_top = (Slot)(result & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(result >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x6D: LDIV - Divide longs
static int handle_ldiv(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LDIV\n");
    frame->stack_top--;
    u4 v2_high = *frame->stack_top;
    frame->stack_top--;
    u4 v2_low = *frame->stack_top;
    frame->stack_top--;
    u4 v1_high = *frame->stack_top;
    frame->stack_top--;
    u4 v1_low = *frame->stack_top;
    int64_t v1 = ((int64_t)v1_high << 32) | v1_low;
    int64_t v2 = ((int64_t)v2_high << 32) | v2_low;
    int64_t result = v1 / v2;
    *frame->stack_top = (Slot)(result & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(result >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x71: LREM - Resto long
static int handle_lrem(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LREM\n");
    frame->stack_top--;
    u4 v2_high = *frame->stack_top;
    frame->stack_top--;
    u4 v2_low = *frame->stack_top;
    frame->stack_top--;
    u4 v1_high = *frame->stack_top;
    frame->stack_top--;
    u4 v1_low = *frame->stack_top;
    int64_t v1 = ((int64_t)v1_high << 32) | v1_low;
    int64_t v2 = ((int64_t)v2_high << 32) | v2_low;
    int64_t result = v1 % v2;
    *frame->stack_top = (Slot)(result & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(result >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x62: FADD - Soma floats
static int handle_fadd(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] FADD\n");
    frame->stack_top--;
    union { float f; uint32_t i; } u1, u2, result;
    u2.i = (uint32_t)*frame->stack_top;
    frame->stack_top--;
    u1.i = (uint32_t)*frame->stack_top;
    result.f = u1.f + u2.f;
    *frame->stack_top = (Slot)result.i;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x66: FSUB - Subtrai floats
static int handle_fsub(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] FSUB\n");
    frame->stack_top--;
    union { float f; uint32_t i; } u1, u2, result;
    u2.i = (uint32_t)*frame->stack_top;
    frame->stack_top--;
    u1.i = (uint32_t)*frame->stack_top;
    result.f = u1.f - u2.f;
    *frame->stack_top = (Slot)result.i;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x6A: FMUL - Multiplica floats
static int handle_fmul(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] FMUL\n");
    frame->stack_top--;
    union { float f; uint32_t i; } u1, u2, result;
    u2.i = (uint32_t)*frame->stack_top;
    frame->stack_top--;
    u1.i = (uint32_t)*frame->stack_top;
    result.f = u1.f * u2.f;
    *frame->stack_top = (Slot)result.i;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x6E: FDIV - Divide floats
static int handle_fdiv(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] FDIV\n");
    frame->stack_top--;
    union { float f; uint32_t i; } u1, u2, result;
    u2.i = (uint32_t)*frame->stack_top;
    frame->stack_top--;
    u1.i = (uint32_t)*frame->stack_top;
    result.f = u1.f / u2.f;
    *frame->stack_top = (Slot)result.i;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x72: FREM - Resto float
static int handle_frem(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] FREM\n");
    frame->stack_top--;
    union { float f; uint32_t i; } u1, u2, result;
    u2.i = (uint32_t)*frame->stack_top;
    frame->stack_top--;
    u1.i = (uint32_t)*frame->stack_top;
    result.f = fmodf(u1.f, u2.f);
    *frame->stack_top = (Slot)result.i;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x73: DREM - Resto double
static int handle_drem(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DREM\n");
    frame->stack_top--;
    u4 v2_high = *frame->stack_top;
    frame->stack_top--;
    u4 v2_low = *frame->stack_top;
    frame->stack_top--;
    u4 v1_high = *frame->stack_top;
    frame->stack_top--;
    u4 v1_low = *frame->stack_top;
    union { uint64_t l; double d; } u1, u2, result;
    u1.l = ((uint64_t)v1_high << 32) | v1_low;
    u2.l = ((uint64_t)v2_high << 32) | v2_low;
    result.d = fmod(u1.d, u2.d);
    *frame->stack_top = (Slot)(result.l & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(result.l >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x86: I2F - Converte int para float
static int handle_i2f(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] I2F\n");
    frame->stack_top--;
    int32_t int_value = (int32_t)*frame->stack_top;
    union { float f; uint32_t i; } u;
    u.f = (float)int_value;
    *frame->stack_top = (Slot)u.i;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x87: I2D - Converte int para double
static int handle_i2d(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] I2D\n");
    frame->stack_top--;
    int32_t int_value = (int32_t)*frame->stack_top;
    union { double d; uint64_t l; } u;
    u.d = (double)int_value;
    *frame->stack_top = (Slot)(u.l & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(u.l >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x8B: F2D - Converte float para double
static int handle_f2d(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] F2D\n");
    frame->stack_top--;
    union { float f; uint32_t i; } uf;
    uf.i = (uint32_t)*frame->stack_top;
    union { double d; uint64_t l; } ud;
    ud.d = (double)uf.f;
    *frame->stack_top = (Slot)(ud.l & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(ud.l >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x90: D2F - Converte double para float
static int handle_d2f(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] D2F\n");
    frame->stack_top--;
    u4 high = *frame->stack_top;
    frame->stack_top--;
    u4 low = *frame->stack_top;
    union { double d; uint64_t l; } ud;
    ud.l = ((uint64_t)high << 32) | low;
    union { float f; uint32_t i; } uf;
    uf.f = (float)ud.d;
    *frame->stack_top = (Slot)uf.i;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x8E: D2I - Converte double para int
static int handle_d2i(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] D2I\n");
    frame->stack_top--;
    u4 high = *frame->stack_top;
    frame->stack_top--;
    u4 low = *frame->stack_top;
    union { double d; uint64_t l; } u;
    u.l = ((uint64_t)high << 32) | low;
    int32_t int_value = (int32_t)u.d;
    *frame->stack_top = (Slot)int_value;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x8F: D2L - Converte double para long
static int handle_d2l(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] D2L\n");
    frame->stack_top--;
    u4 high = *frame->stack_top;
    frame->stack_top--;
    u4 low = *frame->stack_top;
    union { double d; uint64_t l; } ud;
    ud.l = ((uint64_t)high << 32) | low;
    int64_t long_value = (int64_t)ud.d;
    *frame->stack_top = (Slot)(long_value & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(long_value >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x88: L2F - Converte long para float
static int handle_l2f(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] L2F\n");
    frame->stack_top--;
    u4 high = *frame->stack_top;
    frame->stack_top--;
    u4 low = *frame->stack_top;
    int64_t long_value = ((int64_t)high << 32) | low;
    union { float f; uint32_t i; } u;
    u.f = (float)long_value;
    *frame->stack_top = (Slot)u.i;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x89: L2D - Converte long para double
static int handle_l2d(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] L2D\n");
    frame->stack_top--;
    u4 high = *frame->stack_top;
    frame->stack_top--;
    u4 low = *frame->stack_top;
    int64_t long_value = ((int64_t)high << 32) | low;
    union { double d; uint64_t l; } u;
    u.d = (double)long_value;
    *frame->stack_top = (Slot)(u.l & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(u.l >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x8A: F2I - Converte float para int
static int handle_f2i(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] F2I\n");
    frame->stack_top--;
    union { float f; uint32_t i; } u;
    u.i = (uint32_t)*frame->stack_top;
    int32_t int_value = (int32_t)u.f;
    *frame->stack_top = (Slot)int_value;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x8C: F2L - Converte float para long
static int handle_f2l(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] F2L\n");
    frame->stack_top--;
    union { float f; uint32_t i; } uf;
    uf.i = (uint32_t)*frame->stack_top;
    int64_t long_value = (int64_t)uf.f;
    *frame->stack_top = (Slot)(long_value & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(long_value >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x85: I2L - Converte int para long
static int handle_i2l(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] I2L\n");
    frame->stack_top--;
    int32_t int_value = (int32_t)*frame->stack_top;
    int64_t long_value = (int64_t)int_value;
    *frame->stack_top = (Slot)(long_value & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(long_value >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x91: I2B - Converte int para byte
static int handle_i2b(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] I2B\n");
    frame->stack_top--;
    int32_t value = (int32_t)*frame->stack_top;
    int8_t byte_value = (int8_t)value;
    *frame->stack_top = (Slot)(int32_t)byte_value;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x92: I2C - Converte int para char
static int handle_i2c(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] I2C\n");
    frame->stack_top--;
    int32_t value = (int32_t)*frame->stack_top;
    uint16_t char_value = (uint16_t)value;
    *frame->stack_top = (Slot)char_value;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x93: I2S - Converte int para short
static int handle_i2s(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] I2S\n");
    frame->stack_top--;
    int32_t value = (int32_t)*frame->stack_top;
    int16_t short_value = (int16_t)value;
    *frame->stack_top = (Slot)(int32_t)short_value;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x94: LCMP - Compara longs
static int handle_lcmp(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LCMP\n");
    frame->stack_top--;
    u4 v2_high = *frame->stack_top;
    frame->stack_top--;
    u4 v2_low = *frame->stack_top;
    frame->stack_top--;
    u4 v1_high = *frame->stack_top;
    frame->stack_top--;
    u4 v1_low = *frame->stack_top;
    int64_t v1 = ((int64_t)v1_high << 32) | v1_low;
    int64_t v2 = ((int64_t)v2_high << 32) | v2_low;
    int32_t result = (v1 > v2) ? 1 : (v1 == v2) ? 0 : -1;
    *frame->stack_top = (Slot)result;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x95: FCMPL - Compara floats (NaN retorna -1)
static int handle_fcmpl(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] FCMPL\n");
    frame->stack_top--;
    union { float f; uint32_t i; } u2;
    u2.i = (uint32_t)*frame->stack_top;
    frame->stack_top--;
    union { float f; uint32_t i; } u1;
    u1.i = (uint32_t)*frame->stack_top;
    int32_t result;
    if (isnan(u1.f) || isnan(u2.f)) result = -1;
    else result = (u1.f > u2.f) ? 1 : (u1.f == u2.f) ? 0 : -1;
    *frame->stack_top = (Slot)result;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x96: FCMPG - Compara floats (NaN retorna 1)
static int handle_fcmpg(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] FCMPG\n");
    frame->stack_top--;
    union { float f; uint32_t i; } u2;
    u2.i = (uint32_t)*frame->stack_top;
    frame->stack_top--;
    union { float f; uint32_t i; } u1;
    u1.i = (uint32_t)*frame->stack_top;
    int32_t result;
    if (isnan(u1.f) || isnan(u2.f)) result = 1;
    else result = (u1.f > u2.f) ? 1 : (u1.f == u2.f) ? 0 : -1;
    *frame->stack_top = (Slot)result;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x97: DCMPL - Compara doubles (NaN retorna -1)
static int handle_dcmpl(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DCMPL\n");
    frame->stack_top--;
    u4 v2_high = *frame->stack_top;
    frame->stack_top--;
    u4 v2_low = *frame->stack_top;
    frame->stack_top--;
    u4 v1_high = *frame->stack_top;
    frame->stack_top--;
    u4 v1_low = *frame->stack_top;
    union { uint64_t l; double d; } u1, u2;
    u1.l = ((uint64_t)v1_high << 32) | v1_low;
    u2.l = ((uint64_t)v2_high << 32) | v2_low;
    int32_t result;
    if (isnan(u1.d) || isnan(u2.d)) result = -1;
    else result = (u1.d > u2.d) ? 1 : (u1.d == u2.d) ? 0 : -1;
    *frame->stack_top = (Slot)result;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x98: DCMPG - Compara doubles (NaN retorna 1)
static int handle_dcmpg(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DCMPG\n");
    frame->stack_top--;
    u4 v2_high = *frame->stack_top;
    frame->stack_top--;
    u4 v2_low = *frame->stack_top;
    frame->stack_top--;
    u4 v1_high = *frame->stack_top;
    frame->stack_top--;
    u4 v1_low = *frame->stack_top;
    union { uint64_t l; double d; } u1, u2;
    u1.l = ((uint64_t)v1_high << 32) | v1_low;
    u2.l = ((uint64_t)v2_high << 32) | v2_low;
    int32_t result;
    if (isnan(u1.d) || isnan(u2.d)) result = 1;
    else result = (u1.d > u2.d) ? 1 : (u1.d == u2.d) ? 0 : -1;
    *frame->stack_top = (Slot)result;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x99-0x9E: Comparações com zero (IF<cond>)
static int handle_ifeq(Frame *frame, const CliOptions *options) {
    int16_t offset = (int16_t)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    frame->stack_top--;
    int32_t value = (int32_t)*frame->stack_top;
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] IFEQ (value=%d, offset=%d)\n", value, offset);
    }
    if (value == 0) {
        frame->pc += offset;
    } else {
        frame->pc += 3;
    }
    return 0;
}

static int handle_ifne(Frame *frame, const CliOptions *options) {
    int16_t offset = (int16_t)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    frame->stack_top--;
    int32_t value = (int32_t)*frame->stack_top;
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] IFNE (value=%d, offset=%d)\n", value, offset);
    }
    if (value != 0) {
        frame->pc += offset;
    } else {
        frame->pc += 3;
    }
    return 0;
}

static int handle_iflt(Frame *frame, const CliOptions *options) {
    int16_t offset = (int16_t)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    frame->stack_top--;
    int32_t value = (int32_t)*frame->stack_top;
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] IFLT (value=%d, offset=%d)\n", value, offset);
    }
    if (value < 0) {
        frame->pc += offset;
    } else {
        frame->pc += 3;
    }
    return 0;
}

static int handle_ifge(Frame *frame, const CliOptions *options) {
    int16_t offset = (int16_t)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    frame->stack_top--;
    int32_t value = (int32_t)*frame->stack_top;
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] IFGE (value=%d, offset=%d)\n", value, offset);
    }
    if (value >= 0) {
        frame->pc += offset;
    } else {
        frame->pc += 3;
    }
    return 0;
}

static int handle_ifgt(Frame *frame, const CliOptions *options) {
    int16_t offset = (int16_t)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    frame->stack_top--;
    int32_t value = (int32_t)*frame->stack_top;
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] IFGT (value=%d, offset=%d)\n", value, offset);
    }
    if (value > 0) {
        frame->pc += offset;
    } else {
        frame->pc += 3;
    }
    return 0;
}

static int handle_ifle(Frame *frame, const CliOptions *options) {
    int16_t offset = (int16_t)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    frame->stack_top--;
    int32_t value = (int32_t)*frame->stack_top;
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] IFLE (value=%d, offset=%d)\n", value, offset);
    }
    if (value <= 0) {
        frame->pc += offset;
    } else {
        frame->pc += 3;
    }
    return 0;
}

// 0x9F-0xA4: Comparações entre dois valores (IF_ICMP<cond>)
static int handle_if_icmpeq(Frame *frame, const CliOptions *options) {
    int16_t offset = (int16_t)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    frame->stack_top--;
    int32_t value2 = (int32_t)*frame->stack_top;
    frame->stack_top--;
    int32_t value1 = (int32_t)*frame->stack_top;
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] IF_ICMPEQ (%d == %d)\n", value1, value2);
    }
    if (value1 == value2) {
        frame->pc += offset;
    } else {
        frame->pc += 3;
    }
    return 0;
}

static int handle_if_icmpne(Frame *frame, const CliOptions *options) {
    int16_t offset = (int16_t)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    frame->stack_top--;
    int32_t value2 = (int32_t)*frame->stack_top;
    frame->stack_top--;
    int32_t value1 = (int32_t)*frame->stack_top;
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] IF_ICMPNE (%d != %d)\n", value1, value2);
    }
    if (value1 != value2) {
        frame->pc += offset;
    } else {
        frame->pc += 3;
    }
    return 0;
}

static int handle_if_icmplt(Frame *frame, const CliOptions *options) {
    int16_t offset = (int16_t)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    frame->stack_top--;
    int32_t value2 = (int32_t)*frame->stack_top;
    frame->stack_top--;
    int32_t value1 = (int32_t)*frame->stack_top;
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] IF_ICMPLT (%d < %d)\n", value1, value2);
    }
    if (value1 < value2) {
        frame->pc += offset;
    } else {
        frame->pc += 3;
    }
    return 0;
}

static int handle_if_icmpge(Frame *frame, const CliOptions *options) {
    int16_t offset = (int16_t)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    frame->stack_top--;
    int32_t value2 = (int32_t)*frame->stack_top;
    frame->stack_top--;
    int32_t value1 = (int32_t)*frame->stack_top;
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] IF_ICMPGE (%d >= %d) offset=%d\n", value1, value2, offset);
    }
    if (value1 >= value2) {
        frame->pc += offset;
    } else {
        frame->pc += 3;
    }
    return 0;
}

static int handle_if_icmpgt(Frame *frame, const CliOptions *options) {
    int16_t offset = (int16_t)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    frame->stack_top--;
    int32_t value2 = (int32_t)*frame->stack_top;
    frame->stack_top--;
    int32_t value1 = (int32_t)*frame->stack_top;
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] IF_ICMPGT (%d > %d)\n", value1, value2);
    }
    if (value1 > value2) {
        frame->pc += offset;
    } else {
        frame->pc += 3;
    }
    return 0;
}

static int handle_if_icmple(Frame *frame, const CliOptions *options) {
    int16_t offset = (int16_t)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    frame->stack_top--;
    int32_t value2 = (int32_t)*frame->stack_top;
    frame->stack_top--;
    int32_t value1 = (int32_t)*frame->stack_top;
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] IF_ICMPLE (%d <= %d)\n", value1, value2);
    }
    if (value1 <= value2) {
        frame->pc += offset;
    } else {
        frame->pc += 3;
    }
    return 0;
}

// 0xA7: GOTO - Salto incondicional
static int handle_goto(Frame *frame, const CliOptions *options) {
    int16_t offset = (int16_t)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] GOTO offset=%d\n", offset);
    }
    frame->pc += offset;
    return 0;
}

// 0xAC: IRETURN - Retorna int
static int handle_ireturn(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) {
        frame->stack_top--;
        int32_t return_value = (int32_t)*frame->stack_top;
        printf("[DEBUG] IRETURN %d\n", return_value);
    }
    return 1; // Sinaliza return
}

// 0xB1: RETURN - Retorna void
static int handle_return(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] RETURN\n");
    }
    return 1; // Sinaliza return
}

// 0xB2: GETSTATIC - Obtém campo estático (simplificado)
static int handle_getstatic(Frame *frame, const CliOptions *options) {
    u2 index = (u2)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] GETSTATIC #%d (stub)\n", index);
    }
    // Simplificação: empilha 0
    *frame->stack_top = 0;
    frame->stack_top++;
    frame->pc += 3;
    return 0;
}

// 0xB3: PUTSTATIC - Define campo estático (simplificado)
static int handle_putstatic(Frame *frame, const CliOptions *options) {
    u2 index = (u2)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] PUTSTATIC #%d (stub)\n", index);
    }
    // Simplificação: remove topo da pilha
    frame->stack_top--;
    frame->pc += 3;
    return 0;
}

// 0xB6: INVOKEVIRTUAL - Invoca método de instância (simplificado)
static int handle_invokevirtual(Frame *frame, const CliOptions *options) {
    u2 index = (u2)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    
    // Tenta resolver o método do constant pool
    const char *method_name = NULL;
    const char *class_name = NULL;
    const char *descriptor = NULL;
    
    if (index < frame->class_file->constant_pool_count) {
        CpInfo *cp_entry = &frame->class_file->constant_pool[index];
        
        if (cp_entry->tag == CONSTANT_Methodref) {
            // Obtém o NameAndType
            u2 name_and_type_index = cp_entry->Ref.name_and_type_index;
            if (name_and_type_index < frame->class_file->constant_pool_count) {
                CpInfo *nat = &frame->class_file->constant_pool[name_and_type_index];
                if (nat->tag == CONSTANT_NameAndType) {
                    method_name = cp_utf8(frame->class_file->constant_pool,
                                         frame->class_file->constant_pool_count,
                                         nat->NameAndType.name_index);
                    descriptor = cp_utf8(frame->class_file->constant_pool,
                                        frame->class_file->constant_pool_count,
                                        nat->NameAndType.descriptor_index);
                }
            }
            
            // Obtém a classe
            u2 class_index = cp_entry->Ref.class_index;
            if (class_index < frame->class_file->constant_pool_count) {
                CpInfo *class_entry = &frame->class_file->constant_pool[class_index];
                if (class_entry->tag == CONSTANT_Class) {
                    class_name = cp_utf8(frame->class_file->constant_pool,
                                        frame->class_file->constant_pool_count,
                                        class_entry->Class.name_index);
                }
            }
        }
    }
    
    // Detecta System.out.println
    if (method_name && class_name && 
        strstr(class_name, "PrintStream") != NULL &&
        strcmp(method_name, "println") == 0) {
        
        if (options->execution_mode == MODE_DEBUG) {
            printf("[DEBUG] INVOKEVIRTUAL PrintStream.println%s\n", descriptor ? descriptor : "");
        }
        
        // Verifica o tipo do argumento pelo descriptor
        if (descriptor) {
            if (strcmp(descriptor, "()V") == 0) {
                // println() sem argumentos - apenas imprime newline
                printf("\n");
                // Desempilha PrintStream object
                frame->stack_top--;
            } else if (strcmp(descriptor, "(Ljava/lang/String;)V") == 0) {
                // Desempilha o argumento String
                frame->stack_top--;
                Slot arg_value = *frame->stack_top;
                // Desempilha PrintStream object
                frame->stack_top--;
                
                // Tenta resolver do constant pool
                const char *str_value = NULL;
                if (arg_value < frame->class_file->constant_pool_count) {
                    CpInfo *utf8_entry = &frame->class_file->constant_pool[arg_value];
                    if (utf8_entry->tag == CONSTANT_Utf8) {
                        str_value = utf8_entry->Utf8.bytes;
                    }
                }
                if (str_value) {
                    printf("%s\n", str_value);
                } else {
                    printf("[String reference: %u]\n", arg_value);
                }
            } else if (strcmp(descriptor, "(I)V") == 0) {
                // Desempilha argumento int
                frame->stack_top--;
                Slot arg_value = *frame->stack_top;
                // Desempilha PrintStream object
                frame->stack_top--;
                printf("%d\n", (int32_t)arg_value);
            } else if (strcmp(descriptor, "(J)V") == 0) {
                // Desempilha argumento long (2 slots)
                frame->stack_top--;
                Slot arg_high = *frame->stack_top;
                frame->stack_top--;
                Slot arg_low = *frame->stack_top;
                // Desempilha PrintStream object
                frame->stack_top--;
                long long value = ((long long)arg_high << 32) | arg_low;
                printf("%lld\n", value);
            } else if (strcmp(descriptor, "(F)V") == 0) {
                // Desempilha argumento float
                frame->stack_top--;
                Slot arg_value = *frame->stack_top;
                // Desempilha PrintStream object
                frame->stack_top--;
                printf("%f\n", *(float*)&arg_value);
            } else if (strcmp(descriptor, "(D)V") == 0) {
                // Desempilha argumento double (2 slots)
                frame->stack_top--;
                Slot arg_high = *frame->stack_top;
                frame->stack_top--;
                Slot arg_low = *frame->stack_top;
                // Desempilha PrintStream object
                frame->stack_top--;
                double value;
                uint64_t bits = ((uint64_t)arg_high << 32) | arg_low;
                memcpy(&value, &bits, sizeof(double));
                printf("%f\n", value);
            } else {
                // Tipo desconhecido - desempilha argumento e objeto
                frame->stack_top--;
                Slot arg_value = *frame->stack_top;
                frame->stack_top--;
                printf("[println: %u]\n", arg_value);
            }
        } else {
            // Descriptor não disponível - assume 1 argumento
            frame->stack_top--;
            Slot arg_value = *frame->stack_top;
            frame->stack_top--;
            printf("[println: %u]\n", arg_value);
        }
        
        frame->pc += 3;
        return 0;
    }
    
    // Método genérico não implementado - precisa parsear descriptor para contar args
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] INVOKEVIRTUAL #%d ", index);
        if (method_name && class_name) {
            printf("%s.%s%s ", class_name, method_name, descriptor ? descriptor : "");
        }
        printf("(stub - método não executado)\n");
    }
    
    // Conta argumentos do descriptor para desempilhar corretamente
    int arg_count = 0;
    if (descriptor) {
        const char *p = descriptor + 1;  // Pula '('
        while (*p && *p != ')') {
            if (*p == 'L') {
                // Objeto: conta 1 arg
                arg_count++;
                while (*p && *p != ';') p++;
            } else if (*p == '[') {
                // Array: conta 1 arg
                arg_count++;
                p++;
                if (*p == 'L') {
                    while (*p && *p != ';') p++;
                }
            } else if (*p == 'J' || *p == 'D') {
                // Long/Double: 2 slots
                arg_count += 2;
            } else {
                // Tipo primitivo: 1 slot
                arg_count++;
            }
            if (*p) p++;
        }
    }
    
    // Desempilha argumentos
    frame->stack_top -= arg_count;
    
    // Desempilha referência do objeto
    frame->stack_top--;
    
    frame->pc += 3;
    return 0;
}

// 0xB7: INVOKESPECIAL - Invoca método de inicialização (simplificado)
static int handle_invokespecial(Frame *frame, const CliOptions *options) {
    u2 index = (u2)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] INVOKESPECIAL #%d (stub - construtor/método não executado)\n", index);
    }
    // Simplificação: remove referência do objeto
    frame->stack_top--;
    frame->pc += 3;
    return 0;
}

// 0xB8: INVOKESTATIC - Invoca método estático (simplificado)
static int handle_invokestatic(Frame *frame, const CliOptions *options) {
    u2 index = (u2)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] INVOKESTATIC #%d (stub - método não executado)\n", index);
    }
    // Simplificação: não executa o método
    frame->pc += 3;
    return 0;
}

// 0xB9: INVOKEINTERFACE - Invoca método de interface
static int handle_invokeinterface(Frame *frame, const CliOptions *options) {
    u2 index = (u2)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    u1 count = *(frame->pc + 3);  // número de argumentos
    // byte 4 é sempre 0
    
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] INVOKEINTERFACE #%d count=%d (stub)\n", index, count);
    }
    
    // Simplificação: remove argumentos e referência do objeto
    // count inclui 'this', então removemos count slots
    for (int i = 0; i < count; i++) {
        frame->stack_top--;
    }
    
    frame->pc += 5;  // invokeinterface tem 5 bytes
    return 0;
}

// 0xAA: TABLESWITCH - Switch com tabela de saltos
static int handle_tableswitch(Frame *frame, const CliOptions *options) {
    u1 *start_pc = frame->pc;
    frame->pc++; // Pula o opcode
    
    // Alinhamento: padding para múltiplo de 4
    while (((frame->pc - start_pc) % 4) != 0) {
        frame->pc++;
    }
    
    // Lê default offset (4 bytes)
    int32_t default_offset = (int32_t)(
        (*(frame->pc) << 24) | 
        (*(frame->pc + 1) << 16) | 
        (*(frame->pc + 2) << 8) | 
        *(frame->pc + 3)
    );
    frame->pc += 4;
    
    // Lê low (4 bytes)
    int32_t low = (int32_t)(
        (*(frame->pc) << 24) | 
        (*(frame->pc + 1) << 16) | 
        (*(frame->pc + 2) << 8) | 
        *(frame->pc + 3)
    );
    frame->pc += 4;
    
    // Lê high (4 bytes)
    int32_t high = (int32_t)(
        (*(frame->pc) << 24) | 
        (*(frame->pc + 1) << 16) | 
        (*(frame->pc + 2) << 8) | 
        *(frame->pc + 3)
    );
    frame->pc += 4;
    
    // Desempilha o índice
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] TABLESWITCH index=%d, low=%d, high=%d, default=%d\n", 
               index, low, high, default_offset);
    }
    
    // Verifica se o índice está no range
    if (index < low || index > high) {
        // Usa o offset default
        frame->pc = start_pc + default_offset;
    } else {
        // Calcula a posição na tabela
        int32_t table_index = index - low;
        u1 *offset_ptr = frame->pc + (table_index * 4);
        
        // Lê o offset da tabela
        int32_t offset = (int32_t)(
            (*offset_ptr << 24) | 
            (*(offset_ptr + 1) << 16) | 
            (*(offset_ptr + 2) << 8) | 
            *(offset_ptr + 3)
        );
        
        // Salta para o offset
        frame->pc = start_pc + offset;
    }
    
    return 0;
}

// 0xBB: NEW - Cria novo objeto
static int handle_new(Frame *frame, const CliOptions *options) {
    u2 index = (u2)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] NEW #%d\n", index);
    }
    
    // Simplificação: cria objeto com 10 campos (ajustar conforme necessário)
    ObjectRef obj = jvm_heap_new_object(frame->class_file, 10);
    
    // Empilha a referência do objeto
    *frame->stack_top = (StackValue)(uintptr_t)obj;
    frame->stack_top++;
    
    frame->pc += 3;
    return 0;
}

// 0xBC: NEWARRAY - Cria novo array primitivo
static int handle_newarray(Frame *frame, const CliOptions *options) {
    u1 atype = *(frame->pc + 1);
    
    // Desempilha o tamanho
    frame->stack_top--;
    int32_t count = (int32_t)*frame->stack_top;
    
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] NEWARRAY type=%d, count=%d\n", atype, count);
    }
    
    if (count < 0) {
        fprintf(stderr, "Erro: Tamanho de array negativo\n");
        return -1;
    }
    
    // Cria o array
    ObjectRef array = jvm_heap_new_array(atype, (u4)count);
    
    // Empilha a referência do array
    *frame->stack_top = (StackValue)(uintptr_t)array;
    frame->stack_top++;
    
    frame->pc += 2;
    return 0;
}

// 0xB4: GETFIELD - Obtém campo de objeto
static int handle_getfield(Frame *frame, const CliOptions *options) {
    u2 index = (u2)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    
    // Desempilha a referência do objeto
    frame->stack_top--;
    ObjectRef obj = (ObjectRef)(uintptr_t)*frame->stack_top;
    
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] GETFIELD #%d\n", index);
    }
    
    if (!obj) {
        fprintf(stderr, "Erro: NullPointerException em GETFIELD\n");
        return -1;
    }
    
    // Simplificação: usa index % 10 como offset
    u4 offset = index % 10;
    StackValue value = jvm_heap_getfield(obj, offset);
    
    // Empilha o valor
    *frame->stack_top = value;
    frame->stack_top++;
    
    frame->pc += 3;
    return 0;
}

// 0xB5: PUTFIELD - Define campo de objeto
static int handle_putfield(Frame *frame, const CliOptions *options) {
    u2 index = (u2)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    
    // Desempilha o valor
    frame->stack_top--;
    StackValue value = *frame->stack_top;
    
    // Desempilha a referência do objeto
    frame->stack_top--;
    ObjectRef obj = (ObjectRef)(uintptr_t)*frame->stack_top;
    
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] PUTFIELD #%d\n", index);
    }
    
    if (!obj) {
        fprintf(stderr, "Erro: NullPointerException em PUTFIELD\n");
        return -1;
    }
    
    // Simplificação: usa index % 10 como offset
    u4 offset = index % 10;
    jvm_heap_putfield(obj, offset, value);
    
    frame->pc += 3;
    return 0;
}

// 0xB0: ARETURN - Retorna referência de objeto
static int handle_areturn(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) {
        frame->stack_top--;
        ObjectRef return_value = (ObjectRef)(uintptr_t)*frame->stack_top;
        printf("[DEBUG] ARETURN (object reference: %p)\n", (void*)return_value);
    }
    return 1; // Sinaliza return
}

// ====================================================================
// OPCODES DE ARRAY
// ====================================================================

// 0x19: ALOAD - Carrega referência de variável local
static int handle_aload(Frame *frame, const CliOptions *options) {
    u1 index = *(frame->pc + 1);
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] ALOAD %d\n", index);
    }
    *frame->stack_top = frame->local_vars[index];
    frame->stack_top++;
    frame->pc += 2;
    return 0;
}

// 0x2A-0x2D: ALOAD_<n> - Carrega referência de variável local n
static int handle_aload_0(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ALOAD_0\n");
    *frame->stack_top = frame->local_vars[0];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_aload_1(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ALOAD_1\n");
    *frame->stack_top = frame->local_vars[1];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_aload_2(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ALOAD_2\n");
    *frame->stack_top = frame->local_vars[2];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

static int handle_aload_3(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ALOAD_3\n");
    *frame->stack_top = frame->local_vars[3];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x3A: ASTORE - Armazena referência em variável local
static int handle_astore(Frame *frame, const CliOptions *options) {
    u1 index = *(frame->pc + 1);
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] ASTORE %d\n", index);
    }
    frame->stack_top--;
    frame->local_vars[index] = *frame->stack_top;
    frame->pc += 2;
    return 0;
}

// 0x4B-0x4E: ASTORE_<n> - Armazena referência em variável local n
static int handle_astore_0(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ASTORE_0\n");
    frame->stack_top--;
    frame->local_vars[0] = *frame->stack_top;
    frame->pc += 1;
    return 0;
}

static int handle_astore_1(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ASTORE_1\n");
    frame->stack_top--;
    frame->local_vars[1] = *frame->stack_top;
    frame->pc += 1;
    return 0;
}

static int handle_astore_2(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ASTORE_2\n");
    frame->stack_top--;
    frame->local_vars[2] = *frame->stack_top;
    frame->pc += 1;
    return 0;
}

static int handle_astore_3(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ASTORE_3\n");
    frame->stack_top--;
    frame->local_vars[3] = *frame->stack_top;
    frame->pc += 1;
    return 0;
}

// 0x32: AALOAD - Carrega elemento de array de referências
static int handle_aaload(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] AALOAD\n");
    
    // Desempilha índice
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    
    // Desempilha referência do array
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em AALOAD\n");
        return -1;
    }
    
    if (index < 0 || (u4)index >= arrayref->length) {
        fprintf(stderr, "Erro: ArrayIndexOutOfBoundsException: %d (length=%d)\n", index, arrayref->length);
        return -1;
    }
    
    // Empilha o elemento
    *frame->stack_top = arrayref->data[index];
    frame->stack_top++;
    
    frame->pc += 1;
    return 0;
}

// 0x53: AASTORE - Armazena em elemento de array de referências
static int handle_aastore(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] AASTORE\n");
    
    // Desempilha valor
    frame->stack_top--;
    Slot value = *frame->stack_top;
    
    // Desempilha índice
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    
    // Desempilha referência do array
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em AASTORE\n");
        return -1;
    }
    
    if (index < 0 || (u4)index >= arrayref->length) {
        fprintf(stderr, "Erro: ArrayIndexOutOfBoundsException: %d\n", index);
        return -1;
    }
    
    // Armazena o valor
    arrayref->data[index] = value;
    
    frame->pc += 1;
    return 0;
}

// 0x2E: IALOAD - Carrega int de array
static int handle_iaload(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] IALOAD\n");
    
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em IALOAD\n");
        return -1;
    }
    
    if (index < 0 || (u4)index >= arrayref->length) {
        fprintf(stderr, "Erro: ArrayIndexOutOfBoundsException\n");
        return -1;
    }
    
    *frame->stack_top = arrayref->data[index];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x2F: LALOAD - Carrega long de array (64 bits = 2 slots)
static int handle_laload(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LALOAD\n");
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em LALOAD\n");
        return -1;
    }
    if (index < 0 || (u4)index >= arrayref->length) {
        fprintf(stderr, "Erro: ArrayIndexOutOfBoundsException\n");
        return -1;
    }
    // Long ocupa 2 slots
    int64_t value = (int64_t)arrayref->data[index];
    *frame->stack_top = (Slot)(value & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(value >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x30: FALOAD - Carrega float de array
static int handle_faload(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] FALOAD\n");
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em FALOAD\n");
        return -1;
    }
    if (index < 0 || (u4)index >= arrayref->length) {
        fprintf(stderr, "Erro: ArrayIndexOutOfBoundsException\n");
        return -1;
    }
    *frame->stack_top = arrayref->data[index];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x31: DALOAD - Carrega double de array (64 bits = 2 slots)
static int handle_daload(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DALOAD\n");
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em DALOAD\n");
        return -1;
    }
    if (index < 0 || (u4)index >= arrayref->length) {
        fprintf(stderr, "Erro: ArrayIndexOutOfBoundsException\n");
        return -1;
    }
    // Double ocupa 2 slots
    uint64_t value = (uint64_t)arrayref->data[index];
    *frame->stack_top = (Slot)(value & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(value >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x4F: IASTORE - Armazena int em array
static int handle_iastore(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] IASTORE\n");
    
    frame->stack_top--;
    int32_t value = (int32_t)*frame->stack_top;
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em IASTORE\n");
        return -1;
    }
    
    if (index < 0 || (u4)index >= arrayref->length) {
        fprintf(stderr, "Erro: ArrayIndexOutOfBoundsException\n");
        return -1;
    }
    
    arrayref->data[index] = value;
    frame->pc += 1;
    return 0;
}

// 0x33: BALOAD - Carrega byte/boolean de array
static int handle_baload(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] BALOAD\n");
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em BALOAD\n");
        return -1;
    }
    if (index < 0 || (u4)index >= arrayref->length) {
        fprintf(stderr, "Erro: ArrayIndexOutOfBoundsException\n");
        return -1;
    }
    *frame->stack_top = (Slot)(int8_t)arrayref->data[index];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x34: CALOAD - Carrega char de array
static int handle_caload(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] CALOAD\n");
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em CALOAD\n");
        return -1;
    }
    if (index < 0 || (u4)index >= arrayref->length) {
        fprintf(stderr, "Erro: ArrayIndexOutOfBoundsException\n");
        return -1;
    }
    *frame->stack_top = (Slot)(uint16_t)arrayref->data[index];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x35: SALOAD - Carrega short de array
static int handle_saload(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] SALOAD\n");
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em SALOAD\n");
        return -1;
    }
    if (index < 0 || (u4)index >= arrayref->length) {
        fprintf(stderr, "Erro: ArrayIndexOutOfBoundsException\n");
        return -1;
    }
    *frame->stack_top = (Slot)(int16_t)arrayref->data[index];
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x54: BASTORE - Armazena byte/boolean em array
static int handle_bastore(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] BASTORE\n");
    frame->stack_top--;
    int32_t value = (int32_t)*frame->stack_top;
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em BASTORE\n");
        return -1;
    }
    if (index < 0 || (u4)index >= arrayref->length) {
        fprintf(stderr, "Erro: ArrayIndexOutOfBoundsException\n");
        return -1;
    }
    arrayref->data[index] = (Slot)(int8_t)value;
    frame->pc += 1;
    return 0;
}

// 0x55: CASTORE - Armazena char em array
static int handle_castore(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] CASTORE\n");
    frame->stack_top--;
    int32_t value = (int32_t)*frame->stack_top;
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em CASTORE\n");
        return -1;
    }
    if (index < 0 || (u4)index >= arrayref->length) {
        fprintf(stderr, "Erro: ArrayIndexOutOfBoundsException\n");
        return -1;
    }
    arrayref->data[index] = (Slot)(uint16_t)value;
    frame->pc += 1;
    return 0;
}

// 0x56: SASTORE - Armazena short em array
static int handle_sastore(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] SASTORE\n");
    frame->stack_top--;
    int32_t value = (int32_t)*frame->stack_top;
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em SASTORE\n");
        return -1;
    }
    if (index < 0 || (u4)index >= arrayref->length) {
        fprintf(stderr, "Erro: ArrayIndexOutOfBoundsException\n");
        return -1;
    }
    arrayref->data[index] = (Slot)(int16_t)value;
    frame->pc += 1;
    return 0;
}

// 0x50: LASTORE - Armazena long em array (64 bits = 2 slots)
static int handle_lastore(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LASTORE\n");
    frame->stack_top--;
    u4 high = *frame->stack_top;
    frame->stack_top--;
    u4 low = *frame->stack_top;
    int64_t value = ((int64_t)high << 32) | low;
    
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em LASTORE\n");
        return -1;
    }
    if (index < 0 || (u4)index >= arrayref->length) {
        fprintf(stderr, "Erro: ArrayIndexOutOfBoundsException\n");
        return -1;
    }
    
    // Armazena como 64 bits (pode precisar de 2 slots)
    arrayref->data[index] = (Slot)value;
    frame->pc += 1;
    return 0;
}

// 0x51: FASTORE - Armazena float em array
static int handle_fastore(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] FASTORE\n");
    frame->stack_top--;
    Slot value = *frame->stack_top;
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em FASTORE\n");
        return -1;
    }
    if (index < 0 || (u4)index >= arrayref->length) {
        fprintf(stderr, "Erro: ArrayIndexOutOfBoundsException\n");
        return -1;
    }
    arrayref->data[index] = value;
    frame->pc += 1;
    return 0;
}

// 0x52: DASTORE - Armazena double em array (64 bits = 2 slots)
static int handle_dastore(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DASTORE\n");
    frame->stack_top--;
    u4 high = *frame->stack_top;
    frame->stack_top--;
    u4 low = *frame->stack_top;
    
    union {
        uint64_t l;
        double d;
    } u;
    u.l = ((uint64_t)high << 32) | low;
    
    frame->stack_top--;
    int32_t index = (int32_t)*frame->stack_top;
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em DASTORE\n");
        return -1;
    }
    if (index < 0 || (u4)index >= arrayref->length) {
        fprintf(stderr, "Erro: ArrayIndexOutOfBoundsException\n");
        return -1;
    }
    
    // Armazena o double (via Slot, pode precisar cast especial)
    arrayref->data[index] = (Slot)u.l;
    frame->pc += 1;
    return 0;
}

// 0xBE: ARRAYLENGTH - Obtém comprimento de array
static int handle_arraylength(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] ARRAYLENGTH\n");
    
    frame->stack_top--;
    Array *arrayref = (Array*)(uintptr_t)*frame->stack_top;
    
    if (!arrayref) {
        fprintf(stderr, "Erro: NullPointerException em ARRAYLENGTH\n");
        return -1;
    }
    
    *frame->stack_top = (Slot)arrayref->length;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0xBD: ANEWARRAY - Cria array de referências
static int handle_anewarray(Frame *frame, const CliOptions *options) {
    u2 index = (u2)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    
    frame->stack_top--;
    int32_t count = (int32_t)*frame->stack_top;
    
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] ANEWARRAY #%d count=%d\n", index, count);
    }
    
    if (count < 0) {
        fprintf(stderr, "Erro: NegativeArraySizeException\n");
        return -1;
    }
    
    // Cria array de referências (tipo 0 = referência)
    Array *arrayref = (Array*)jvm_heap_new_array(0, (u4)count);
    if (!arrayref) {
        fprintf(stderr, "Erro: OutOfMemoryError ao criar array\n");
        return -1;
    }
    
    *frame->stack_top = (Slot)(uintptr_t)arrayref;
    frame->stack_top++;
    frame->pc += 3;
    return 0;
}

// 0xC5: MULTIANEWARRAY - Cria array multidimensional
static int handle_multianewarray(Frame *frame, const CliOptions *options) {
    u2 index = (u2)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    u1 dimensions = *(frame->pc + 3);
    
    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] MULTIANEWARRAY #%d dimensions=%d\n", index, dimensions);
    }
    
    // Desempilha as dimensões
    int32_t counts[255];
    for (int i = dimensions - 1; i >= 0; i--) {
        frame->stack_top--;
        counts[i] = (int32_t)*frame->stack_top;
        if (counts[i] < 0) {
            fprintf(stderr, "Erro: NegativeArraySizeException\n");
            return -1;
        }
    }
    
    // Cria array principal (primeira dimensão)
    Array *arrayref = (Array*)jvm_heap_new_array(0, (u4)counts[0]);
    if (!arrayref) {
        fprintf(stderr, "Erro: OutOfMemoryError\n");
        return -1;
    }
    
    // Se for multidimensional (dimensions > 1), inicializa sub-arrays
    if (dimensions > 1 && counts[0] > 0) {
        for (u4 i = 0; i < arrayref->length; i++) {
            Array *subarray = (Array*)jvm_heap_new_array(0, (u4)counts[1]);
            if (!subarray) {
                fprintf(stderr, "Erro: OutOfMemoryError ao criar sub-array\n");
                return -1;
            }
            arrayref->data[i] = (Slot)(uintptr_t)subarray;
        }
    }
    
    *frame->stack_top = (Slot)(uintptr_t)arrayref;
    frame->stack_top++;
    frame->pc += 4;
    return 0;
}

// ====================================================================
// OPCODES DE DOUBLE/LONG
// ====================================================================

// 0x09: LCONST_0 - Push long 0
static int handle_lconst_0(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LCONST_0\n");
    *frame->stack_top = 0; // low bytes
    frame->stack_top++;
    *frame->stack_top = 0; // high bytes
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x0A: LCONST_1 - Push long 1
static int handle_lconst_1(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] LCONST_1\n");
    *frame->stack_top = 1; // low bytes
    frame->stack_top++;
    *frame->stack_top = 0; // high bytes
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x0B: FCONST_0 - Push float 0.0
static int handle_fconst_0(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] FCONST_0\n");
    union { float f; uint32_t i; } u;
    u.f = 0.0f;
    *frame->stack_top = (Slot)u.i;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x0C: FCONST_1 - Push float 1.0
static int handle_fconst_1(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] FCONST_1\n");
    union { float f; uint32_t i; } u;
    u.f = 1.0f;
    *frame->stack_top = (Slot)u.i;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x0D: FCONST_2 - Push float 2.0
static int handle_fconst_2(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] FCONST_2\n");
    union { float f; uint32_t i; } u;
    u.f = 2.0f;
    *frame->stack_top = (Slot)u.i;
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x0E: DCONST_0 - Push double 0.0
static int handle_dconst_0(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DCONST_0\n");
    // Double ocupa 2 slots (64 bits)
    *frame->stack_top = 0; // Low word
    frame->stack_top++;
    *frame->stack_top = 0; // High word
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x0F: DCONST_1 - Push double 1.0
static int handle_dconst_1(Frame *frame, const CliOptions *options) {
    if (options->execution_mode == MODE_DEBUG) printf("[DEBUG] DCONST_1\n");
    // Representação simplificada de 1.0 em dois slots
    union { double d; uint64_t l; } u;
    u.d = 1.0;
    *frame->stack_top = (Slot)(u.l & 0xFFFFFFFF);
    frame->stack_top++;
    *frame->stack_top = (Slot)(u.l >> 32);
    frame->stack_top++;
    frame->pc += 1;
    return 0;
}

// 0x14: LDC2_W - Load double/long from constant pool
static int handle_ldc2_w(Frame *frame, const CliOptions *options) {
    u2 index = (u2)((*(frame->pc + 1) << 8) | *(frame->pc + 2));
    
    if (index >= frame->class_file->constant_pool_count) {
        fprintf(stderr, "Erro: LDC2_W index %d fora do constant pool\n", index);
        return -1;
    }
    
    CpInfo *cp_entry = &frame->class_file->constant_pool[index];
    
    if (cp_entry->tag == CONSTANT_Long) {
        // Long: 64 bits = 2 slots (low first, high second na pilha JVM)
        u4 high_bytes = cp_entry->LongDouble.high_bytes;
        u4 low_bytes = cp_entry->LongDouble.low_bytes;
        int64_t value = ((int64_t)high_bytes << 32) | low_bytes;
        
        if (options->execution_mode == MODE_DEBUG) {
            printf("[DEBUG] LDC2_W #%d Long=%lld\n", index, (long long)value);
        }
        
        *frame->stack_top = (Slot)(value & 0xFFFFFFFF);
        frame->stack_top++;
        *frame->stack_top = (Slot)(value >> 32);
        frame->stack_top++;
        
    } else if (cp_entry->tag == CONSTANT_Double) {
        // Double: 64 bits = 2 slots
        u4 high_bytes = cp_entry->LongDouble.high_bytes;
        u4 low_bytes = cp_entry->LongDouble.low_bytes;
        
        union {
            uint64_t l;
            double d;
        } u;
        u.l = ((uint64_t)high_bytes << 32) | low_bytes;
        
        if (options->execution_mode == MODE_DEBUG) {
            printf("[DEBUG] LDC2_W #%d Double=%f\n", index, u.d);
        }
        
        *frame->stack_top = (Slot)(u.l & 0xFFFFFFFF);
        frame->stack_top++;
        *frame->stack_top = (Slot)(u.l >> 32);
        frame->stack_top++;
        
    } else {
        fprintf(stderr, "Erro: LDC2_W esperava Long ou Double, obteve tag %d\n", cp_entry->tag);
        return -1;
    }
    
    frame->pc += 3;
    return 0;
}

/*
 * ====================================================================
 * DISPATCH TABLE - Tabela de Ponteiros de Função (256 opcodes)
 * ====================================================================
 * Esta abordagem substitui grandes estruturas switch para melhor
 * performance e modularidade.
 */

OpcodeHandler opcode_handlers[256];

/**
 * @brief Inicializa a Dispatch Table com todos os manipuladores.
 * 
 * Mapeia cada opcode (0x00 a 0xFF) para sua função correspondente.
 */
void init_opcode_handlers() {
    // 1. Inicializa todos com o manipulador não implementado
    for (int i = 0; i < 256; i++) {
        opcode_handlers[i] = handle_unimplemented;
    }

    // 2. Atribui manipuladores implementados
    opcode_handlers[0x00] = handle_nop;
    opcode_handlers[0x01] = handle_aconst_null;
    opcode_handlers[0x02] = handle_iconst_m1;
    opcode_handlers[0x03] = handle_iconst_0;
    opcode_handlers[0x04] = handle_iconst_1;
    opcode_handlers[0x05] = handle_iconst_2;
    opcode_handlers[0x06] = handle_iconst_3;
    opcode_handlers[0x07] = handle_iconst_4;
    opcode_handlers[0x08] = handle_iconst_5;
    opcode_handlers[0x09] = handle_lconst_0;
    opcode_handlers[0x0A] = handle_lconst_1;
    opcode_handlers[0x0B] = handle_fconst_0;
    opcode_handlers[0x0C] = handle_fconst_1;
    opcode_handlers[0x0D] = handle_fconst_2;
    opcode_handlers[0x0E] = handle_dconst_0;
    opcode_handlers[0x0F] = handle_dconst_1;
    opcode_handlers[0x10] = handle_bipush;
    opcode_handlers[0x11] = handle_sipush;
    opcode_handlers[0x12] = handle_ldc;
    opcode_handlers[0x14] = handle_ldc2_w;
    opcode_handlers[0x15] = handle_iload;
    opcode_handlers[0x16] = handle_lload;
    opcode_handlers[0x18] = handle_dload;
    opcode_handlers[0x19] = handle_aload;
    opcode_handlers[0x1A] = handle_iload_0;
    opcode_handlers[0x1B] = handle_iload_1;
    opcode_handlers[0x1C] = handle_iload_2;
    opcode_handlers[0x1D] = handle_iload_3;
    opcode_handlers[0x1E] = handle_lload_0;
    opcode_handlers[0x1F] = handle_lload_1;
    opcode_handlers[0x20] = handle_lload_2;
    opcode_handlers[0x21] = handle_lload_3;
    opcode_handlers[0x26] = handle_dload_0;
    opcode_handlers[0x27] = handle_dload_1;
    opcode_handlers[0x28] = handle_dload_2;
    opcode_handlers[0x29] = handle_dload_3;
    opcode_handlers[0x2A] = handle_aload_0;
    opcode_handlers[0x2B] = handle_aload_1;
    opcode_handlers[0x2C] = handle_aload_2;
    opcode_handlers[0x2D] = handle_aload_3;
    opcode_handlers[0x2E] = handle_iaload;
    opcode_handlers[0x2F] = handle_laload;
    opcode_handlers[0x30] = handle_faload;
    opcode_handlers[0x31] = handle_daload;
    opcode_handlers[0x32] = handle_aaload;
    opcode_handlers[0x33] = handle_baload;
    opcode_handlers[0x34] = handle_caload;
    opcode_handlers[0x35] = handle_saload;
    opcode_handlers[0x36] = handle_istore;
    opcode_handlers[0x37] = handle_lstore;
    opcode_handlers[0x39] = handle_dstore;
    opcode_handlers[0x3A] = handle_astore;
    opcode_handlers[0x3B] = handle_istore_0;
    opcode_handlers[0x3C] = handle_istore_1;
    opcode_handlers[0x3D] = handle_istore_2;
    opcode_handlers[0x3E] = handle_istore_3;
    opcode_handlers[0x3F] = handle_lstore_0;
    opcode_handlers[0x40] = handle_lstore_1;
    opcode_handlers[0x41] = handle_lstore_2;
    opcode_handlers[0x42] = handle_lstore_3;
    opcode_handlers[0x47] = handle_dstore_0;
    opcode_handlers[0x48] = handle_dstore_1;
    opcode_handlers[0x49] = handle_dstore_2;
    opcode_handlers[0x4A] = handle_dstore_3;
    opcode_handlers[0x4B] = handle_astore_0;
    opcode_handlers[0x4C] = handle_astore_1;
    opcode_handlers[0x4D] = handle_astore_2;
    opcode_handlers[0x4E] = handle_astore_3;
    opcode_handlers[0x4F] = handle_iastore;
    opcode_handlers[0x50] = handle_lastore;
    opcode_handlers[0x51] = handle_fastore;
    opcode_handlers[0x52] = handle_dastore;
    opcode_handlers[0x53] = handle_aastore;
    opcode_handlers[0x54] = handle_bastore;
    opcode_handlers[0x55] = handle_castore;
    opcode_handlers[0x56] = handle_sastore;
    opcode_handlers[0x57] = handle_pop;
    opcode_handlers[0x59] = handle_dup;
    opcode_handlers[0x5C] = handle_dup2;
    opcode_handlers[0x60] = handle_iadd;
    opcode_handlers[0x61] = handle_ladd;
    opcode_handlers[0x62] = handle_fadd;
    opcode_handlers[0x63] = handle_dadd;
    opcode_handlers[0x64] = handle_isub;
    opcode_handlers[0x65] = handle_lsub;
    opcode_handlers[0x66] = handle_fsub;
    opcode_handlers[0x67] = handle_dsub;
    opcode_handlers[0x68] = handle_imul;
    opcode_handlers[0x69] = handle_lmul;
    opcode_handlers[0x6A] = handle_fmul;
    opcode_handlers[0x6B] = handle_dmul;
    opcode_handlers[0x6C] = handle_idiv;
    opcode_handlers[0x6D] = handle_ldiv;
    opcode_handlers[0x6E] = handle_fdiv;
    opcode_handlers[0x6F] = handle_ddiv;
    opcode_handlers[0x70] = handle_irem;
    opcode_handlers[0x71] = handle_lrem;
    opcode_handlers[0x72] = handle_frem;
    opcode_handlers[0x73] = handle_drem;
    opcode_handlers[0x74] = handle_ineg;
    opcode_handlers[0x75] = handle_lneg;
    opcode_handlers[0x76] = handle_fneg;
    opcode_handlers[0x77] = handle_dneg;
    opcode_handlers[0x84] = handle_iinc;
    opcode_handlers[0x85] = handle_i2l;
    opcode_handlers[0x86] = handle_i2f;
    opcode_handlers[0x87] = handle_i2d;
    opcode_handlers[0x88] = handle_l2f;
    opcode_handlers[0x89] = handle_l2d;
    opcode_handlers[0x8A] = handle_f2i;
    opcode_handlers[0x8B] = handle_f2d;
    opcode_handlers[0x8C] = handle_f2l;
    opcode_handlers[0x8E] = handle_d2i;
    opcode_handlers[0x8F] = handle_d2l;
    opcode_handlers[0x90] = handle_d2f;
    opcode_handlers[0x91] = handle_i2b;
    opcode_handlers[0x92] = handle_i2c;
    opcode_handlers[0x93] = handle_i2s;
    opcode_handlers[0x94] = handle_lcmp;
    opcode_handlers[0x95] = handle_fcmpl;
    opcode_handlers[0x96] = handle_fcmpg;
    opcode_handlers[0x97] = handle_dcmpl;
    opcode_handlers[0x98] = handle_dcmpg;
    opcode_handlers[0x99] = handle_ifeq;
    opcode_handlers[0x9A] = handle_ifne;
    opcode_handlers[0x9B] = handle_iflt;
    opcode_handlers[0x9C] = handle_ifge;
    opcode_handlers[0x9D] = handle_ifgt;
    opcode_handlers[0x9E] = handle_ifle;
    opcode_handlers[0x9F] = handle_if_icmpeq;
    opcode_handlers[0xA0] = handle_if_icmpne;
    opcode_handlers[0xA1] = handle_if_icmplt;
    opcode_handlers[0xA2] = handle_if_icmpge;
    opcode_handlers[0xA3] = handle_if_icmpgt;
    opcode_handlers[0xA4] = handle_if_icmple;
    opcode_handlers[0xA7] = handle_goto;
    opcode_handlers[0xAA] = handle_tableswitch;
    opcode_handlers[0xAC] = handle_ireturn;
    opcode_handlers[0xB0] = handle_areturn;
    opcode_handlers[0xB1] = handle_return;
    opcode_handlers[0xB2] = handle_getstatic;
    opcode_handlers[0xB3] = handle_putstatic;
    opcode_handlers[0xB4] = handle_getfield;
    opcode_handlers[0xB5] = handle_putfield;
    opcode_handlers[0xB6] = handle_invokevirtual;
    opcode_handlers[0xB7] = handle_invokespecial;
    opcode_handlers[0xB8] = handle_invokestatic;
    opcode_handlers[0xB9] = handle_invokeinterface;
    opcode_handlers[0xBB] = handle_new;
    opcode_handlers[0xBC] = handle_newarray;
    opcode_handlers[0xBD] = handle_anewarray;
    opcode_handlers[0xBE] = handle_arraylength;
    opcode_handlers[0xC5] = handle_multianewarray;
}

/*
 * ====================================================================
 * FUNÇÃO PRINCIPAL DE EXECUÇÃO
 * ====================================================================
 */

/**
 * @brief Executa o método main da classe carregada.
 * 
 * Esta função implementa o interpretador principal da JVM:
 * 1. Busca o método main
 * 2. Obtém o Code Attribute
 * 3. Cria o Frame de execução
 * 4. Loop de execução usando a Dispatch Table
 * 5. Limpeza de memória
 */
int execute_main_method(ClassFile *class_file, const CliOptions *options) {
    if (!class_file || !options) {
        fprintf(stderr, "Erro: Parâmetros inválidos para execute_main_method.\n");
        return 1;
    }

    if (options->execution_mode == MODE_DEBUG) {
        printf("\n[DEBUG] ========== INICIANDO EXECUÇÃO ==========\n");
    }

    // 1. Buscar o método main (public static void main(String[]))
    MethodInfo *main_method = find_method(class_file, "main", "([Ljava/lang/String;)V");
    
    if (!main_method) {
        fprintf(stderr, "Erro: Método 'main' não encontrado.\n");
        fprintf(stderr, "Esperado: public static void main(String[])\n");
        return 1;
    }

    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] Método 'main' encontrado.\n");
    }

    // 2. Obter o Code Attribute do método
    const CodeAttribute *code_attr = find_code_attribute(class_file, main_method);
    if (!code_attr) {
        fprintf(stderr, "Erro: Code Attribute não encontrado para o método main.\n");
        return 1;
    }

    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] Code Attribute: max_stack=%d, max_locals=%d, code_length=%d\n",
               code_attr->max_stack, code_attr->max_locals, code_attr->code_length);
    }

    // 3. Criar o Frame de Execução
    Frame *frame = frame_new(class_file, main_method, 
                            code_attr->max_locals, code_attr->max_stack);
    if (!frame) {
        fprintf(stderr, "Erro: Falha ao criar o Frame de Execução.\n");
        free_code_attribute((CodeAttribute*)code_attr);
        return 1;
    }

    // 4. Inicializar o Program Counter
    frame->pc = code_attr->code;
    u1 *code_end = code_attr->code + code_attr->code_length;

    // 5. Inicializar a Dispatch Table
    init_opcode_handlers();

    if (options->execution_mode == MODE_DEBUG) {
        printf("[DEBUG] Dispatch Table inicializada com %d opcodes.\n", 256);
        printf("[DEBUG] Iniciando loop de execução...\n\n");
    }

    // 6. Loop de Execução Principal
    int status = 0;
    int instruction_count = 0;
    
    while (status == 0 && frame->pc < code_end) {
        // Lê o opcode atual
        u1 opcode = *frame->pc;
        
        if (options->execution_mode == MODE_DEBUG) {
            printf("[DEBUG] [PC=%ld] Opcode: 0x%02X | Stack depth: %ld\n",
                   (long)(frame->pc - code_attr->code),
                   opcode,
                   (long)(frame->stack_top - frame->operand_stack));
        }

        // Obtém o handler da Dispatch Table
        OpcodeHandler handler = opcode_handlers[opcode];
        
        if (!handler) {
            fprintf(stderr, "Erro: Opcode 0x%02X não implementado.\n", opcode);
            status = -1;
            break;
        }
        
        // Executa o handler
        status = handler(frame, options);
        
        // Debug: detectar loop infinito no mesmo PC
        static u1 *last_pc = NULL;
        static int same_pc_count = 0;
        if (frame->pc == last_pc) {
            same_pc_count++;
            if (same_pc_count > 100) {
                fprintf(stderr, "\nErro: Loop infinito detectado no PC=%ld (Opcode 0x%02X executado 100+ vezes sem avançar)\n",
                       (long)(frame->pc - code_attr->code), opcode);
                status = -1;
                break;
            }
        } else {
            last_pc = frame->pc;
            same_pc_count = 0;
        }
        
        instruction_count++;
        
        // Proteção contra loops infinitos em modo debug
        if (options->execution_mode == MODE_DEBUG && instruction_count > 500000) {
            fprintf(stderr, "\n[DEBUG] AVISO: Executadas mais de 500.000 instruções. Possível loop infinito.\n");
            break;
        }
        
        // Proteção para modo normal (execução)
        if (options->execution_mode == MODE_EXECUTE && instruction_count > 1000000) {
            fprintf(stderr, "\nErro: Limite de 1.000.000 instruções excedido (possível loop infinito).\n");
            status = -1;
            break;
        }
    }

    // 7. Verificação do resultado
    if (status < 0) {
        fprintf(stderr, "\nErro: Execução falhou com código %d.\n", status);
    } else if (options->execution_mode == MODE_DEBUG) {
        printf("\n[DEBUG] ========== EXECUÇÃO CONCLUÍDA ==========\n");
        printf("[DEBUG] Total de instruções executadas: %d\n", instruction_count);
        printf("[DEBUG] Status final: %s\n", status == 1 ? "RETURN" : "FIM DO CÓDIGO");
    } else if (options->execution_mode == MODE_EXECUTE) {
        printf("\nExecução concluída com sucesso.\n");
    }

    // 8. Limpeza
    frame_free(frame);
    free_code_attribute((CodeAttribute*)code_attr);

    return (status >= 0) ? 0 : 1;
}
