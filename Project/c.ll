; ModuleID = 'tests/fixtures/icall_multi_same_sig_tr3.ll'
source_filename = "icall_multi_same_sig.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66576, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal global [12 x i8] c"\01\00\00\00\02\00\00\00\03\00\00\00", section ".addr_0x400", align 1
@table_0 = global [4 x void ()*] [void ()* null, void ()* bitcast (i32 (i32, i32)* @add to void ()*), void ()* bitcast (i32 (i32, i32)* @sub to void ()*), void ()* bitcast (i32 (i32, i32)* @mul to void ()*)]

; Function Attrs: null_pointer_is_valid
define internal i32 @add(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_91 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_91, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_104 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_104, align 4
  %new_121 = load i32, i32* %new_91, align 4
  %new_140 = add i32 %new_121, %_arg_1
  ret i32 %new_140
}

; Function Attrs: null_pointer_is_valid
define internal i32 @sub(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_159 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_159, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_172 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_172, align 4
  %new_189 = load i32, i32* %new_159, align 4
  %new_208 = sub i32 %new_189, %_arg_1
  ret i32 %new_208
}

; Function Attrs: null_pointer_is_valid
define internal i32 @mul(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_227 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_227, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_240 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_240, align 4
  %new_257 = load i32, i32* %new_227, align 4
  %new_276 = mul i32 %new_257, %_arg_1
  ret i32 %new_276
}

; Function Attrs: null_pointer_is_valid
define internal i32 @dispatch(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %0 = icmp ugt i32 %_arg_0, 2
  br i1 %0, label %blk_exit, label %brif_next7

blk_exit:                                         ; preds = %brif_next7, %allocator
  %storemerge = phi i32 [ %new_440, %brif_next7 ], [ 0, %allocator ]
  ret i32 %storemerge

brif_next7:                                       ; preds = %allocator
  %new_384 = shl i32 %_arg_0, 2
  %new_394 = add i32 %new_384, 1024
  %new_398 = inttoptr i32 %new_394 to i32*
  %new_402 = load i32, i32* %new_398, align 4
  %1 = getelementptr [4 x void ()*], [4 x void ()*]* @table_0, i32 0, i32 %new_402
  %new_421 = bitcast void ()** %1 to i32 (i32, i32)**
  %callind_funcptr15 = load i32 (i32, i32)*, i32 (i32, i32)** %new_421, align 4
  %new_440 = call i32 %callind_funcptr15(i32 %_arg_1, i32 %_arg_2)
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal i32 @__original_main() #0 {
allocator:
  %new_479 = call i32 @dispatch(i32 1, i32 20, i32 10)
  ret i32 %new_479
}

; Function Attrs: null_pointer_is_valid
define i32 @main(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %new_483 = call i32 @__original_main()
  ret i32 %new_483
}

attributes #0 = { null_pointer_is_valid }

!0 = !{!"true"}
!1 = !{!"negative"}
