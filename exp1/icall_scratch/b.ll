; ModuleID = 'b.wasm'
source_filename = "b.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66576, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [12 x i8] c"\01\00\00\00\02\00\00\00\03\00\00\00", section ".addr_0x400", align 1
@table_0 = global [4 x void ()*] [void ()* null, void ()* bitcast (i32 ()* @mock_init to void ()*), void ()* bitcast (i32 (i32)* @mock_read to void ()*), void ()* bitcast (void (i32, i32)* @mock_write to void ()*)]

; Function Attrs: null_pointer_is_valid
define internal i32 @mock_init() #0 {
allocator:
  ret i32 1
}

; Function Attrs: null_pointer_is_valid
define internal i32 @mock_read(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_80 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_80, align 4
  %new_86 = xor i32 %_arg_0, 255
  ret i32 %new_86
}

; Function Attrs: null_pointer_is_valid
define internal void @mock_write(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_111 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_111, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_124 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_124, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal i32 @execute_driver_sequence(i32 %_arg_0) #0 {
allocator:
  %new_171 = inttoptr i32 %_arg_0 to i32*
  %new_175 = load i32, i32* %new_171, align 4
  %0 = getelementptr [4 x void ()*], [4 x void ()*]* @table_0, i32 0, i32 %new_175
  %new_179 = bitcast void ()** %0 to i32 ()**
  %callind_funcptr14 = load i32 ()*, i32 ()** %new_179, align 4
  %new_187 = call i32 %callind_funcptr14()
  %new_194 = icmp eq i32 %new_187, 0
  br i1 %new_194, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %allocator, %brif_next
  %stack_-8.0 = phi i32 [ 1, %brif_next ], [ 0, %allocator ]
  ret i32 %stack_-8.0

brif_next:                                        ; preds = %allocator
  %calcOffset5 = add i32 %_arg_0, 4
  %new_239 = inttoptr i32 %calcOffset5 to i32*
  %new_243 = load i32, i32* %new_239, align 4
  %1 = getelementptr [4 x void ()*], [4 x void ()*]* @table_0, i32 0, i32 %new_243
  %new_247 = bitcast void ()** %1 to i32 (i32)**
  %callind_funcptr615 = load i32 (i32)*, i32 (i32)** %new_247, align 4
  %new_266 = call i32 %callind_funcptr615(i32 4096)
  %calcOffset9 = add i32 %_arg_0, 8
  %new_283 = inttoptr i32 %calcOffset9 to i32*
  %new_287 = load i32, i32* %new_283, align 4
  %new_294 = add i32 %new_266, 1
  %2 = getelementptr [4 x void ()*], [4 x void ()*]* @table_0, i32 0, i32 %new_287
  %new_298 = bitcast void ()** %2 to void (i32, i32)**
  %callind_funcptr1116 = load void (i32, i32)*, void (i32, i32)** %new_298, align 4
  call void %callind_funcptr1116(i32 8192, i32 %new_294)
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal void @setup_and_run() #0 {
allocator:
  %stack_-16 = alloca [12 x i8], align 1, !notdec.alloc_size !2
  %0 = ptrtoint [12 x i8]* %stack_-16 to i32
  %new_348 = getelementptr inbounds [12 x i8], [12 x i8]* %stack_-16, i32 0, i32 0
  call void @llvm.memcpy.p0i8.p0i8.i64(i8* %new_348, i8* inttoptr (i32 1024 to i8*), i64 12, i1 true)
  %new_379 = call i32 @execute_driver_sequence(i32 %0)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal i32 @__original_main() #0 {
allocator:
  call void @setup_and_run()
  ret i32 0
}

; Function Attrs: null_pointer_is_valid
define i32 @main(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %new_410 = call i32 @__original_main()
  ret i32 %new_410
}

; Function Attrs: argmemonly nofree nounwind willreturn
declare void @llvm.memcpy.p0i8.p0i8.i64(i8* noalias nocapture writeonly, i8* noalias nocapture readonly, i64, i1 immarg) #1

attributes #0 = { null_pointer_is_valid }
attributes #1 = { argmemonly nofree nounwind willreturn }

!0 = !{!"true"}
!1 = !{!"negative"}
!2 = !{!"12"}
