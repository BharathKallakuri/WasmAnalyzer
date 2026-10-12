struct DriverOps {
    int (*init)(void);
    int (*read)(int port);
    void (*write)(int port, int data);
};

int mock_init(void) { return 1; }
int mock_read(int port) { return port ^ 0xFF; }
void mock_write(int port, int data) { /* no-op */ }

int execute_driver_sequence(struct DriverOps* ops) {
    int status = 0;
    
    // Indirect call via struct fields
    if (ops->init()) {
        int val = ops->read(0x1000);
        ops->write(0x2000, val + 1);
        status = 1;
    }
    
    return status;
}

void setup_and_run(void) {
    struct DriverOps my_driver = {
        .init = mock_init,
        .read = mock_read,
        .write = mock_write
    };
    
    execute_driver_sequence(&my_driver);
}

int main(){
  setup_and_run();
  return 0;
}
