; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/08_file_rw/08_file_rw.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/08_file_rw/08_file_rw.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66624, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [54 x i8] c"roundtrip rc=\00-\00no preopened directory\0A\00ndtest_rw.bin\00", section ".addr_0x400", align 1

declare i32 @fd_prestat_get(i32, i32)

declare i32 @fd_write(i32, i32, i32, i32)

declare i32 @path_open(i32, i32, i32, i32, i32, i64, i64, i32, i32)

declare i32 @fd_seek(i32, i64, i32, i32)

declare i32 @fd_read(i32, i32, i32, i32)

declare i32 @fd_close(i32)

declare i32 @clock_time_get(i32, i64, i32)

; Function Attrs: null_pointer_is_valid
define void @_start() #0 {
allocator:
  %new_211 = call i32 @find_preopen()
  %.not = icmp eq i32 %new_211, -1
  br i1 %.not, label %blk_exit2, label %brif_next

blk_exit2:                                        ; preds = %allocator
  call void @print(i32 1040)
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit2, %brif_next
  ret void

brif_next:                                        ; preds = %allocator
  call void @print(i32 1024)
  %new_256 = call i32 @roundtrip(i32 %new_211)
  %new_260 = sext i32 %new_256 to i64
  call void @print_int(i64 %new_260)
  call void @print(i32 1062)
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
  %new_336 = icmp eq i32 %stack_-20.0, 0
  %new_496 = icmp ugt i32 %stack_-16.0, 15
  %narrow = select i1 %new_336, i1 true, i1 %new_496
  br i1 %narrow, label %blk_exit5, label %brif_next7

blk_exit5:                                        ; preds = %loop_entry
  ret i32 %stack_-12.0

brif_next7:                                       ; preds = %loop_entry
  %new_401 = call i32 @fd_prestat_get(i32 %stack_-16.0, i32 %0)
  %new_408 = and i32 %new_401, 65535
  %new_415 = icmp eq i32 %new_408, 0
  br i1 %new_415, label %blk_exit10, label %blk_exit9

blk_exit10:                                       ; preds = %brif_next7
  %new_419 = getelementptr inbounds [1 x i8], [1 x i8]* %stack_-8, i32 0, i32 0
  %new_423 = load i8, i8* %new_419, align 1
  %brif_val17.not = icmp eq i8 %new_423, 0
  br i1 %brif_val17.not, label %blk_exit9, label %blk_exit16

blk_exit16:                                       ; preds = %blk_exit10
  %new_461 = add i32 %stack_-16.0, 1
  br label %blk_exit9

blk_exit9:                                        ; preds = %brif_next7, %blk_exit10, %blk_exit16
  %stack_-12.1 = phi i32 [ %stack_-12.0, %blk_exit16 ], [ %stack_-16.0, %blk_exit10 ], [ %stack_-12.0, %brif_next7 ]
  %stack_-16.1 = phi i32 [ %new_461, %blk_exit16 ], [ %stack_-16.0, %blk_exit10 ], [ %stack_-16.0, %brif_next7 ]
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
  %new_591 = call i32 @str_len(i32 %_arg_0)
  %new_640 = call i32 @fd_write(i32 1, i32 %1, i32 1, i32 %0)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal i32 @roundtrip(i32 %_arg_0) #0 {
allocator:
  %stack_-80 = alloca [8 x i8], align 1, !notdec.alloc_size !3
  %0 = ptrtoint [8 x i8]* %stack_-80 to i32
  %stack_-72 = alloca i32, align 4, !notdec.alloc_size !2
  %1 = ptrtoint i32* %stack_-72 to i32
  %stack_-68 = alloca i32, align 4, !notdec.alloc_size !2
  %2 = ptrtoint i32* %stack_-68 to i32
  %stack_-64 = alloca i32, align 4, !notdec.alloc_size !2
  %3 = ptrtoint i32* %stack_-64 to i32
  %stack_-56 = alloca [17 x i8], align 1, !notdec.alloc_size !4
  %4 = ptrtoint [17 x i8]* %stack_-56 to i32
  %stack_-32 = alloca [17 x i8], align 1, !notdec.alloc_size !4
  %5 = ptrtoint [17 x i8]* %stack_-32 to i32
  %new_705 = getelementptr inbounds [8 x i8], [8 x i8]* %stack_-80, i32 0, i32 0
  call void @llvm.memset.p0i8.i64(i8* %new_705, i8 0, i64 16, i1 true)
  call void @record_fill(i32 %5)
  %new_826 = call i32 @path_open(i32 %_arg_0, i32 0, i32 1064, i32 13, i32 9, i64 70, i64 0, i32 0, i32 %2)
  %new_833 = and i32 %new_826, 65535
  %brif_val.not = icmp eq i32 %new_833, 0
  br i1 %brif_val.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %allocator
  store i32 %5, i32* %stack_-64, align 4
  %new_873 = load i32, i32* %stack_-68, align 4
  %new_899 = call i32 @fd_write(i32 %new_873, i32 %3, i32 1, i32 %1)
  %new_906 = and i32 %new_899, 65535
  %brif_val11.not = icmp eq i32 %new_906, 0
  %new_917 = load i32, i32* %stack_-72, align 4
  %.not = icmp eq i32 %new_917, 24
  %or.cond = select i1 %brif_val11.not, i1 %.not, i1 false
  br i1 %or.cond, label %brif_next15, label %blk_exit9

brif_next15:                                      ; preds = %brif_next
  %new_928 = load i32, i32* %stack_-68, align 4
  %new_957 = call i32 @fd_seek(i32 %new_928, i64 0, i32 0, i32 %0)
  store i32 %4, i32* %stack_-64, align 4
  %new_971 = load i32, i32* %stack_-68, align 4
  %new_997 = call i32 @fd_read(i32 %new_971, i32 %3, i32 1, i32 %1)
  %new_1004 = and i32 %new_997, 65535
  %brif_val22.not = icmp eq i32 %new_1004, 0
  %new_1015 = load i32, i32* %stack_-72, align 4
  %.not32 = icmp eq i32 %new_1015, 24
  %or.cond44 = select i1 %brif_val22.not, i1 %.not32, i1 false
  br i1 %or.cond44, label %brif_next26, label %blk_exit9

brif_next26:                                      ; preds = %brif_next15
  %new_1026 = call i32 @record_equal(i32 %5, i32 %4)
  %select_cond.not = icmp eq i32 %new_1026, 0
  %select_1037 = select i1 %select_cond.not, i32 -4, i32 0
  br label %blk_exit9

blk_exit9:                                        ; preds = %brif_next, %brif_next15, %brif_next26
  %stack_-84.0 = phi i32 [ %select_1037, %brif_next26 ], [ -3, %brif_next15 ], [ -2, %brif_next ]
  %new_1050 = load i32, i32* %stack_-68, align 4
  %new_1064 = call i32 @fd_close(i32 %new_1050)
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit9, %allocator
  %stack_-84.1 = phi i32 [ %stack_-84.0, %blk_exit9 ], [ -1, %allocator ]
  ret i32 %stack_-84.1
}

; Function Attrs: null_pointer_is_valid
define internal void @print_int(i64 %_arg_0) #0 {
allocator:
  %brif_val.not = icmp slt i64 %_arg_0, 0
  br i1 %brif_val.not, label %brif_next, label %blk_exit2

brif_next:                                        ; preds = %allocator
  call void @print(i32 1038)
  %new_1124 = sub i64 0, %_arg_0
  call void @print_num(i64 %new_1124)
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
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !5
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1143 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1143, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1156 = inttoptr i32 %calcOffset1 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_1217, %brif_next ]
  store i32 %storemerge, i32* %new_1156, align 4
  %new_1180 = load i32, i32* %new_1143, align 4
  %new_1184 = add i32 %new_1180, %storemerge
  %new_1188 = inttoptr i32 %new_1184 to i8*
  %new_1192 = load i8, i8* %new_1188, align 1
  %.not = icmp eq i8 %new_1192, 0
  br i1 %.not, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  ret i32 %storemerge

brif_next:                                        ; preds = %loop_entry
  %new_1217 = add i32 %storemerge, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define internal void @print_num(i64 %_arg_0) #0 {
allocator:
  %stack_-32 = alloca [2 x i8], align 1, !notdec.alloc_size !6
  %0 = ptrtoint [2 x i8]* %stack_-32 to i32
  %new_1289 = add i32 %0, 20
  %new_1293 = inttoptr i32 %new_1289 to i8*
  store i8 0, i8* %new_1293, align 1
  %.not = icmp eq i64 %_arg_0, 0
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %allocator
  %new_1337 = add i32 %0, 19
  %new_1341 = inttoptr i32 %new_1337 to i8*
  store i8 48, i8* %new_1341, align 1
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %allocator
  %stack_-36.0 = phi i32 [ 19, %brif_next ], [ 20, %allocator ]
  %.pre = phi i64 [ 0, %brif_next ], [ %_arg_0, %allocator ]
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next12, %blk_exit
  %stack_-8.0 = phi i64 [ %_arg_0, %blk_exit ], [ %new_1427, %brif_next12 ]
  %stack_-36.1 = phi i32 [ %stack_-36.0, %blk_exit ], [ %new_1384, %brif_next12 ]
  %phi_1358 = phi i64 [ %.pre, %blk_exit ], [ %new_1427, %brif_next12 ]
  %.not21 = icmp eq i64 %phi_1358, 0
  br i1 %.not21, label %blk_exit9, label %brif_next12

blk_exit9:                                        ; preds = %loop_entry
  %new_1373 = add i32 %stack_-36.1, %0
  call void @print(i32 %new_1373)
  ret void

brif_next12:                                      ; preds = %loop_entry
  %new_1384 = add i32 %stack_-36.1, -1
  %new_1392 = urem i64 %stack_-8.0, 10
  %new_1402 = trunc i64 %new_1392 to i8
  %new_1409 = add i8 %new_1402, 48
  %new_1413 = add i32 %new_1384, %0
  %new_1417 = inttoptr i32 %new_1413 to i8*
  store i8 %new_1409, i8* %new_1417, align 1
  %new_1427 = udiv i64 %stack_-8.0, 10
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define internal void @record_fill(i32 %_arg_0) #0 {
allocator:
  %new_1477 = inttoptr i32 %_arg_0 to i32*
  store i32 1313097027, i32* %new_1477, align 4
  %calcOffset5 = add i32 %_arg_0, 4
  %new_1508 = inttoptr i32 %calcOffset5 to i32*
  store i32 1, i32* %new_1508, align 4
  %new_1524 = add i32 %_arg_0, 8
  %new_1528 = inttoptr i32 %new_1524 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_1528, i8 0, i64 8, i1 true)
  %new_1573 = call i32 @clock_time_get(i32 1, i64 1, i32 %new_1524)
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %stack_-8.0 = phi i32 [ 0, %allocator ], [ %new_1645, %brif_next ]
  %new_1595 = icmp ugt i32 %stack_-8.0, 7
  br i1 %new_1595, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  ret void

brif_next:                                        ; preds = %loop_entry
  %new_1606 = add i32 %_arg_0, 16
  %new_1610 = add i32 %new_1606, %stack_-8.0
  %new_1614 = inttoptr i32 %new_1610 to i8*
  %new_1618 = trunc i32 %stack_-8.0 to i8
  %new_1622 = mul i8 %new_1618, 3
  %new_1632 = add i8 %new_1622, 1
  store i8 %new_1632, i8* %new_1614, align 1
  %new_1645 = add i32 %stack_-8.0, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define internal i32 @record_equal(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !5
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %new_1662 = add i32 %stack_addr, -16
  %calcOffset = add i32 %stack_addr, -4
  %new_1673 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1673, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1686 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1686, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1699 = inttoptr i32 %calcOffset2 to i32*
  store i32 0, i32* %new_1699, align 4
  %new_1719 = load i32, i32* %new_1673, align 4
  %new_1723 = inttoptr i32 %new_1719 to i32*
  %new_1727 = load i32, i32* %new_1723, align 4
  %new_1742 = load i32, i32* %new_1686, align 4
  %new_1746 = inttoptr i32 %new_1742 to i32*
  %new_1750 = load i32, i32* %new_1746, align 4
  %.not = icmp eq i32 %new_1727, %new_1750
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %allocator
  %calcOffset8 = add i32 %new_1719, 4
  %new_1765 = inttoptr i32 %calcOffset8 to i32*
  %new_1769 = load i32, i32* %new_1765, align 4
  %calcOffset10 = add i32 %new_1742, 4
  %new_1780 = inttoptr i32 %calcOffset10 to i32*
  %new_1784 = load i32, i32* %new_1780, align 4
  %.not35 = icmp eq i32 %new_1769, %new_1784
  br i1 %.not35, label %brif_next12, label %blk_exit

brif_next12:                                      ; preds = %brif_next
  %calcOffset14 = add i32 %new_1719, 8
  %new_1799 = inttoptr i32 %calcOffset14 to i64*
  %new_1803 = load i64, i64* %new_1799, align 8
  %calcOffset16 = add i32 %new_1742, 8
  %new_1814 = inttoptr i32 %calcOffset16 to i64*
  %new_1818 = load i64, i64* %new_1814, align 8
  %new_1822 = icmp eq i64 %new_1803, %new_1818
  %new_1826 = zext i1 %new_1822 to i32
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next12, %brif_next, %allocator
  %_local_16.0 = phi i32 [ %new_1826, %brif_next12 ], [ 0, %brif_next ], [ 0, %allocator ]
  %new_1834 = inttoptr i32 %new_1662 to i32*
  store i32 %_local_16.0, i32* %new_1834, align 4
  %.pre37 = load i32, i32* %new_1699, align 4
  br label %loop_entry

loop_entry:                                       ; preds = %blk_exit28, %blk_exit
  %phi_1844 = phi i32 [ %new_1916, %blk_exit28 ], [ %.pre37, %blk_exit ]
  %new_1851 = icmp ugt i32 %phi_1844, 7
  br i1 %new_1851, label %blk_exit18, label %brif_next21

blk_exit18:                                       ; preds = %loop_entry
  %new_1855 = load i32, i32* %new_1834, align 4
  ret i32 %new_1855

brif_next21:                                      ; preds = %loop_entry
  %new_1859 = load i32, i32* %new_1673, align 4
  %new_1866 = add i32 %new_1859, 16
  %new_1870 = add i32 %new_1866, %phi_1844
  %new_1874 = inttoptr i32 %new_1870 to i8*
  %new_1878 = load i8, i8* %new_1874, align 1
  %new_1882 = load i32, i32* %new_1686, align 4
  %new_1889 = add i32 %new_1882, 16
  %new_1893 = add i32 %new_1889, %phi_1844
  %new_1897 = inttoptr i32 %new_1893 to i8*
  %new_1901 = load i8, i8* %new_1897, align 1
  %.not36 = icmp eq i8 %new_1878, %new_1901
  br i1 %.not36, label %blk_exit28, label %brif_next30

blk_exit28:                                       ; preds = %brif_next30, %brif_next21
  %phi_1909 = phi i32 [ %.pre, %brif_next30 ], [ %phi_1844, %brif_next21 ]
  %new_1916 = add i32 %phi_1909, 1
  store i32 %new_1916, i32* %new_1699, align 4
  br label %loop_entry

brif_next30:                                      ; preds = %brif_next21
  store i32 0, i32* %new_1834, align 4
  %.pre = load i32, i32* %new_1699, align 4
  br label %blk_exit28
}

; Function Attrs: argmemonly nofree nounwind willreturn writeonly
declare void @llvm.memset.p0i8.i64(i8* nocapture writeonly, i8, i64, i1 immarg) #1

attributes #0 = { null_pointer_is_valid }
attributes #1 = { argmemonly nofree nounwind willreturn writeonly }

!0 = !{!"true"}
!1 = !{!"1"}
!2 = !{!"4"}
!3 = !{!"8"}
!4 = !{!"17"}
!5 = !{!"negative"}
!6 = !{!"2"}
