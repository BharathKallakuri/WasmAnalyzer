void process_buffer(int *buffer, int size, void (*transform)(int*)) {
    for (int i = 0; i < size; i++) {
        // Indirect call to the callback passed as argument
        transform(&buffer[i]);
    }
}

void increment(int *val) {
    *val += 1;
}

void shift_left(int *val) {
    *val <<= 1;
}

void run_processing(void) {
    int data[5] = {10, 20, 30, 40, 50};
    
    process_buffer(data, 5, increment);
    process_buffer(data, 5, shift_left);
}

int main(){
  run_processing();
  return 0;
}

