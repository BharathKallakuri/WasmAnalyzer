; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/wasm-call-graphs-main/microbenchmarks/indirect-call-type-based//main.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/wasm-call-graphs-main/microbenchmarks/indirect-call-type-based//main.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@table_0 = global [2 x void ()*] [void ()* @func_1, void ()* bitcast (void (i32)* @func_2 to void ()*)]

; Function Attrs: null_pointer_is_valid
define void @main() #0 {
allocator:
  %callind_funcptr = load void ()*, void ()** getelementptr inbounds ([2 x void ()*], [2 x void ()*]* @table_0, i32 0, i32 0), align 4
  call void %callind_funcptr()
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @func_1() #0 {
allocator:
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @func_2(i32 %_arg_0) #0 {
allocator:
  ret void
}

attributes #0 = { null_pointer_is_valid }
