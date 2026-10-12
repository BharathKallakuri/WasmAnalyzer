int f1(int a) { return a + 1; }
int f2(int a) { return a * 2; }

int (*fn_table[2])(int) = {f1, f2};

int test_const(int x) {
    // Constant index access
    return fn_table[0](x);
}

int main(void) {
    return test_const(10);
}
