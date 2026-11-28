#include "compiler.h"

void symbol_table_init(SymbolTable *table)
{
    Scope *global_scope = (Scope *)malloc(sizeof(Scope));
    if (!global_scope)
    {
        printf("Memory allocation error (global_scope)\n");
        exit(1);
    }
    global_scope->parent = NULL;
    global_scope->symbol_count = 0;

    table->global_scope = global_scope;
    table->current_scope = global_scope;
}
void symbol_table_enter_scope(SymbolTable *table)
{
    Scope *new_scope = (Scope *)malloc(sizeof(Scope));
    if (!new_scope)
    {
        printf("Memory allocation error (new_scope)\n");
        exit(1);
    }
    new_scope->symbol_count = 0;
    new_scope->parent = table->current_scope;

    table->current_scope = new_scope;
}
void symbol_table_exit_scope(SymbolTable *table)
{
    if (table->current_scope->parent == NULL)
    {
        return;
    }
    Scope *old_scope = table->current_scope;

    table->current_scope = old_scope->parent;

    free(old_scope);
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
void symbol_table_free(SymbolTable *table)
{
    while (table->current_scope != NULL)
    {
        Scope *parent = table->current_scope->parent;

        free(table->current_scope);

        table->current_scope = parent;
    }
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