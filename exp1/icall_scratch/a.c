int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }
int mul(int a, int b) { return a * b; }
int div(int a, int b) { return (b != 0) ? (a / b) : 0; }

int compute(int opcode, int x, int y) {
    int (*alu_ops[4])(int, int) = {add, sub, mul, div};
    
    if (opcode >= 0 && opcode < 4) {
        // Indirect call via array indexing
        return alu_ops[opcode](x, y); 
    }
    
    return -1; 
}

int main(){
  int res = compute(0,10,11);
  res;
  return 0;
}
