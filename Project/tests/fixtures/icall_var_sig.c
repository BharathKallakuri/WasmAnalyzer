struct Ops {
    int (*op_nullary)(void);
    int (*op_unary)(int);
    void (*op_binary)(int, int);
};

int fn_nullary(void) { return 42; }
int fn_unary(int x) { return x ^ 0xFF; }
void fn_binary(int x, int y) { /* no-op */ }

int execute_ops(struct Ops *ops, int val) {
    int a = ops->op_nullary();
    int b = ops->op_unary(val);
    ops->op_binary(a, b);
    return a + b;
}

int main(void) {
    struct Ops ops = {
        .op_nullary = fn_nullary,
        .op_unary = fn_unary,
        .op_binary = fn_binary
    };
    return execute_ops(&ops, 5);
}
