; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/wasm-call-graphs-main/microbenchmarks/indirect-call-index-expr-load-interprocedural-result//main.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/wasm-call-graphs-main/microbenchmarks/indirect-call-index-expr-load-interprocedural-result//main.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__notdec_mem0 = internal global [65536 x i8] zeroinitializer
@__notdec_mem0_0x539 = internal global [4 x i8] c"\01\00\00\00", section ".addr_0x539", align 1
@table_0 = global [2 x void ()*] [void ()* @func_3, void ()* @func_2]

; Function Attrs: null_pointer_is_valid
define void @main() #0 {
allocator:
  %new_20 = call i32 @func_1()
  %new_24 = inttoptr i32 %new_20 to i32*
  %new_28 = load i32, i32* %new_24, align 4
  %new_32 = getelementptr [2 x void ()*], [2 x void ()*]* @table_0, i32 0, i32 %new_28
  %callind_funcptr = load void ()*, void ()** %new_32, align 4
  call void %callind_funcptr()
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal i32 @func_1() #0 {
allocator:
  ret i32 1337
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
