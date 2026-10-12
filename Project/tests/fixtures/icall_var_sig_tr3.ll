; ModuleID = 'icall_var_sig.wasm'
source_filename = "icall_var_sig.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66576, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [12 x i8] c"\01\00\00\00\02\00\00\00\03\00\00\00", section ".addr_0x400", align 1
@table_0 = global [4 x void ()*] [void ()* null, void ()* bitcast (i32 ()* @fn_nullary to void ()*), void ()* bitcast (i32 (i32)* @fn_unary to void ()*), void ()* bitcast (void (i32, i32)* @fn_binary to void ()*)]

; Function Attrs: null_pointer_is_valid
define internal i32 @fn_nullary() #0 {
allocator:
  ret i32 42
}

; Function Attrs: null_pointer_is_valid
define internal i32 @fn_unary(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_79 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_79, align 4
  %new_85 = xor i32 %_arg_0, 255
  ret i32 %new_85
}

; Function Attrs: null_pointer_is_valid
define internal void @fn_binary(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_110 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_110, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_123 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_123, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal i32 @execute_ops(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %new_185 = inttoptr i32 %_arg_0 to i32*
  %new_189 = load i32, i32* %new_185, align 4
  %0 = getelementptr [4 x void ()*], [4 x void ()*]* @table_0, i32 0, i32 %new_189
  %new_193 = bitcast void ()** %0 to i32 ()**
  %callind_funcptr17 = load i32 ()*, i32 ()** %new_193, align 4
  %new_212 = call i32 %callind_funcptr17()
  %calcOffset6 = add i32 %_arg_0, 4
  %new_229 = inttoptr i32 %calcOffset6 to i32*
  %new_233 = load i32, i32* %new_229, align 4
  %1 = getelementptr [4 x void ()*], [4 x void ()*]* @table_0, i32 0, i32 %new_233
  %new_252 = bitcast void ()** %1 to i32 (i32)**
  %callind_funcptr818 = load i32 (i32)*, i32 (i32)** %new_252, align 4
  %new_264 = call i32 %callind_funcptr818(i32 %_arg_1)
  %calcOffset11 = add i32 %_arg_0, 8
  %new_281 = inttoptr i32 %calcOffset11 to i32*
  %new_285 = load i32, i32* %new_281, align 4
  %2 = getelementptr [4 x void ()*], [4 x void ()*]* @table_0, i32 0, i32 %new_285
  %new_293 = bitcast void ()** %2 to void (i32, i32)**
  %callind_funcptr1419 = load void (i32, i32)*, void (i32, i32)** %new_293, align 4
  call void %callind_funcptr1419(i32 %new_212, i32 %new_264)
  %new_309 = add i32 %new_212, %new_264
  ret i32 %new_309
}

; Function Attrs: null_pointer_is_valid
define internal i32 @__original_main() #0 {
allocator:
  %stack_-16 = alloca [12 x i8], align 1, !notdec.alloc_size !2
  %0 = ptrtoint [12 x i8]* %stack_-16 to i32
  %new_355 = getelementptr inbounds [12 x i8], [12 x i8]* %stack_-16, i32 0, i32 0
  call void @llvm.memcpy.p0i8.p0i8.i64(i8* %new_355, i8* inttoptr (i32 1024 to i8*), i64 12, i1 true)
  %new_389 = call i32 @execute_ops(i32 %0, i32 5)
  ret i32 %new_389
}

; Function Attrs: null_pointer_is_valid
define i32 @main(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %new_393 = call i32 @__original_main()
  ret i32 %new_393
}

; Function Attrs: argmemonly nofree nounwind willreturn
declare void @llvm.memcpy.p0i8.p0i8.i64(i8* noalias nocapture writeonly, i8* noalias nocapture readonly, i64, i1 immarg) #1

attributes #0 = { null_pointer_is_valid }
attributes #1 = { argmemonly nofree nounwind willreturn }

!0 = !{!"true"}
!1 = !{!"negative"}
!2 = !{!"12"}
