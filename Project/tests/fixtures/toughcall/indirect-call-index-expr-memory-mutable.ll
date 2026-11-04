; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/wasm-call-graphs-main/microbenchmarks/indirect-call-index-expr-memory-mutable//main.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/wasm-call-graphs-main/microbenchmarks/indirect-call-index-expr-memory-mutable//main.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__notdec_mem0 = internal global [65536 x i8] zeroinitializer
@table_0 = global [2 x void ()*] [void ()* @func_2, void ()* @func_1]

; Function Attrs: null_pointer_is_valid
define void @main() #0 {
allocator:
  store i32 1, i32* inttoptr (i32 1337 to i32*), align 4
  %callind_funcptr = load void ()*, void ()** getelementptr inbounds ([2 x void ()*], [2 x void ()*]* @table_0, i32 0, i32 1), align 4
  call void %callind_funcptr()
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @func_1() #0 {
allocator:
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @func_2() #0 {
allocator:
  ret void
}

attributes #0 = { null_pointer_is_valid }
