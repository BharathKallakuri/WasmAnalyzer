; ModuleID = 'icall_const_tr3.ll'
source_filename = "icall_const.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66576, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal global [8 x i8] c"\01\00\00\00\02\00\00\00", section ".addr_0x400", align 1
@table_0 = global [3 x void ()*] [void ()* null, void ()* bitcast (i32 (i32)* @f1 to void ()*), void ()* bitcast (i32 (i32)* @f2 to void ()*)]

; Function Attrs: null_pointer_is_valid
define internal i32 @f1(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_66 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_66, align 4
  %new_75 = add i32 %_arg_0, 1
  ret i32 %new_75
}

; Function Attrs: null_pointer_is_valid
define internal i32 @f2(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_94 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_94, align 4
  %new_100 = shl i32 %_arg_0, 1
  ret i32 %new_100
}

; Function Attrs: null_pointer_is_valid
define internal i32 @test_const(i32 %_arg_0) #0 {
allocator:
  %new_134 = load i32, i32* inttoptr (i32 1024 to i32*), align 1024
  %0 = getelementptr [3 x void ()*], [3 x void ()*]* @table_0, i32 0, i32 %new_134
  %new_153 = bitcast void ()** %0 to i32 (i32)**
  %callind_funcptr3 = load i32 (i32)*, i32 (i32)** %new_153, align 4
  %new_161 = call i32 %callind_funcptr3(i32 %_arg_0)
  ret i32 %new_161
}

; Function Attrs: null_pointer_is_valid
define internal i32 @__original_main() #0 {
allocator:
  %new_192 = call i32 @test_const(i32 10)
  ret i32 %new_192
}

; Function Attrs: null_pointer_is_valid
define i32 @main(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %new_196 = call i32 @__original_main()
  ret i32 %new_196
}

attributes #0 = { null_pointer_is_valid }

!0 = !{!"true"}
!1 = !{!"negative"}
