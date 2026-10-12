; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/10_dir_ops/10_dir_ops.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/10_dir_ops/10_dir_ops.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66672, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [97 x i8] c"unlink\00create\00=\00-\00rmdir \00mkdir \00no preopened directory\0A\00ndtest_dir\00\00\00\00\00\00\00\00\00\00\00\00\00\00ndtest_dir/f.txt\00", section ".addr_0x400", align 1

declare i32 @fd_prestat_get(i32, i32)

declare i32 @path_create_directory(i32, i32, i32)

declare i32 @path_open(i32, i32, i32, i32, i32, i64, i64, i32, i32)

declare i32 @fd_close(i32)

declare i32 @path_unlink_file(i32, i32, i32)

declare i32 @path_remove_directory(i32, i32, i32)

declare i32 @fd_write(i32, i32, i32, i32)

; Function Attrs: null_pointer_is_valid
define void @_start() #0 {
allocator:
  %new_192 = call i32 @find_preopen()
  %.not = icmp eq i32 %new_192, -1
  br i1 %.not, label %blk_exit2, label %brif_next

blk_exit2:                                        ; preds = %allocator
  call void @print(i32 1056)
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit2, %brif_next
  ret void

brif_next:                                        ; preds = %allocator
  call void @run(i32 %new_192)
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal i32 @find_preopen() #0 {
allocator:
  %stack_-8 = alloca [1 x i8], align 1, !notdec.alloc_size !1
  %0 = ptrtoint [1 x i8]* %stack_-8 to i32
  br label %loop_entry

loop_entry:                                       ; preds = %blk_exit9, %allocator
  %stack_-12.0 = phi i32 [ -1, %allocator ], [ %stack_-12.1, %blk_exit9 ]
  %stack_-16.0 = phi i32 [ 3, %allocator ], [ %stack_-16.1, %blk_exit9 ]
  %stack_-20.0 = phi i32 [ 1, %allocator ], [ %stack_-20.1, %blk_exit9 ]
  %new_282 = icmp eq i32 %stack_-20.0, 0
  %new_442 = icmp ugt i32 %stack_-16.0, 15
  %narrow = select i1 %new_282, i1 true, i1 %new_442
  br i1 %narrow, label %blk_exit5, label %brif_next7

blk_exit5:                                        ; preds = %loop_entry
  ret i32 %stack_-12.0

brif_next7:                                       ; preds = %loop_entry
  %new_347 = call i32 @fd_prestat_get(i32 %stack_-16.0, i32 %0)
  %new_354 = and i32 %new_347, 65535
  %new_361 = icmp eq i32 %new_354, 0
  br i1 %new_361, label %blk_exit10, label %blk_exit9

blk_exit10:                                       ; preds = %brif_next7
  %new_365 = getelementptr inbounds [1 x i8], [1 x i8]* %stack_-8, i32 0, i32 0
  %new_369 = load i8, i8* %new_365, align 1
  %brif_val17.not = icmp eq i8 %new_369, 0
  br i1 %brif_val17.not, label %blk_exit9, label %blk_exit16

blk_exit16:                                       ; preds = %blk_exit10
  %new_407 = add i32 %stack_-16.0, 1
  br label %blk_exit9

blk_exit9:                                        ; preds = %brif_next7, %blk_exit10, %blk_exit16
  %stack_-12.1 = phi i32 [ %stack_-12.0, %blk_exit16 ], [ %stack_-16.0, %blk_exit10 ], [ %stack_-12.0, %brif_next7 ]
  %stack_-16.1 = phi i32 [ %new_407, %blk_exit16 ], [ %stack_-16.0, %blk_exit10 ], [ %stack_-16.0, %brif_next7 ]
  %stack_-20.1 = phi i32 [ %stack_-20.0, %blk_exit16 ], [ 0, %blk_exit10 ], [ 0, %brif_next7 ]
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define internal void @run(i32 %_arg_0) #0 {
allocator:
  %stack_-8 = alloca i32, align 4, !notdec.alloc_size !2
  %0 = ptrtoint i32* %stack_-8 to i32
  store i32 0, i32* %stack_-8, align 4
  %new_531 = call i32 @path_create_directory(i32 %_arg_0, i32 1080, i32 10)
  %new_538 = and i32 %new_531, 65535
  %new_542 = zext i32 %new_538 to i64
  call void @report(i32 1049, i64 %new_542)
  %new_629 = call i32 @path_open(i32 %_arg_0, i32 0, i32 1104, i32 16, i32 1, i64 64, i64 0, i32 0, i32 %0)
  %new_640 = trunc i32 %new_629 to i16
  %.mask = and i32 %new_629, 65535
  %new_657 = zext i32 %.mask to i64
  call void @report(i32 1031, i64 %new_657)
  %brif_val.not = icmp eq i16 %new_640, 0
  br i1 %brif_val.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %allocator
  %new_679 = load i32, i32* %stack_-8, align 4
  %new_693 = call i32 @fd_close(i32 %new_679)
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %allocator
  %new_723 = call i32 @path_unlink_file(i32 %_arg_0, i32 1104, i32 16)
  %new_730 = and i32 %new_723, 65535
  %new_734 = zext i32 %new_730 to i64
  call void @report(i32 1024, i64 %new_734)
  %new_767 = call i32 @path_remove_directory(i32 %_arg_0, i32 1080, i32 10)
  %new_774 = and i32 %new_767, 65535
  %new_778 = zext i32 %new_774 to i64
  call void @report(i32 1042, i64 %new_778)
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
  %new_854 = call i32 @str_len(i32 %_arg_0)
  %new_884 = call i32 @fd_write(i32 1, i32 %1, i32 1, i32 %0)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @report(i32 %_arg_0, i64 %_arg_1) #0 {
allocator:
  call void @print(i32 %_arg_0)
  call void @print(i32 1038)
  call void @print_int(i64 %_arg_1)
  call void @print(i32 1078)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal i32 @str_len(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !3
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_962 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_962, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_975 = inttoptr i32 %calcOffset1 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_1036, %brif_next ]
  store i32 %storemerge, i32* %new_975, align 4
  %new_999 = load i32, i32* %new_962, align 4
  %new_1003 = add i32 %new_999, %storemerge
  %new_1007 = inttoptr i32 %new_1003 to i8*
  %new_1011 = load i8, i8* %new_1007, align 1
  %.not = icmp eq i8 %new_1011, 0
  br i1 %.not, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  ret i32 %storemerge

brif_next:                                        ; preds = %loop_entry
  %new_1036 = add i32 %storemerge, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define internal void @print_int(i64 %_arg_0) #0 {
allocator:
  %brif_val.not = icmp slt i64 %_arg_0, 0
  br i1 %brif_val.not, label %brif_next, label %blk_exit2

brif_next:                                        ; preds = %allocator
  call void @print(i32 1040)
  %new_1098 = sub i64 0, %_arg_0
  call void @print_num(i64 %new_1098)
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit2, %brif_next
  ret void

blk_exit2:                                        ; preds = %allocator
  call void @print_num(i64 %_arg_0)
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal void @print_num(i64 %_arg_0) #0 {
allocator:
  %stack_-32 = alloca [2 x i8], align 1, !notdec.alloc_size !4
  %0 = ptrtoint [2 x i8]* %stack_-32 to i32
  %new_1161 = add i32 %0, 20
  %new_1165 = inttoptr i32 %new_1161 to i8*
  store i8 0, i8* %new_1165, align 1
  %.not = icmp eq i64 %_arg_0, 0
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %allocator
  %new_1209 = add i32 %0, 19
  %new_1213 = inttoptr i32 %new_1209 to i8*
  store i8 48, i8* %new_1213, align 1
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %allocator
  %stack_-36.0 = phi i32 [ 19, %brif_next ], [ 20, %allocator ]
  %.pre = phi i64 [ 0, %brif_next ], [ %_arg_0, %allocator ]
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next12, %blk_exit
  %stack_-8.0 = phi i64 [ %_arg_0, %blk_exit ], [ %new_1296, %brif_next12 ]
  %stack_-36.1 = phi i32 [ %stack_-36.0, %blk_exit ], [ %new_1256, %brif_next12 ]
  %phi_1230 = phi i64 [ %.pre, %blk_exit ], [ %new_1296, %brif_next12 ]
  %.not21 = icmp eq i64 %phi_1230, 0
  br i1 %.not21, label %blk_exit9, label %brif_next12

blk_exit9:                                        ; preds = %loop_entry
  %new_1245 = add i32 %stack_-36.1, %0
  call void @print(i32 %new_1245)
  ret void

brif_next12:                                      ; preds = %loop_entry
  %new_1256 = add i32 %stack_-36.1, -1
  %new_1264 = urem i64 %stack_-8.0, 10
  %new_1271 = trunc i64 %new_1264 to i8
  %new_1278 = add i8 %new_1271, 48
  %new_1282 = add i32 %new_1256, %0
  %new_1286 = inttoptr i32 %new_1282 to i8*
  store i8 %new_1278, i8* %new_1286, align 1
  %new_1296 = udiv i64 %stack_-8.0, 10
  br label %loop_entry
}

attributes #0 = { null_pointer_is_valid }

!0 = !{!"true"}
!1 = !{!"1"}
!2 = !{!"4"}
!3 = !{!"negative"}
!4 = !{!"2"}
