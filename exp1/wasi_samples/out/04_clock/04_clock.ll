; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/04_clock/04_clock.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/04_clock/04_clock.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66592, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [29 x i8] c"resolution_ns=\00elapsed_ns=\00\0A\00", section ".addr_0x400", align 1

declare i32 @clock_time_get(i32, i64, i32)

declare i32 @clock_res_get(i32, i32)

declare i32 @fd_write(i32, i32, i32, i32)

; Function Attrs: null_pointer_is_valid
define void @_start() #0 {
allocator:
  %stack_-48 = alloca [8 x i8], align 1, !notdec.alloc_size !1
  %0 = ptrtoint [8 x i8]* %stack_-48 to i32
  %stack_-24 = alloca [8 x i8], align 1, !notdec.alloc_size !1
  %1 = ptrtoint [8 x i8]* %stack_-24 to i32
  call void @sample(i32 %1)
  call void @sample(i32 %0)
  call void @print(i32 1024)
  call void @print_num(i64 undef)
  call void @print(i32 1051)
  call void @print(i32 1039)
  %new_150 = call i64 @elapsed(i32 %1, i32 %0)
  call void @print_num(i64 %new_150)
  call void @print(i32 1051)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @sample(i32 %_arg_0) #0 {
allocator:
  %new_178 = inttoptr i32 %_arg_0 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_178, i8 0, i64 8, i1 true)
  %new_224 = add i32 %_arg_0, 8
  %new_228 = inttoptr i32 %new_224 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_228, i8 0, i64 8, i1 true)
  %new_263 = add i32 %_arg_0, 16
  %new_267 = inttoptr i32 %new_263 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_267, i8 0, i64 8, i1 true)
  %new_321 = call i32 @clock_time_get(i32 0, i64 1, i32 %_arg_0)
  %new_358 = call i32 @clock_time_get(i32 1, i64 1, i32 %new_224)
  %new_389 = call i32 @clock_res_get(i32 1, i32 %new_263)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @print(i32 %_arg_0) #0 {
allocator:
  %stack_-20 = alloca i32, align 4, !notdec.alloc_size !2
  %0 = ptrtoint i32* %stack_-20 to i32
  %stack_-16 = alloca i32, align 4, !notdec.alloc_size !2
  %1 = ptrtoint i32* %stack_-16 to i32
  store i32 0, i32* %stack_-20, align 4
  store i32 %_arg_0, i32* %stack_-16, align 4
  %new_462 = call i32 @str_len(i32 %_arg_0)
  %new_492 = call i32 @fd_write(i32 1, i32 %1, i32 1, i32 %0)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @print_num(i64 %_arg_0) #0 {
allocator:
  %stack_-32 = alloca [2 x i8], align 1, !notdec.alloc_size !3
  %0 = ptrtoint [2 x i8]* %stack_-32 to i32
  %new_555 = add i32 %0, 20
  %new_559 = inttoptr i32 %new_555 to i8*
  store i8 0, i8* %new_559, align 1
  %.not = icmp eq i64 %_arg_0, 0
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %allocator
  %new_603 = add i32 %0, 19
  %new_607 = inttoptr i32 %new_603 to i8*
  store i8 48, i8* %new_607, align 1
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %allocator
  %stack_-36.0 = phi i32 [ 19, %brif_next ], [ 20, %allocator ]
  %.pre = phi i64 [ 0, %brif_next ], [ %_arg_0, %allocator ]
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next12, %blk_exit
  %stack_-8.0 = phi i64 [ %_arg_0, %blk_exit ], [ %new_693, %brif_next12 ]
  %stack_-36.1 = phi i32 [ %stack_-36.0, %blk_exit ], [ %new_650, %brif_next12 ]
  %phi_624 = phi i64 [ %.pre, %blk_exit ], [ %new_693, %brif_next12 ]
  %.not21 = icmp eq i64 %phi_624, 0
  br i1 %.not21, label %blk_exit9, label %brif_next12

blk_exit9:                                        ; preds = %loop_entry
  %new_639 = add i32 %stack_-36.1, %0
  call void @print(i32 %new_639)
  ret void

brif_next12:                                      ; preds = %loop_entry
  %new_650 = add i32 %stack_-36.1, -1
  %new_658 = urem i64 %stack_-8.0, 10
  %new_668 = trunc i64 %new_658 to i8
  %new_675 = add i8 %new_668, 48
  %new_679 = add i32 %new_650, %0
  %new_683 = inttoptr i32 %new_679 to i8*
  store i8 %new_675, i8* %new_683, align 1
  %new_693 = udiv i64 %stack_-8.0, 10
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define internal i64 @elapsed(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !4
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_717 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_717, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_730 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_730, align 4
  %calcOffset3 = add i32 %_arg_1, 8
  %new_758 = inttoptr i32 %calcOffset3 to i64*
  %new_762 = load i64, i64* %new_758, align 8
  %new_777 = load i32, i32* %new_717, align 4
  %calcOffset5 = add i32 %new_777, 8
  %new_788 = inttoptr i32 %calcOffset5 to i64*
  %new_792 = load i64, i64* %new_788, align 8
  %new_796 = sub i64 %new_762, %new_792
  ret i64 %new_796
}

; Function Attrs: null_pointer_is_valid
define internal i32 @str_len(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !4
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_815 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_815, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_828 = inttoptr i32 %calcOffset1 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_889, %brif_next ]
  store i32 %storemerge, i32* %new_828, align 4
  %new_852 = load i32, i32* %new_815, align 4
  %new_856 = add i32 %new_852, %storemerge
  %new_860 = inttoptr i32 %new_856 to i8*
  %new_864 = load i8, i8* %new_860, align 1
  %.not = icmp eq i8 %new_864, 0
  br i1 %.not, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  ret i32 %storemerge

brif_next:                                        ; preds = %loop_entry
  %new_889 = add i32 %storemerge, 1
  br label %loop_entry
}

; Function Attrs: argmemonly nofree nounwind willreturn writeonly
declare void @llvm.memset.p0i8.i64(i8* nocapture writeonly, i8, i64, i1 immarg) #1

attributes #0 = { null_pointer_is_valid }
attributes #1 = { argmemonly nofree nounwind willreturn writeonly }

!0 = !{!"true"}
!1 = !{!"8"}
!2 = !{!"4"}
!3 = !{!"2"}
!4 = !{!"negative"}
