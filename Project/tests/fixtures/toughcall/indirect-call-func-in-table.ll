; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/wasm-call-graphs-main/microbenchmarks/indirect-call-func-in-table//main.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/wasm-call-graphs-main/microbenchmarks/indirect-call-func-in-table//main.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@table_0 = global [1 x void ()*] [void ()* @func_1]

; Function Attrs: null_pointer_is_valid
define void @main() #0 {
allocator:
  %callind_funcptr = load void ()*, void ()** getelementptr inbounds ([1 x void ()*], [1 x void ()*]* @table_0, i32 0, i32 0), align 4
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
