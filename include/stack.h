#ifndef STACK_H
#define STACK_H

#include "jvm.h"
#include "io.h"

/**
 * @file stack.h
 * @brief Operações de pilha e gerenciamento de frames da JVM
 */

/* ============================================================================
 * OPERAÇÕES DE PILHA DE OPERANDOS (OPERAND STACK)
 * ============================================================================ */

/**
 * @brief Empilha um valor na pilha de operandos do frame.
 * @param frame O frame atual
 * @param value O valor a ser empilhado
 * @return 0 em caso de sucesso, -1 em caso de erro (overflow)
 */
int frame_push(Frame *frame, Slot value);

/**
 * @brief Desempilha um valor da pilha de operandos do frame.
 * @param frame O frame atual
 * @param out Ponteiro para armazenar o valor desempilhado
 * @return 0 em caso de sucesso, -1 em caso de erro (underflow)
 */
int frame_pop(Frame *frame, Slot *out);

/**
 * @brief Lê o valor no topo da pilha sem desempilhar.
 * @param frame O frame atual
 * @param out Ponteiro para armazenar o valor
 * @return 0 em caso de sucesso, -1 em caso de erro
 */
int frame_peek(Frame *frame, Slot *out);

/**
 * @brief Verifica se a pilha de operandos está vazia.
 * @param frame O frame atual
 * @return 1 se vazia, 0 caso contrário
 */
int frame_is_stack_empty(Frame *frame);

/**
 * @brief Retorna o tamanho atual da pilha de operandos.
 * @param frame O frame atual
 * @return Número de elementos na pilha
 */
int frame_stack_size(Frame *frame);

/**
 * @brief Empilha um valor long (64 bits = 2 slots).
 * @param frame O frame atual
 * @param high_word Palavra alta (bits 32-63)
 * @param low_word Palavra baixa (bits 0-31)
 * @return 0 em caso de sucesso, -1 em caso de erro
 */
int frame_push_long(Frame *frame, Slot high_word, Slot low_word);

/**
 * @brief Desempilha um valor long (64 bits = 2 slots).
 * @param frame O frame atual
 * @param high_word Ponteiro para armazenar palavra alta
 * @param low_word Ponteiro para armazenar palavra baixa
 * @return 0 em caso de sucesso, -1 em caso de erro
 */
int frame_pop_long(Frame *frame, Slot *high_word, Slot *low_word);

/* ============================================================================
 * OPERAÇÕES DE VARIÁVEIS LOCAIS (LOCAL VARIABLES)
 * ============================================================================ */

/**
 * @brief Define o valor de uma variável local.
 * @param frame O frame atual
 * @param index Índice da variável local
 * @param value Valor a ser armazenado
 * @return 0 em caso de sucesso, -1 em caso de erro
 */
int frame_set_local(Frame *frame, u2 index, Slot value);

/**
 * @brief Obtém o valor de uma variável local.
 * @param frame O frame atual
 * @param index Índice da variável local
 * @param out Ponteiro para armazenar o valor
 * @return 0 em caso de sucesso, -1 em caso de erro
 */
int frame_get_local(Frame *frame, u2 index, Slot *out);

/**
 * @brief Define um valor long (64 bits) em variáveis locais.
 * @param frame O frame atual
 * @param index Índice inicial (ocupa index e index+1)
 * @param high_word Palavra alta
 * @param low_word Palavra baixa
 * @return 0 em caso de sucesso, -1 em caso de erro
 */
int frame_set_local_long(Frame *frame, u2 index, Slot high_word, Slot low_word);

/**
 * @brief Obtém um valor long (64 bits) de variáveis locais.
 * @param frame O frame atual
 * @param index Índice inicial (lê index e index+1)
 * @param high_word Ponteiro para palavra alta
 * @param low_word Ponteiro para palavra baixa
 * @return 0 em caso de sucesso, -1 em caso de erro
 */
int frame_get_local_long(Frame *frame, u2 index, Slot *high_word, Slot *low_word);

/* ============================================================================
 * GERENCIAMENTO DE CALL STACK (PILHA DE FRAMES)
 * ============================================================================ */

/**
 * @brief Empilha um novo frame na call stack.
 * @param jvm Estado da JVM
 * @param class_file ClassFile do método
 * @param method_info Informações do método
 * @param max_locals Número máximo de variáveis locais
 * @param max_stack Tamanho máximo da pilha de operandos
 * @return 0 em caso de sucesso, -1 em caso de erro
 */
int jvm_push_frame(JVMState *jvm, ClassFile *class_file, MethodInfo *method_info,
                   u2 max_locals, u2 max_stack);

/**
 * @brief Desempilha o frame atual da call stack.
 * @param jvm Estado da JVM
 */
void jvm_pop_frame(JVMState *jvm);

/**
 * @brief Retorna o frame atual (topo da call stack).
 * @param jvm Estado da JVM
 * @return Ponteiro para o frame atual, ou NULL se vazio
 */
Frame* jvm_current_frame(JVMState *jvm);

/**
 * @brief Retorna o número de frames na call stack.
 * @param jvm Estado da JVM
 * @return Número de frames
 */
int jvm_frame_count(JVMState *jvm);

/**
 * @brief Verifica se a call stack está vazia.
 * @param jvm Estado da JVM
 * @return 1 se vazia, 0 caso contrário
 */
int jvm_is_call_stack_empty(JVMState *jvm);

/* ============================================================================
 * FUNÇÕES AUXILIARES E DEBUG
 * ============================================================================ */

/**
 * @brief Obtém os limites de max_locals e max_stack do frame.
 * @param frame O frame atual
 * @param max_locals Ponteiro para armazenar max_locals
 * @param max_stack Ponteiro para armazenar max_stack
 */
void frame_get_limits(Frame *frame, u2 *max_locals, u2 *max_stack);

/**
 * @brief Imprime o estado do frame (para debug).
 * @param frame O frame a ser impresso
 */
void frame_print_state(Frame *frame);

/**
 * @brief Imprime toda a call stack (para debug).
 * @param jvm Estado da JVM
 */
void jvm_print_call_stack(JVMState *jvm);

#endif // STACK_H
