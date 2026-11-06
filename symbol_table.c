#include "compiler.h"

void symbol_table_init(SymbolTable *symbol_table)
{
}
void symbol_table_enter_scope(SymbolTable *table)
{
}
void symbol_table_exit_scope(SymbolTable *table)
{
}
bool symbol_table_add(SymbolTable *table, Symbol sym)
{
}
Symbol *symbol_table_lookup(SymbolTable *table, const char *name)
{
}
Symbol *symbol_table_lookup_in_class(Symbol *class_sym, const char *field_name)
{
}
void symbol_table_free(SymbolTable *table)
{
}