; ModuleID = 'a.wasm'
source_filename = "a.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66576, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [16 x i8] c"\01\00\00\00\02\00\00\00\03\00\00\00\04\00\00\00", section ".addr_0x400", align 1
@table_0 = global [5 x void ()*] [void ()* null, void ()* bitcast (i32 (i32, i32)* @add to void ()*), void ()* bitcast (i32 (i32, i32)* @sub to void ()*), void ()* bitcast (i32 (i32, i32)* @mul to void ()*), void ()* bitcast (i32 (i32, i32)* @div to void ()*)]

; Function Attrs: null_pointer_is_valid
define internal i32 @add(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_104 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_104, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_117 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_117, align 4
  %new_134 = load i32, i32* %new_104, align 4
  %new_153 = add i32 %new_134, %_arg_1
  ret i32 %new_153
}

; Function Attrs: null_pointer_is_valid
define internal i32 @sub(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_172 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_172, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_185 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_185, align 4
  %new_202 = load i32, i32* %new_172, align 4
  %new_221 = sub i32 %new_202, %_arg_1
  ret i32 %new_221
}

; Function Attrs: null_pointer_is_valid
define internal i32 @mul(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_240 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_240, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_253 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_253, align 4
  %new_270 = load i32, i32* %new_240, align 4
  %new_289 = mul i32 %new_270, %_arg_1
  ret i32 %new_289
}

; Function Attrs: null_pointer_is_valid
define internal i32 @div(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_308 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_308, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_321 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_321, align 4
  %new_345 = icmp eq i32 %_arg_1, 0
  br i1 %new_345, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %allocator, %brif_next
  %storemerge = phi i32 [ %new_368, %brif_next ], [ 0, %allocator ]
  ret i32 %storemerge

brif_next:                                        ; preds = %allocator
  %new_364 = load i32, i32* %new_308, align 4
  %new_368 = sdiv i32 %new_364, %_arg_1
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal i32 @compute(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack_-32 = alloca [16 x i8], align 1, !notdec.alloc_size !2
  %new_443 = getelementptr inbounds [16 x i8], [16 x i8]* %stack_-32, i32 0, i32 0
  call void @llvm.memcpy.p0i8.p0i8.i64(i8* %new_443, i8* inttoptr (i32 1024 to i8*), i64 16, i1 true)
  %0 = icmp ugt i32 %_arg_0, 3
  br i1 %0, label %blk_exit, label %brif_next11

blk_exit:                                         ; preds = %allocator, %brif_next11
  %storemerge = phi i32 [ %new_588, %brif_next11 ], [ -1, %allocator ]
  ret i32 %storemerge

brif_next11:                                      ; preds = %allocator
  %1 = ptrtoint [16 x i8]* %stack_-32 to i32
  %new_531 = shl i32 %_arg_0, 2
  %new_538 = add i32 %new_531, %1
  %new_542 = inttoptr i32 %new_538 to i32*
  %new_546 = load i32, i32* %new_542, align 4
  %2 = getelementptr [5 x void ()*], [5 x void ()*]* @table_0, i32 0, i32 %new_546
  %new_569 = bitcast void ()** %2 to i32 (i32, i32)**
  %callind_funcptr19 = load i32 (i32, i32)*, i32 (i32, i32)** %new_569, align 4
  %new_588 = call i32 %callind_funcptr19(i32 %_arg_1, i32 %_arg_2)
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal i32 @__original_main() #0 {
allocator:
  %new_627 = call i32 @compute(i32 0, i32 10, i32 11)
  ret i32 0
}

; Function Attrs: null_pointer_is_valid
define i32 @main(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %new_647 = call i32 @__original_main()
  ret i32 %new_647
}

; Function Attrs: argmemonly nofree nounwind willreturn
declare void @llvm.memcpy.p0i8.p0i8.i64(i8* noalias nocapture writeonly, i8* noalias nocapture readonly, i64, i1 immarg) #1

attributes #0 = { null_pointer_is_valid }
attributes #1 = { argmemonly nofree nounwind willreturn }

!0 = !{!"true"}
!1 = !{!"negative"}
!2 = !{!"16"}
