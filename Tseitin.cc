#include "MK85.hh"

void add_Tseitin_NOT(struct ctx* ctx, int v1, int v2)
{
	add_clause2 (ctx, -v1, -v2);
	add_clause2 (ctx, v1, v2);
}

void add_Tseitin_XOR(struct ctx* ctx, int v1, int v2, int v3)
{
	add_comment (ctx, "%s %d=%d^%d", __FUNCTION__, v3, v1, v2);
	add_clause3 (ctx, -v1, -v2, -v3);
	add_clause3 (ctx, v1, v2, -v3);
	add_clause3 (ctx, v1, -v2, v3);
	add_clause3 (ctx, -v1, v2, v3);
};

void add_Tseitin_OR2(struct ctx* ctx, int v1, int v2, int var_out)
{
	add_comment (ctx, "%s %d=%d|%d", __FUNCTION__, var_out, v1, v2);
	add_clause3(ctx, v1, v2, -var_out);
	add_clause2(ctx, -v1, var_out);
	add_clause2(ctx, -v2, var_out);
};

// as in Tseitin transformations.
// return=var OR var+1 OR ... OR var+width-1
void add_Tseitin_OR_list(struct ctx* ctx, int var, int width, int var_out)
{
	add_comment (ctx, "%s(var=%d, width=%d, var_out=%d)", __FUNCTION__, var, width, var_out);
	class clause c;
	c.type=HARD_CLASUE;
	for (int i=var; i<var+width; i++)
		c.li.push_back(i);
	c.li.push_back(-var_out);
	ctx->clauses.push_back(c);
	ctx->clauses_t++;

	for (int i=0; i<width; i++)
		add_clause2(ctx, -(var+i), var_out);
};

void add_Tseitin_BV_is_zero (struct ctx* ctx, int SAT_var, int width, int SAT_var_out)
{
	// all bits in BV are zero?

	struct SMT_var *tmp=create_internal_variable(ctx, "tmp", TY_BOOL, 1); // FIXME ++
	add_Tseitin_OR_list(ctx, SAT_var, width, tmp->SAT_var);
	add_Tseitin_NOT(ctx, tmp->SAT_var, SAT_var_out);
};


void add_Tseitin_AND(struct ctx* ctx, int a, int b, int out)
{
	add_comment (ctx, "%s %d=%d&%d", __FUNCTION__, out, a, b);
	add_clause3 (ctx, -a, -b, out);
	add_clause2 (ctx, a, -out);
	add_clause2 (ctx, b, -out);
};

void add_Tseitin_mult_by_bit(struct ctx* ctx, int width, int SAT_var_in, int SAT_var_out, int SAT_var_bit)
{
	for (int i=0; i<width; i++)
		add_Tseitin_AND(ctx, SAT_var_in+i, SAT_var_bit, SAT_var_out+i);
};

// v1=v2 always!
void add_Tseitin_EQ(struct ctx* ctx, int v1, int v2)
{
	add_clause2 (ctx, -v1, v2);
	add_clause2 (ctx, v1, -v2);
}

void add_Tseitin_EQ_BV(struct ctx* ctx, int width, int v1, int v2)
{
	for (int i=0; i<width; i++)
		add_Tseitin_EQ(ctx, v1+i, v2+i);
}

void add_Tseitin_bitvec_eq_to_bool(struct ctx* ctx, int width, int bv, int b)
{
	for (int i=0; i<width; i++)
		add_Tseitin_EQ(ctx, bv+i, b);
}

void add_Tseitin_OR (struct ctx* ctx, int a, int b, int out)
{
	add_clause3 (ctx, a, b, -out);
	add_clause2 (ctx, -a, out);
	add_clause2 (ctx, -b, out);
};

// selector, true, false, x (output)
void add_Tseitin_ITE (struct ctx* ctx, int s, int t, int f, int x)
{
	add_comment (ctx, __FUNCTION__);
        // as found by my util 
        add_clause3(ctx, -s, -t, x);
        add_clause3(ctx, -s, t, -x);
        add_clause3(ctx, s, -f, x);
	add_clause3(ctx, s, f, -x);
};

void add_Tseitin_ITE_BV (struct ctx* ctx, int s, int t, int f, int x, int width)
{
	for (int i=0; i<width; i++)
		add_Tseitin_ITE(ctx, s, t+i, f+i, x+i);
};

