; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/06_preopen/06_preopen.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/06_preopen/06_preopen.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66624, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [62 x i8] c" path=\00preopen fd=\00no preopened directory (run with --dir=.)\0A\00", section ".addr_0x400", align 1

declare i32 @fd_prestat_get(i32, i32)

declare i32 @fd_prestat_dir_name(i32, i32, i32)

declare i32 @fd_write(i32, i32, i32, i32)

; Function Attrs: null_pointer_is_valid
define void @_start() #0 {
allocator:
  %stack_-72 = alloca [4 x i8], align 1, !notdec.alloc_size !1
  %stack_-64 = alloca [1 x i8], align 1, !notdec.alloc_size !2
  %new_92 = call i32 @find_preopen()
  %.not = icmp eq i32 %new_92, -1
  br i1 %.not, label %blk_exit2, label %brif_next

blk_exit2:                                        ; preds = %allocator
  call void @print(i32 1043)
  ret void

brif_next:                                        ; preds = %allocator
  %0 = ptrtoint [1 x i8]* %stack_-64 to i32
  %1 = ptrtoint [4 x i8]* %stack_-72 to i32
  %new_150 = call i32 @fd_prestat_get(i32 %new_92, i32 %1)
  %new_203 = call i32 @fd_prestat_dir_name(i32 %new_92, i32 %0, i32 undef)
  unreachable
}

; Function Attrs: null_pointer_is_valid
define internal i32 @find_preopen() #0 {
allocator:
  %stack_-8 = alloca [1 x i8], align 1, !notdec.alloc_size !2
  %0 = ptrtoint [1 x i8]* %stack_-8 to i32
  br label %loop_entry

loop_entry:                                       ; preds = %blk_exit9, %allocator
  %stack_-12.0 = phi i32 [ -1, %allocator ], [ %stack_-12.1, %blk_exit9 ]
  %stack_-16.0 = phi i32 [ 3, %allocator ], [ %stack_-16.1, %blk_exit9 ]
  %stack_-20.0 = phi i32 [ 1, %allocator ], [ %stack_-20.1, %blk_exit9 ]
  %new_310 = icmp eq i32 %stack_-20.0, 0
  %new_470 = icmp ugt i32 %stack_-16.0, 15
  %narrow = select i1 %new_310, i1 true, i1 %new_470
  br i1 %narrow, label %blk_exit5, label %brif_next7

blk_exit5:                                        ; preds = %loop_entry
  ret i32 %stack_-12.0

brif_next7:                                       ; preds = %loop_entry
  %new_375 = call i32 @fd_prestat_get(i32 %stack_-16.0, i32 %0)
  %new_382 = and i32 %new_375, 65535
  %new_389 = icmp eq i32 %new_382, 0
  br i1 %new_389, label %blk_exit10, label %blk_exit9

blk_exit10:                                       ; preds = %brif_next7
  %new_393 = getelementptr inbounds [1 x i8], [1 x i8]* %stack_-8, i32 0, i32 0
  %new_397 = load i8, i8* %new_393, align 1
  %brif_val17.not = icmp eq i8 %new_397, 0
  br i1 %brif_val17.not, label %blk_exit9, label %blk_exit16

blk_exit16:                                       ; preds = %blk_exit10
  %new_435 = add i32 %stack_-16.0, 1
  br label %blk_exit9

blk_exit9:                                        ; preds = %brif_next7, %blk_exit10, %blk_exit16
  %stack_-12.1 = phi i32 [ %stack_-12.0, %blk_exit16 ], [ %stack_-16.0, %blk_exit10 ], [ %stack_-12.0, %brif_next7 ]
  %stack_-16.1 = phi i32 [ %new_435, %blk_exit16 ], [ %stack_-16.0, %blk_exit10 ], [ %stack_-16.0, %brif_next7 ]
  %stack_-20.1 = phi i32 [ %stack_-20.0, %blk_exit16 ], [ 0, %blk_exit10 ], [ 0, %brif_next7 ]
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define internal void @print(i32 %_arg_0) #0 {
allocator:
  %stack_-20 = alloca i32, align 4, !notdec.alloc_size !1
  %0 = ptrtoint i32* %stack_-20 to i32
  %stack_-16 = alloca i32, align 4, !notdec.alloc_size !1
  %1 = ptrtoint i32* %stack_-16 to i32
  store i32 0, i32* %stack_-20, align 4
  store i32 %_arg_0, i32* %stack_-16, align 4
  %new_562 = call i32 @str_len(i32 %_arg_0)
  %new_592 = call i32 @fd_write(i32 1, i32 %1, i32 1, i32 %0)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @print_num(i64 %_arg_0) #0 {
allocator:
  %stack_-32 = alloca [2 x i8], align 1, !notdec.alloc_size !3
  %0 = ptrtoint [2 x i8]* %stack_-32 to i32
  %new_655 = add i32 %0, 20
  %new_659 = inttoptr i32 %new_655 to i8*
  store i8 0, i8* %new_659, align 1
  %.not = icmp eq i64 %_arg_0, 0
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %allocator
  %new_703 = add i32 %0, 19
  %new_707 = inttoptr i32 %new_703 to i8*
  store i8 48, i8* %new_707, align 1
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %allocator
  %stack_-36.0 = phi i32 [ 19, %brif_next ], [ 20, %allocator ]
  %.pre = phi i64 [ 0, %brif_next ], [ %_arg_0, %allocator ]
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next12, %blk_exit
  %stack_-8.0 = phi i64 [ %_arg_0, %blk_exit ], [ %new_790, %brif_next12 ]
  %stack_-36.1 = phi i32 [ %stack_-36.0, %blk_exit ], [ %new_750, %brif_next12 ]
  %phi_724 = phi i64 [ %.pre, %blk_exit ], [ %new_790, %brif_next12 ]
  %.not21 = icmp eq i64 %phi_724, 0
  br i1 %.not21, label %blk_exit9, label %brif_next12

blk_exit9:                                        ; preds = %loop_entry
  %new_739 = add i32 %stack_-36.1, %0
  call void @print(i32 %new_739)
  ret void

brif_next12:                                      ; preds = %loop_entry
  %new_750 = add i32 %stack_-36.1, -1
  %new_758 = urem i64 %stack_-8.0, 10
  %new_765 = trunc i64 %new_758 to i8
  %new_772 = add i8 %new_765, 48
  %new_776 = add i32 %new_750, %0
  %new_780 = inttoptr i32 %new_776 to i8*
  store i8 %new_772, i8* %new_780, align 1
  %new_790 = udiv i64 %stack_-8.0, 10
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define internal i32 @str_len(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !4
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_814 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_814, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_827 = inttoptr i32 %calcOffset1 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_888, %brif_next ]
  store i32 %storemerge, i32* %new_827, align 4
  %new_851 = load i32, i32* %new_814, align 4
  %new_855 = add i32 %new_851, %storemerge
  %new_859 = inttoptr i32 %new_855 to i8*
  %new_863 = load i8, i8* %new_859, align 1
  %.not = icmp eq i8 %new_863, 0
  br i1 %.not, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  ret i32 %storemerge

brif_next:                                        ; preds = %loop_entry
  %new_888 = add i32 %storemerge, 1
  br label %loop_entry
}

attributes #0 = { null_pointer_is_valid }

!0 = !{!"true"}
!1 = !{!"4"}
!2 = !{!"1"}
!3 = !{!"2"}
!4 = !{!"negative"}
