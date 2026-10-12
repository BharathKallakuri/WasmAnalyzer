; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/09_fdstat/09_fdstat.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/09_fdstat/09_fdstat.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66640, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [69 x i8] c" rights=\00 flags=\00 nlink=\00 size=\00stdout filetype=\00preopen filetype=\00\0A\00", section ".addr_0x400", align 1

declare i32 @fd_fdstat_get(i32, i32)

declare i32 @fd_filestat_get(i32, i32)

declare i32 @fd_write(i32, i32, i32, i32)

declare i32 @fd_prestat_get(i32, i32)

; Function Attrs: null_pointer_is_valid
define void @_start() #0 {
allocator:
  %stack_-88 = alloca [16 x i8], align 1, !notdec.alloc_size !1
  %0 = ptrtoint [16 x i8]* %stack_-88 to i32
  %stack_-24 = alloca [1 x i8], align 1, !notdec.alloc_size !2
  %1 = ptrtoint [1 x i8]* %stack_-24 to i32
  %new_125 = call i32 @fd_fdstat_get(i32 1, i32 %1)
  %new_132 = and i32 %new_125, 65535
  %brif_val.not = icmp eq i32 %new_132, 0
  br i1 %brif_val.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %allocator
  call void @print(i32 1056)
  %new_153 = getelementptr inbounds [1 x i8], [1 x i8]* %stack_-24, i32 0, i32 0
  %new_157 = load i8, i8* %new_153, align 1
  %new_161 = zext i8 %new_157 to i64
  call void @print_num(i64 %new_161)
  call void @print(i32 1033)
  call void @print_num(i64 0)
  call void @print(i32 1024)
  call void @print_num(i64 undef)
  call void @print(i32 1091)
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %allocator
  %new_217 = call i32 @find_preopen()
  %.not = icmp eq i32 %new_217, -1
  br i1 %.not, label %blk_exit5, label %brif_next7

blk_exit5:                                        ; preds = %brif_next10, %brif_next7, %blk_exit
  ret void

brif_next7:                                       ; preds = %blk_exit
  %new_261 = call i32 @fd_filestat_get(i32 %new_217, i32 %0)
  %new_268 = and i32 %new_261, 65535
  %brif_val9.not = icmp eq i32 %new_268, 0
  br i1 %brif_val9.not, label %brif_next10, label %blk_exit5

brif_next10:                                      ; preds = %brif_next7
  call void @print(i32 1073)
  call void @print_num(i64 0)
  call void @print(i32 1049)
  call void @print_num(i64 undef)
  call void @print(i32 1041)
  call void @print_num(i64 undef)
  call void @print(i32 1091)
  br label %blk_exit5
}

; Function Attrs: null_pointer_is_valid
define internal void @print(i32 %_arg_0) #0 {
allocator:
  %stack_-20 = alloca i32, align 4, !notdec.alloc_size !3
  %0 = ptrtoint i32* %stack_-20 to i32
  %stack_-16 = alloca i32, align 4, !notdec.alloc_size !3
  %1 = ptrtoint i32* %stack_-16 to i32
  store i32 0, i32* %stack_-20, align 4
  store i32 %_arg_0, i32* %stack_-16, align 4
  %new_409 = call i32 @str_len(i32 %_arg_0)
  %new_458 = call i32 @fd_write(i32 1, i32 %1, i32 1, i32 %0)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @print_num(i64 %_arg_0) #0 {
allocator:
  %stack_-32 = alloca [2 x i8], align 1, !notdec.alloc_size !4
  %0 = ptrtoint [2 x i8]* %stack_-32 to i32
  %new_521 = add i32 %0, 20
  %new_525 = inttoptr i32 %new_521 to i8*
  store i8 0, i8* %new_525, align 1
  %.not = icmp eq i64 %_arg_0, 0
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %allocator
  %new_569 = add i32 %0, 19
  %new_573 = inttoptr i32 %new_569 to i8*
  store i8 48, i8* %new_573, align 1
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %allocator
  %stack_-36.0 = phi i32 [ 19, %brif_next ], [ 20, %allocator ]
  %.pre = phi i64 [ 0, %brif_next ], [ %_arg_0, %allocator ]
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next12, %blk_exit
  %stack_-8.0 = phi i64 [ %_arg_0, %blk_exit ], [ %new_656, %brif_next12 ]
  %stack_-36.1 = phi i32 [ %stack_-36.0, %blk_exit ], [ %new_616, %brif_next12 ]
  %phi_590 = phi i64 [ %.pre, %blk_exit ], [ %new_656, %brif_next12 ]
  %.not21 = icmp eq i64 %phi_590, 0
  br i1 %.not21, label %blk_exit9, label %brif_next12

blk_exit9:                                        ; preds = %loop_entry
  %new_605 = add i32 %stack_-36.1, %0
  call void @print(i32 %new_605)
  ret void

brif_next12:                                      ; preds = %loop_entry
  %new_616 = add i32 %stack_-36.1, -1
  %new_624 = urem i64 %stack_-8.0, 10
  %new_631 = trunc i64 %new_624 to i8
  %new_638 = add i8 %new_631, 48
  %new_642 = add i32 %new_616, %0
  %new_646 = inttoptr i32 %new_642 to i8*
  store i8 %new_638, i8* %new_646, align 1
  %new_656 = udiv i64 %stack_-8.0, 10
  br label %loop_entry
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
  %new_728 = icmp eq i32 %stack_-20.0, 0
  %new_875 = icmp ugt i32 %stack_-16.0, 15
  %narrow = select i1 %new_728, i1 true, i1 %new_875
  br i1 %narrow, label %blk_exit5, label %brif_next7

blk_exit5:                                        ; preds = %loop_entry
  ret i32 %stack_-12.0

brif_next7:                                       ; preds = %loop_entry
  %new_780 = call i32 @fd_prestat_get(i32 %stack_-16.0, i32 %0)
  %new_787 = and i32 %new_780, 65535
  %new_794 = icmp eq i32 %new_787, 0
  br i1 %new_794, label %blk_exit10, label %blk_exit9

blk_exit10:                                       ; preds = %brif_next7
  %new_798 = getelementptr inbounds [1 x i8], [1 x i8]* %stack_-8, i32 0, i32 0
  %new_802 = load i8, i8* %new_798, align 1
  %brif_val17.not = icmp eq i8 %new_802, 0
  br i1 %brif_val17.not, label %blk_exit9, label %blk_exit16

blk_exit16:                                       ; preds = %blk_exit10
  %new_840 = add i32 %stack_-16.0, 1
  br label %blk_exit9

blk_exit9:                                        ; preds = %brif_next7, %blk_exit10, %blk_exit16
  %stack_-12.1 = phi i32 [ %stack_-12.0, %blk_exit16 ], [ %stack_-16.0, %blk_exit10 ], [ %stack_-12.0, %brif_next7 ]
  %stack_-16.1 = phi i32 [ %new_840, %blk_exit16 ], [ %stack_-16.0, %blk_exit10 ], [ %stack_-16.0, %brif_next7 ]
  %stack_-20.1 = phi i32 [ %stack_-20.0, %blk_exit16 ], [ 0, %blk_exit10 ], [ 0, %brif_next7 ]
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define internal i32 @str_len(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !5
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_916 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_916, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_929 = inttoptr i32 %calcOffset1 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_990, %brif_next ]
  store i32 %storemerge, i32* %new_929, align 4
  %new_953 = load i32, i32* %new_916, align 4
  %new_957 = add i32 %new_953, %storemerge
  %new_961 = inttoptr i32 %new_957 to i8*
  %new_965 = load i8, i8* %new_961, align 1
  %.not = icmp eq i8 %new_965, 0
  br i1 %.not, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  ret i32 %storemerge

brif_next:                                        ; preds = %loop_entry
  %new_990 = add i32 %storemerge, 1
  br label %loop_entry
}

attributes #0 = { null_pointer_is_valid }

!0 = !{!"true"}
!1 = !{!"16"}
!2 = !{!"1"}
!3 = !{!"4"}
!4 = !{!"2"}
!5 = !{!"negative"}
