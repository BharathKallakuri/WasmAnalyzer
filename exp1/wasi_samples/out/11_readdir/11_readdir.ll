; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/11_readdir/11_readdir.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/11_readdir/11_readdir.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 67632, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [37 x i8] c"type=\00 name=\00no preopened directory\0A\00", section ".addr_0x400", align 1

declare i32 @fd_prestat_get(i32, i32)

declare i32 @fd_readdir(i32, i32, i32, i64, i32)

declare i32 @fd_write(i32, i32, i32, i32)

; Function Attrs: null_pointer_is_valid
define void @_start() #0 {
allocator:
  %new_105 = call i32 @find_preopen()
  %.not = icmp eq i32 %new_105, -1
  br i1 %.not, label %blk_exit2, label %brif_next

blk_exit2:                                        ; preds = %allocator
  call void @print(i32 1037)
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit2, %brif_next
  ret void

brif_next:                                        ; preds = %allocator
  call void @list(i32 %new_105)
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
  %new_195 = icmp eq i32 %stack_-20.0, 0
  %new_355 = icmp ugt i32 %stack_-16.0, 15
  %narrow = select i1 %new_195, i1 true, i1 %new_355
  br i1 %narrow, label %blk_exit5, label %brif_next7

blk_exit5:                                        ; preds = %loop_entry
  ret i32 %stack_-12.0

brif_next7:                                       ; preds = %loop_entry
  %new_260 = call i32 @fd_prestat_get(i32 %stack_-16.0, i32 %0)
  %new_267 = and i32 %new_260, 65535
  %new_274 = icmp eq i32 %new_267, 0
  br i1 %new_274, label %blk_exit10, label %blk_exit9

blk_exit10:                                       ; preds = %brif_next7
  %new_278 = getelementptr inbounds [1 x i8], [1 x i8]* %stack_-8, i32 0, i32 0
  %new_282 = load i8, i8* %new_278, align 1
  %brif_val17.not = icmp eq i8 %new_282, 0
  br i1 %brif_val17.not, label %blk_exit9, label %blk_exit16

blk_exit16:                                       ; preds = %blk_exit10
  %new_320 = add i32 %stack_-16.0, 1
  br label %blk_exit9

blk_exit9:                                        ; preds = %brif_next7, %blk_exit10, %blk_exit16
  %stack_-12.1 = phi i32 [ %stack_-12.0, %blk_exit16 ], [ %stack_-16.0, %blk_exit10 ], [ %stack_-12.0, %brif_next7 ]
  %stack_-16.1 = phi i32 [ %new_320, %blk_exit16 ], [ %stack_-16.0, %blk_exit10 ], [ %stack_-16.0, %brif_next7 ]
  %stack_-20.1 = phi i32 [ %stack_-20.0, %blk_exit16 ], [ 0, %blk_exit10 ], [ 0, %brif_next7 ]
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define internal void @list(i32 %_arg_0) #0 {
allocator:
  %stack_-96 = alloca [1 x i8], align 1, !notdec.alloc_size !1
  %0 = ptrtoint [1 x i8]* %stack_-96 to i32
  %stack_-12 = alloca i32, align 4, !notdec.alloc_size !2
  %stack_-8 = alloca i32, align 4, !notdec.alloc_size !2
  %1 = ptrtoint i32* %stack_-8 to i32
  %new_435 = bitcast i32* %stack_-12 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_435, i8 0, i64 8, i1 true)
  %new_525 = call i32 @fd_readdir(i32 %_arg_0, i32 1072, i32 1024, i64 0, i32 %1)
  %new_532 = and i32 %new_525, 65535
  %brif_val.not = icmp eq i32 %new_532, 0
  br i1 %brif_val.not, label %loop_entry, label %blk_exit

loop_entry:                                       ; preds = %allocator, %blk_exit22
  %stack_-24.0 = phi i32 [ 1, %allocator ], [ %stack_-24.1, %blk_exit22 ]
  %new_550 = icmp eq i32 %stack_-24.0, 0
  br i1 %new_550, label %blk_exit6, label %brif_next8

blk_exit6:                                        ; preds = %brif_next8, %loop_entry
  %_local_19.0 = phi i32 [ 0, %loop_entry ], [ %new_863, %brif_next8 ]
  %brif_val12.not.not = icmp eq i32 %_local_19.0, 0
  br i1 %brif_val12.not.not, label %blk_exit, label %brif_next13

brif_next13:                                      ; preds = %blk_exit6
  %new_565 = load i32, i32* %stack_-12, align 4
  %calcOffset17 = add i32 %new_565, 1088
  %new_596 = inttoptr i32 %calcOffset17 to i32*
  %new_600 = load i32, i32* %new_596, align 4
  %new_607 = add i32 %new_600, 24
  %new_628 = add i32 %new_565, %new_607
  %new_632 = load i32, i32* %stack_-8, align 4
  %.not = icmp ugt i32 %new_628, %new_632
  br i1 %.not, label %blk_exit22, label %blk_exit23

blk_exit22:                                       ; preds = %brif_next13, %blk_exit37
  %stack_-24.1 = phi i32 [ %stack_-24.0, %blk_exit37 ], [ 0, %brif_next13 ]
  br label %loop_entry

blk_exit23:                                       ; preds = %brif_next13
  %new_665.inv = icmp ult i32 %new_600, 63
  %spec.select = select i1 %new_665.inv, i32 %new_600, i32 63
  br label %loop_entry38

loop_entry38:                                     ; preds = %brif_next42, %blk_exit23
  %storemerge58 = phi i32 [ 0, %blk_exit23 ], [ %new_768, %brif_next42 ]
  %.not57 = icmp ult i32 %storemerge58, %spec.select
  br i1 %.not57, label %brif_next42, label %blk_exit37

brif_next42:                                      ; preds = %loop_entry38
  %new_714 = load i32, i32* %stack_-12, align 4
  %new_721 = add i32 %new_714, 24
  %new_725 = add i32 %new_721, %storemerge58
  %calcOffset45 = add i32 %new_725, 1072
  %new_736 = inttoptr i32 %calcOffset45 to i8*
  %new_740 = load i8, i8* %new_736, align 1
  %new_751 = add i32 %storemerge58, %0
  %new_755 = inttoptr i32 %new_751 to i8*
  store i8 %new_740, i8* %new_755, align 1
  %new_768 = add i32 %storemerge58, 1
  br label %loop_entry38

blk_exit37:                                       ; preds = %loop_entry38
  %new_779 = add i32 %spec.select, %0
  %new_783 = inttoptr i32 %new_779 to i8*
  store i8 0, i8* %new_783, align 1
  call void @print(i32 1024)
  %calcOffset53 = add i32 %new_565, 1092
  %new_806 = inttoptr i32 %calcOffset53 to i8*
  %new_810 = load i8, i8* %new_806, align 1
  %new_814 = zext i8 %new_810 to i64
  call void @print_num(i64 %new_814)
  call void @print(i32 1030)
  call void @print(i32 %0)
  call void @print(i32 1059)
  %new_834 = load i32, i32* %stack_-12, align 4
  %new_838 = add i32 %new_834, %new_607
  store i32 %new_838, i32* %stack_-12, align 4
  br label %blk_exit22

brif_next8:                                       ; preds = %loop_entry
  %new_844 = load i32, i32* %stack_-12, align 4
  %new_851 = add i32 %new_844, 24
  %new_855 = load i32, i32* %stack_-8, align 4
  %new_859 = icmp ule i32 %new_851, %new_855
  %new_863 = zext i1 %new_859 to i32
  br label %blk_exit6

blk_exit:                                         ; preds = %blk_exit6, %allocator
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
  %new_942 = call i32 @str_len(i32 %_arg_0)
  %new_972 = call i32 @fd_write(i32 1, i32 %1, i32 1, i32 %0)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @print_num(i64 %_arg_0) #0 {
allocator:
  %stack_-32 = alloca [2 x i8], align 1, !notdec.alloc_size !3
  %0 = ptrtoint [2 x i8]* %stack_-32 to i32
  %new_1035 = add i32 %0, 20
  %new_1039 = inttoptr i32 %new_1035 to i8*
  store i8 0, i8* %new_1039, align 1
  %.not = icmp eq i64 %_arg_0, 0
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %allocator
  %new_1083 = add i32 %0, 19
  %new_1087 = inttoptr i32 %new_1083 to i8*
  store i8 48, i8* %new_1087, align 1
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %allocator
  %stack_-36.0 = phi i32 [ 19, %brif_next ], [ 20, %allocator ]
  %.pre = phi i64 [ 0, %brif_next ], [ %_arg_0, %allocator ]
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next12, %blk_exit
  %stack_-8.0 = phi i64 [ %_arg_0, %blk_exit ], [ %new_1170, %brif_next12 ]
  %stack_-36.1 = phi i32 [ %stack_-36.0, %blk_exit ], [ %new_1130, %brif_next12 ]
  %phi_1104 = phi i64 [ %.pre, %blk_exit ], [ %new_1170, %brif_next12 ]
  %.not21 = icmp eq i64 %phi_1104, 0
  br i1 %.not21, label %blk_exit9, label %brif_next12

blk_exit9:                                        ; preds = %loop_entry
  %new_1119 = add i32 %stack_-36.1, %0
  call void @print(i32 %new_1119)
  ret void

brif_next12:                                      ; preds = %loop_entry
  %new_1130 = add i32 %stack_-36.1, -1
  %new_1138 = urem i64 %stack_-8.0, 10
  %new_1145 = trunc i64 %new_1138 to i8
  %new_1152 = add i8 %new_1145, 48
  %new_1156 = add i32 %new_1130, %0
  %new_1160 = inttoptr i32 %new_1156 to i8*
  store i8 %new_1152, i8* %new_1160, align 1
  %new_1170 = udiv i64 %stack_-8.0, 10
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define internal i32 @str_len(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !4
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1194 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1194, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1207 = inttoptr i32 %calcOffset1 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_1268, %brif_next ]
  store i32 %storemerge, i32* %new_1207, align 4
  %new_1231 = load i32, i32* %new_1194, align 4
  %new_1235 = add i32 %new_1231, %storemerge
  %new_1239 = inttoptr i32 %new_1235 to i8*
  %new_1243 = load i8, i8* %new_1239, align 1
  %.not = icmp eq i8 %new_1243, 0
  br i1 %.not, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  ret i32 %storemerge

brif_next:                                        ; preds = %loop_entry
  %new_1268 = add i32 %storemerge, 1
  br label %loop_entry
}

; Function Attrs: argmemonly nofree nounwind willreturn writeonly
declare void @llvm.memset.p0i8.i64(i8* nocapture writeonly, i8, i64, i1 immarg) #1

attributes #0 = { null_pointer_is_valid }
attributes #1 = { argmemonly nofree nounwind willreturn writeonly }

!0 = !{!"true"}
!1 = !{!"1"}
!2 = !{!"4"}
!3 = !{!"2"}
!4 = !{!"negative"}
