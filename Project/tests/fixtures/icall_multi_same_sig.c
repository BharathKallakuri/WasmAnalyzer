int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }
int mul(int a, int b) { return a * b; }

int (*table[3])(int, int) = {add, sub, mul};

int dispatch(int op, int a, int b) {
    if (op >= 0 && op < 3) {
        return table[op](a, b);
    }
    return 0;
}

int main(void) {
    return dispatch(1, 20, 10);
}
