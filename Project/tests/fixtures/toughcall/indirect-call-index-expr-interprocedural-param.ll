; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/wasm-call-graphs-main/microbenchmarks/indirect-call-index-expr-interprocedural-param//main.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/wasm-call-graphs-main/microbenchmarks/indirect-call-index-expr-interprocedural-param//main.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@table_0 = global [2 x void ()*] [void ()* @func_3, void ()* @func_2]

; Function Attrs: null_pointer_is_valid
define void @main() #0 {
allocator:
  call void @func_1(i32 1)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @func_1(i32 %_arg_0) #0 {
allocator:
  %new_23 = getelementptr [2 x void ()*], [2 x void ()*]* @table_0, i32 0, i32 %_arg_0
  %callind_funcptr = load void ()*, void ()** %new_23, align 4
  call void %callind_funcptr()
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @func_2() #0 {
allocator:
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @func_3() #0 {
allocator:
  ret void
}

attributes #0 = { null_pointer_is_valid }
