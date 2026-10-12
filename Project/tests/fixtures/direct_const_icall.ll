; ModuleID = 'direct_const_icall.wasm'
source_filename = "direct_const_icall.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@table_0 = global [2 x void ()*] [void ()* bitcast (i32 (i32)* @func_0 to void ()*), void ()* bitcast (i32 (i32)* @func_1 to void ()*)]

; Function Attrs: null_pointer_is_valid
define internal i32 @func_0(i32 %_arg_0) #0 {
allocator:
  %0 = add i32 %_arg_0, 1
  ret i32 %0
}

; Function Attrs: null_pointer_is_valid
define internal i32 @func_1(i32 %_arg_0) #0 {
allocator:
  %0 = shl i32 %_arg_0, 1
  ret i32 %0
}

; Function Attrs: null_pointer_is_valid
define i32 @test(i32 %_arg_0) #0 {
allocator:
  %callind_funcptr1 = load i32 (i32)*, i32 (i32)** bitcast (void ()** getelementptr inbounds ([2 x void ()*], [2 x void ()*]* @table_0, i32 0, i32 1) to i32 (i32)**), align 4
  %0 = call i32 %callind_funcptr1(i32 %_arg_0)
  ret i32 %0
}

attributes #0 = { null_pointer_is_valid }
