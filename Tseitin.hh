#pragma once

void add_Tseitin_NOT(struct ctx* ctx, int v1, int v2);
void add_Tseitin_XOR(struct ctx* ctx, int v1, int v2, int v3);
void add_Tseitin_OR2(struct ctx* ctx, int v1, int v2, int var_out);
void add_Tseitin_BV_is_zero (struct ctx* ctx, int SAT_var, int width, int SAT_var_out);

// as in Tseitin transformations.
// return=var OR var+1 OR ... OR var+width-1
void add_Tseitin_OR_list(struct ctx* ctx, int var, int width, int var_out);
void add_Tseitin_AND(struct ctx* ctx, int a, int b, int out);
void add_Tseitin_mult_by_bit(struct ctx* ctx, int width, int SAT_var_in, int SAT_var_out, int SAT_var_bit);

// v1=v2 always!
void add_Tseitin_EQ(struct ctx* ctx, int v1, int v2);
void add_Tseitin_EQ_BV(struct ctx* ctx, int width, int v1, int v2);
void add_Tseitin_bitvec_eq_to_bool(struct ctx* ctx, int width, int bv, int b);
void add_Tseitin_OR (struct ctx* ctx, int a, int b, int out);

// selector, true, false, x (output)
void add_Tseitin_ITE (struct ctx* ctx, int s, int t, int f, int x);

void add_Tseitin_ITE_BV (struct ctx* ctx, int s, int t, int f, int x, int width);

