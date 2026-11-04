; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/wasm-call-graphs-main/microbenchmarks/indirect-call-index-expr-mask//main.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/wasm-call-graphs-main/microbenchmarks/indirect-call-index-expr-mask//main.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@table_0 = global [3 x void ()*] [void ()* @func_2, void ()* @func_2, void ()* @func_3]

; Function Attrs: null_pointer_is_valid
define void @main() #0 {
allocator:
  %new_20 = call i32 @func_1()
  %new_27 = and i32 %new_20, 1
  %new_31 = getelementptr [3 x void ()*], [3 x void ()*]* @table_0, i32 0, i32 %new_27
  %callind_funcptr = load void ()*, void ()** %new_31, align 4
  call void %callind_funcptr()
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal i32 @func_1() #0 {
allocator:
  ret i32 1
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
