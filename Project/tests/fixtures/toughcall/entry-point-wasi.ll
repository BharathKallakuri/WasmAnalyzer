; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/wasm-call-graphs-main/microbenchmarks/entry-point-wasi//main.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/wasm-call-graphs-main/microbenchmarks/entry-point-wasi//main.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__notdec_mem0 = global [0 x i8] zeroinitializer

; Function Attrs: null_pointer_is_valid
define void @_start() #0 {
allocator:
  call void @func_1()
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
