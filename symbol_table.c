#include "compiler.h"

CORE_API SymbolTable symbol_table;

void symbol_table_init(SymbolTable *table)
{
    Scope *global_scope = (Scope *)calloc(1, sizeof(Scope));
    if (!global_scope)
    {
        printf("Memory allocation error (global_scope)\n");
        exit(1);
    }
    table->global_scope = global_scope;
    table->current_scope = global_scope;
}
void symbol_table_enter_scope(SymbolTable *table)
{
    Scope *new_scope = (Scope *)calloc(1, sizeof(Scope));
    if (!new_scope)
    {
        printf("Memory allocation error (new_scope)\n");
        exit(1);
    }
    new_scope->parent = table->current_scope;

    if (table->current_scope != NULL && table->current_scope->child_count < 1024)
    {
        table->current_scope->children[table->current_scope->child_count++] = new_scope;
    }

    table->current_scope = new_scope;
}
void symbol_table_exit_scope(SymbolTable *table)
{
    if (table->current_scope && table->current_scope->parent != NULL)
    {
        table->current_scope = table->current_scope->parent;
    }
}
bool symbol_table_add(SymbolTable *table, Symbol sym)
{
    for (int i = 0; i < table->current_scope->symbol_count; i++)
    {
        if (strcmp(table->current_scope->symbols[i].name, sym.name) == 0)
        {
            return false;
        }
    }

    table->current_scope->symbols[table->current_scope->symbol_count] = sym;
    table->current_scope->symbol_count++;
    return true;
}
Symbol *symbol_table_lookup(SymbolTable *table, const char *name)
{
    if (!table || !name)
        return NULL;

    Scope *scope = table->current_scope;
    while (scope != NULL)
    {
        for (int i = 0; i < scope->symbol_count; i++)
        {
            if (strcmp(scope->symbols[i].name, name) == 0)
            {
                return &scope->symbols[i];
            }
        }
        scope = scope->parent;
    }
    return NULL;
}
Symbol *symbol_table_lookup_in_class(Symbol *class_sym, const char *field_name)
{
    if (!class_sym || class_sym->kind != KIND_CLASS || !class_sym->details.cls.class_scope)
    {
        return NULL;
    }
    Scope *cls_scope = class_sym->details.cls.class_scope;

    for (int i = 0; i < cls_scope->symbol_count; i++)
    {
        if (strcmp(cls_scope->symbols[i].name, field_name) == 0)
        {
            return &cls_scope->symbols[i];
        }
    }
    return NULL;
}
static void scope_free_recursive(Scope *scope)
{
    if (!scope)
        return;
    for (int i = 0; i < scope->child_count; i++)
    {
        scope_free_recursive(scope->children[i]);
    }
    free(scope);
}
void symbol_table_free(SymbolTable *table)
{
    if (!table)
        return;
    scope_free_recursive(table->global_scope);
    table->global_scope = NULL;
    table->current_scope = NULL;
}
bool scope_add_symbol(Scope *scope, Symbol sym)
{
    if (!scope)
    {
        return false;
    }

    if (scope->symbol_count >= MAX_SCOPE_SYMBOL)
    {
        return false;
    }

    for (int i = 0; i < scope->symbol_count; i++)
    {
        if (strcmp(scope->symbols[i].name, sym.name) == 0)
        {
            return false;
        }
    }

    scope->symbols[scope->symbol_count] = sym;
    scope->symbol_count++;
    return true;
}

void symbol_table_reset_traversal(Scope *scope)
{
    if (!scope)
        return;
    scope->next_child_idx = 0;
    for (int i = 0; i < scope->child_count; i++)
    {
        symbol_table_reset_traversal(scope->children[i]);
    }
}

// Войти в следующую уже существующую дочернюю область
void symbol_table_step_into_next_child(SymbolTable *table)
{
    Scope *cur = table->current_scope;
    if (cur && cur->next_child_idx < cur->child_count)
    {
        table->current_scope = cur->children[cur->next_child_idx++];
    }
}