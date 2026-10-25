; ModuleID = 'c.wasm'
source_filename = "c.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66592, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [20 x i8] c"\0A\00\00\00\14\00\00\00\1E\00\00\00(\00\00\002\00\00\00", section ".addr_0x400", align 1
@table_0 = global [3 x void ()*] [void ()* null, void ()* bitcast (void (i32)* @increment to void ()*), void ()* bitcast (void (i32)* @shift_left to void ()*)]

; Function Attrs: null_pointer_is_valid
define internal void @process_buffer(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_180, %brif_next ]
  %.not = icmp slt i32 %storemerge, %_arg_1
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %loop_entry
  %new_154 = shl i32 %storemerge, 2
  %new_161 = add i32 %new_154, %_arg_0
  %0 = getelementptr [3 x void ()*], [3 x void ()*]* @table_0, i32 0, i32 %_arg_2
  %new_165 = bitcast void ()** %0 to void (i32)**
  %callind_funcptr11 = load void (i32)*, void (i32)** %new_165, align 4
  call void %callind_funcptr11(i32 %new_161)
  %new_180 = add i32 %storemerge, 1
  br label %loop_entry

blk_exit:                                         ; preds = %loop_entry
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @increment(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_202 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_202, align 4
  %new_208 = inttoptr i32 %_arg_0 to i32*
  %new_212 = load i32, i32* %new_208, align 4
  %new_219 = add i32 %new_212, 1
  store i32 %new_219, i32* %new_208, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @shift_left(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_240 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_240, align 4
  %new_246 = inttoptr i32 %_arg_0 to i32*
  %new_250 = load i32, i32* %new_246, align 4
  %new_254 = shl i32 %new_250, 1
  store i32 %new_254, i32* %new_246, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @run_processing() #0 {
allocator:
  %stack_-32 = alloca [4 x i8], align 1, !notdec.alloc_size !2
  %0 = ptrtoint [4 x i8]* %stack_-32 to i32
  %new_289 = getelementptr inbounds [4 x i8], [4 x i8]* %stack_-32, i32 0, i32 0
  call void @llvm.memcpy.p0i8.p0i8.i64(i8* %new_289, i8* inttoptr (i32 1024 to i8*), i64 20, i1 true)
  call void @process_buffer(i32 %0, i32 5, i32 1)
  call void @process_buffer(i32 %0, i32 5, i32 2)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal i32 @__original_main() #0 {
allocator:
  call void @run_processing()
  ret i32 0
}

; Function Attrs: null_pointer_is_valid
define i32 @main(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %new_359 = call i32 @__original_main()
  ret i32 %new_359
}

; Function Attrs: argmemonly nofree nounwind willreturn
declare void @llvm.memcpy.p0i8.p0i8.i64(i8* noalias nocapture writeonly, i8* noalias nocapture readonly, i64, i1 immarg) #1

attributes #0 = { null_pointer_is_valid }
attributes #1 = { argmemonly nofree nounwind willreturn }

!0 = !{!"true"}
!1 = !{!"negative"}
!2 = !{!"4"}
