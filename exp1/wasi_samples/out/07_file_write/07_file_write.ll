; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/07_file_write/07_file_write.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/07_file_write/07_file_write.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66688, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [123 x i8] c"-\00bytes written: \00no preopened directory\0A\00\00\00\00\00\00\00ndtest_write.txt\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00\00written through WASI path_open + fd_write\0A\00", section ".addr_0x400", align 1

declare i32 @fd_prestat_get(i32, i32)

declare i32 @fd_write(i32, i32, i32, i32)

declare i32 @path_open(i32, i32, i32, i32, i32, i64, i64, i32, i32)

declare i32 @fd_close(i32)

; Function Attrs: null_pointer_is_valid
define void @_start() #0 {
allocator:
  %new_137 = call i32 @find_preopen()
  %.not = icmp eq i32 %new_137, -1
  br i1 %.not, label %blk_exit2, label %brif_next

blk_exit2:                                        ; preds = %allocator
  call void @print(i32 1042)
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit2, %brif_next
  ret void

brif_next:                                        ; preds = %allocator
  call void @print(i32 1026)
  %new_182 = call i32 @write_file(i32 %new_137)
  %new_186 = sext i32 %new_182 to i64
  call void @print_int(i64 %new_186)
  call void @print(i32 1064)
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
  %new_262 = icmp eq i32 %stack_-20.0, 0
  %new_422 = icmp ugt i32 %stack_-16.0, 15
  %narrow = select i1 %new_262, i1 true, i1 %new_422
  br i1 %narrow, label %blk_exit5, label %brif_next7

blk_exit5:                                        ; preds = %loop_entry
  ret i32 %stack_-12.0

brif_next7:                                       ; preds = %loop_entry
  %new_327 = call i32 @fd_prestat_get(i32 %stack_-16.0, i32 %0)
  %new_334 = and i32 %new_327, 65535
  %new_341 = icmp eq i32 %new_334, 0
  br i1 %new_341, label %blk_exit10, label %blk_exit9

blk_exit10:                                       ; preds = %brif_next7
  %new_345 = getelementptr inbounds [1 x i8], [1 x i8]* %stack_-8, i32 0, i32 0
  %new_349 = load i8, i8* %new_345, align 1
  %brif_val17.not = icmp eq i8 %new_349, 0
  br i1 %brif_val17.not, label %blk_exit9, label %blk_exit16

blk_exit16:                                       ; preds = %blk_exit10
  %new_387 = add i32 %stack_-16.0, 1
  br label %blk_exit9

blk_exit9:                                        ; preds = %brif_next7, %blk_exit10, %blk_exit16
  %stack_-12.1 = phi i32 [ %stack_-12.0, %blk_exit16 ], [ %stack_-16.0, %blk_exit10 ], [ %stack_-12.0, %brif_next7 ]
  %stack_-16.1 = phi i32 [ %new_387, %blk_exit16 ], [ %stack_-16.0, %blk_exit10 ], [ %stack_-16.0, %brif_next7 ]
  %stack_-20.1 = phi i32 [ %stack_-20.0, %blk_exit16 ], [ 0, %blk_exit10 ], [ 0, %brif_next7 ]
  br label %loop_entry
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
  %new_517 = call i32 @str_len(i32 %_arg_0)
  %new_566 = call i32 @fd_write(i32 1, i32 %1, i32 1, i32 %0)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal i32 @write_file(i32 %_arg_0) #0 {
allocator:
  %stack_-24 = alloca i32, align 4, !notdec.alloc_size !2
  %stack_-12 = alloca i32, align 4, !notdec.alloc_size !2
  %stack_-8 = alloca i32, align 4, !notdec.alloc_size !2
  %0 = ptrtoint i32* %stack_-8 to i32
  %new_602 = bitcast i32* %stack_-12 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_602, i8 0, i64 8, i1 true)
  %new_723 = call i32 @path_open(i32 %_arg_0, i32 0, i32 1072, i32 16, i32 9, i64 64, i64 0, i32 0, i32 %0)
  %new_730 = and i32 %new_723, 65535
  %brif_val.not = icmp eq i32 %new_730, 0
  br i1 %brif_val.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %allocator
  %1 = ptrtoint i32* %stack_-12 to i32
  %2 = ptrtoint i32* %stack_-24 to i32
  store i32 1104, i32* %stack_-24, align 4
  %new_777 = load i32, i32* %stack_-8, align 4
  %new_810 = call i32 @fd_write(i32 %new_777, i32 %2, i32 1, i32 %1)
  %new_817 = and i32 %new_810, 65535
  %brif_val10.not = icmp eq i32 %new_817, 0
  %new_832 = load i32, i32* %stack_-12, align 4
  %spec.select = select i1 %brif_val10.not, i32 %new_832, i32 -2
  %new_840 = load i32, i32* %stack_-8, align 4
  %new_844 = call i32 @fd_close(i32 %new_840)
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %allocator
  %stack_-28.0 = phi i32 [ %spec.select, %brif_next ], [ -1, %allocator ]
  ret i32 %stack_-28.0
}

; Function Attrs: null_pointer_is_valid
define internal void @print_int(i64 %_arg_0) #0 {
allocator:
  %brif_val.not = icmp slt i64 %_arg_0, 0
  br i1 %brif_val.not, label %brif_next, label %blk_exit2

brif_next:                                        ; preds = %allocator
  call void @print(i32 1024)
  %new_904 = sub i64 0, %_arg_0
  call void @print_num(i64 %new_904)
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit2, %brif_next
  ret void

blk_exit2:                                        ; preds = %allocator
  call void @print_num(i64 %_arg_0)
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal i32 @str_len(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !3
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_923 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_923, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_936 = inttoptr i32 %calcOffset1 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_997, %brif_next ]
  store i32 %storemerge, i32* %new_936, align 4
  %new_960 = load i32, i32* %new_923, align 4
  %new_964 = add i32 %new_960, %storemerge
  %new_968 = inttoptr i32 %new_964 to i8*
  %new_972 = load i8, i8* %new_968, align 1
  %.not = icmp eq i8 %new_972, 0
  br i1 %.not, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  ret i32 %storemerge

brif_next:                                        ; preds = %loop_entry
  %new_997 = add i32 %storemerge, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define internal void @print_num(i64 %_arg_0) #0 {
allocator:
  %stack_-32 = alloca [2 x i8], align 1, !notdec.alloc_size !4
  %0 = ptrtoint [2 x i8]* %stack_-32 to i32
  %new_1069 = add i32 %0, 20
  %new_1073 = inttoptr i32 %new_1069 to i8*
  store i8 0, i8* %new_1073, align 1
  %.not = icmp eq i64 %_arg_0, 0
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %allocator
  %new_1117 = add i32 %0, 19
  %new_1121 = inttoptr i32 %new_1117 to i8*
  store i8 48, i8* %new_1121, align 1
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %allocator
  %stack_-36.0 = phi i32 [ 19, %brif_next ], [ 20, %allocator ]
  %.pre = phi i64 [ 0, %brif_next ], [ %_arg_0, %allocator ]
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next12, %blk_exit
  %stack_-8.0 = phi i64 [ %_arg_0, %blk_exit ], [ %new_1207, %brif_next12 ]
  %stack_-36.1 = phi i32 [ %stack_-36.0, %blk_exit ], [ %new_1164, %brif_next12 ]
  %phi_1138 = phi i64 [ %.pre, %blk_exit ], [ %new_1207, %brif_next12 ]
  %.not21 = icmp eq i64 %phi_1138, 0
  br i1 %.not21, label %blk_exit9, label %brif_next12

blk_exit9:                                        ; preds = %loop_entry
  %new_1153 = add i32 %stack_-36.1, %0
  call void @print(i32 %new_1153)
  ret void

brif_next12:                                      ; preds = %loop_entry
  %new_1164 = add i32 %stack_-36.1, -1
  %new_1172 = urem i64 %stack_-8.0, 10
  %new_1182 = trunc i64 %new_1172 to i8
  %new_1189 = add i8 %new_1182, 48
  %new_1193 = add i32 %new_1164, %0
  %new_1197 = inttoptr i32 %new_1193 to i8*
  store i8 %new_1189, i8* %new_1197, align 1
  %new_1207 = udiv i64 %stack_-8.0, 10
  br label %loop_entry
}

; Function Attrs: argmemonly nofree nounwind willreturn writeonly
declare void @llvm.memset.p0i8.i64(i8* nocapture writeonly, i8, i64, i1 immarg) #1

attributes #0 = { null_pointer_is_valid }
attributes #1 = { argmemonly nofree nounwind willreturn writeonly }

!0 = !{!"true"}
!1 = !{!"1"}
!2 = !{!"4"}
!3 = !{!"negative"}
!4 = !{!"2"}
