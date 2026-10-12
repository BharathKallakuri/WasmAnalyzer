; ModuleID = 'test_c.wasm'
source_filename = "test_c.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66688, !notdec.stackpointer !0
@__notdec_global_1 = constant i32 1024
@__notdec_global_2 = constant i32 1152
@__notdec_global_3 = constant i32 1152
@__notdec_global_4 = constant i32 66688
@__notdec_global_5 = constant i32 1024
@__notdec_global_6 = constant i32 66688
@__notdec_global_7 = constant i32 131072
@__notdec_global_8 = constant i32 0
@__notdec_global_9 = constant i32 1
@__notdec_mem0 = global [131072 x i8] zeroinitializer

; Function Attrs: null_pointer_is_valid
define void @__wasm_call_ctors() #0 {
allocator:
  ret void
}

; Function Attrs: null_pointer_is_valid
define void @player_init(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2, i32 %_arg_3) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %new_94 = add i32 %stack_addr, -16
  %calcOffset = add i32 %stack_addr, -4
  %new_105 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_105, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_118 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_118, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_131 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_131, align 4
  %new_137 = inttoptr i32 %new_94 to i32*
  store i32 %_arg_3, i32* %new_137, align 4
  %new_154 = load i32, i32* %new_118, align 4
  %new_169 = load i32, i32* %new_105, align 4
  %new_173 = inttoptr i32 %new_169 to i32*
  store i32 %new_154, i32* %new_173, align 4
  %new_179 = load i32, i32* %new_131, align 4
  %new_183 = load i32, i32* %new_105, align 4
  %calcOffset9 = add i32 %new_183, 4
  %new_194 = inttoptr i32 %calcOffset9 to i32*
  store i32 %new_179, i32* %new_194, align 4
  %new_200 = load i32, i32* %new_137, align 4
  %new_204 = load i32, i32* %new_105, align 4
  %calcOffset12 = add i32 %new_204, 8
  %new_215 = inttoptr i32 %calcOffset12 to i32*
  store i32 %new_200, i32* %new_215, align 4
  %new_221 = load i32, i32* %new_105, align 4
  %calcOffset14 = add i32 %new_221, 12
  %new_232 = inttoptr i32 %calcOffset14 to i32*
  store i32 0, i32* %new_232, align 4
  %new_241 = load i32, i32* %new_105, align 4
  %calcOffset16 = add i32 %new_241, 16
  %new_252 = inttoptr i32 %calcOffset16 to i32*
  store i32 0, i32* %new_252, align 4
  %new_261 = load i32, i32* %new_105, align 4
  %calcOffset18 = add i32 %new_261, 20
  %new_272 = inttoptr i32 %calcOffset18 to i32*
  store i32 0, i32* %new_272, align 4
  %new_281 = load i32, i32* %new_105, align 4
  %calcOffset20 = add i32 %new_281, 24
  %new_292 = inttoptr i32 %calcOffset20 to i32*
  store i32 0, i32* %new_292, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define i32 @player_total(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_316 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_316, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_329 = inttoptr i32 %calcOffset1 to i32*
  store i32 0, i32* %new_329, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_345 = inttoptr i32 %calcOffset2 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_499, %brif_next ]
  store i32 %storemerge, i32* %new_345, align 4
  %new_358 = icmp sgt i32 %storemerge, 2
  br i1 %new_358, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  %new_373 = load i32, i32* %new_329, align 4
  %new_388 = load i32, i32* %new_316, align 4
  %calcOffset13 = add i32 %new_388, 4
  %new_399 = inttoptr i32 %calcOffset13 to i32*
  %new_403 = load i32, i32* %new_399, align 4
  %new_407 = add i32 %new_373, %new_403
  %calcOffset15 = add i32 %new_388, 8
  %new_418 = inttoptr i32 %calcOffset15 to i32*
  %new_422 = load i32, i32* %new_418, align 4
  %new_426 = add i32 %new_407, %new_422
  ret i32 %new_426

brif_next:                                        ; preds = %loop_entry
  %new_441 = load i32, i32* %new_316, align 4
  %new_448 = add i32 %new_441, 12
  %new_452 = shl i32 %storemerge, 2
  %new_459 = add i32 %new_448, %new_452
  %new_463 = inttoptr i32 %new_459 to i32*
  %new_467 = load i32, i32* %new_463, align 4
  %new_482 = load i32, i32* %new_329, align 4
  %new_486 = add i32 %new_482, %new_467
  store i32 %new_486, i32* %new_329, align 4
  %new_492 = load i32, i32* %new_345, align 4
  %new_499 = add i32 %new_492, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define void @player_add_score(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_521 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_521, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_534 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_534, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_547 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_547, align 4
  %new_564 = load i32, i32* %new_534, align 4
  %0 = icmp ugt i32 %new_564, 2
  br i1 %0, label %blk_exit, label %brif_next6

blk_exit:                                         ; preds = %brif_next6, %allocator
  ret void

brif_next6:                                       ; preds = %allocator
  %new_597 = load i32, i32* %new_521, align 4
  %new_604 = add i32 %new_597, 12
  %new_608 = shl i32 %new_564, 2
  %new_615 = add i32 %new_604, %new_608
  %new_619 = inttoptr i32 %new_615 to i32*
  %new_623 = load i32, i32* %new_619, align 4
  %new_627 = add i32 %new_623, %_arg_2
  store i32 %new_627, i32* %new_619, align 4
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define i32 @distance_in_pool(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_648 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_648, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_661 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_661, align 4
  %new_693 = load i32, i32* %new_648, align 4
  %new_697 = sub i32 %_arg_1, %new_693
  %new_701 = sdiv i32 %new_697, 28
  ret i32 %new_701
}

; Function Attrs: null_pointer_is_valid
define i32 @player_new(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %new_764 = load i32, i32* inttoptr (i32 1024 to i32*), align 1024
  %new_771 = icmp slt i32 %new_764, 4
  br i1 %new_771, label %blk_exit4, label %blk_exit

blk_exit4:                                        ; preds = %allocator
  %new_778 = add i32 %new_764, 1
  store i32 %new_778, i32* inttoptr (i32 1024 to i32*), align 1024
  %new_784 = mul i32 %new_764, 28
  %new_794 = add i32 %new_784, 1040
  call void @player_init(i32 %new_794, i32 %_arg_0, i32 %_arg_1, i32 %_arg_2)
  br label %blk_exit

blk_exit:                                         ; preds = %allocator, %blk_exit4
  %storemerge = phi i32 [ %new_794, %blk_exit4 ], [ 0, %allocator ]
  ret i32 %storemerge
}

; Function Attrs: null_pointer_is_valid
define i32 @run_test(i32 %_arg_0) #0 {
allocator:
  %new_910 = add i32 %_arg_0, 1
  %new_917 = call i32 @player_new(i32 1, i32 %_arg_0, i32 %new_910)
  %new_949 = shl i32 %_arg_0, 1
  %new_956 = mul i32 %_arg_0, 3
  %new_966 = call i32 @player_new(i32 2, i32 %new_949, i32 %new_956)
  %.not = icmp eq i32 %new_917, 0
  %.not27 = icmp eq i32 %new_966, 0
  %or.cond = select i1 %.not, i1 true, i1 %.not27
  br i1 %or.cond, label %blk_exit, label %blk_exit8

blk_exit:                                         ; preds = %allocator, %blk_exit8
  %storemerge = phi i32 [ %new_1120, %blk_exit8 ], [ -1, %allocator ]
  ret i32 %storemerge

blk_exit8:                                        ; preds = %allocator
  call void @player_add_score(i32 %new_917, i32 0, i32 10)
  call void @player_add_score(i32 %new_917, i32 2, i32 5)
  call void @player_add_score(i32 %new_966, i32 1, i32 7)
  %new_1062 = call i32 @player_total(i32 %new_917)
  %new_1083 = call i32 @player_total(i32 %new_966)
  %new_1104 = add i32 %new_1062, %new_1083
  %new_1116 = call i32 @distance_in_pool(i32 %new_917, i32 %new_966)
  %new_1120 = add i32 %new_1104, %new_1116
  br label %blk_exit
}

attributes #0 = { null_pointer_is_valid }

!0 = !{!"true"}
!1 = !{!"negative"}
