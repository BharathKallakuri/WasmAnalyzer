; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/tricky_14_early_return/tricky_14_early_return.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/tricky_14_early_return/tricky_14_early_return.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66592, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [29 x i8] c"-\00first negative at index \00\0A\00", section ".addr_0x400", align 1

declare i32 @fd_write(i32, i32, i32, i32)

; Function Attrs: null_pointer_is_valid
define void @_start() #0 {
allocator:
  %stack_-32 = alloca i32, align 4, !notdec.alloc_size !1
  %0 = ptrtoint i32* %stack_-32 to i32
  store i32 3, i32* %stack_-32, align 4
  call void @print(i32 1026)
  %new_162 = call i32 @first_negative(i32 %0, i32 5)
  %new_166 = sext i32 %new_162 to i64
  call void @print_int(i64 %new_166)
  call void @print(i32 1051)
  ret void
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
  %new_248 = call i32 @str_len(i32 %_arg_0)
  %new_278 = call i32 @fd_write(i32 1, i32 %1, i32 1, i32 %0)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal i32 @first_negative(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !2
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %new_293 = add i32 %stack_addr, -16
  %calcOffset = add i32 %stack_addr, -8
  %new_304 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_304, align 4
  %calcOffset1 = add i32 %stack_addr, -12
  %new_317 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_317, align 4
  %new_323 = inttoptr i32 %new_293 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %blk_exit9, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_409, %blk_exit9 ]
  store i32 %storemerge, i32* %new_323, align 4
  %new_344 = load i32, i32* %new_317, align 4
  %.not = icmp slt i32 %storemerge, %new_344
  br i1 %.not, label %brif_next, label %blk_exit3

brif_next:                                        ; preds = %loop_entry
  %new_363 = load i32, i32* %new_304, align 4
  %new_367 = shl i32 %storemerge, 2
  %new_374 = add i32 %new_363, %new_367
  %new_378 = inttoptr i32 %new_374 to i32*
  %new_382 = load i32, i32* %new_378, align 4
  %brif_val10.not = icmp slt i32 %new_382, 0
  br i1 %brif_val10.not, label %brif_next11, label %blk_exit9

brif_next11:                                      ; preds = %brif_next
  %calcOffset13 = add i32 %stack_addr, -4
  %new_400 = inttoptr i32 %calcOffset13 to i32*
  store i32 %storemerge, i32* %new_400, align 4
  br label %blk_exit

blk_exit9:                                        ; preds = %brif_next
  %new_409 = add i32 %storemerge, 1
  br label %loop_entry

blk_exit:                                         ; preds = %blk_exit3, %brif_next11
  %new_417 = phi i32 [ -1, %blk_exit3 ], [ %storemerge, %brif_next11 ]
  ret i32 %new_417

blk_exit3:                                        ; preds = %loop_entry
  %calcOffset16 = add i32 %stack_addr, -4
  %new_428 = inttoptr i32 %calcOffset16 to i32*
  store i32 -1, i32* %new_428, align 4
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal void @print_int(i64 %_arg_0) #0 {
allocator:
  %brif_val.not = icmp slt i64 %_arg_0, 0
  br i1 %brif_val.not, label %brif_next, label %blk_exit2

brif_next:                                        ; preds = %allocator
  call void @print(i32 1024)
  %new_489 = sub i64 0, %_arg_0
  call void @print_num(i64 %new_489)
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
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !2
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_508 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_508, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_521 = inttoptr i32 %calcOffset1 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_582, %brif_next ]
  store i32 %storemerge, i32* %new_521, align 4
  %new_545 = load i32, i32* %new_508, align 4
  %new_549 = add i32 %new_545, %storemerge
  %new_553 = inttoptr i32 %new_549 to i8*
  %new_557 = load i8, i8* %new_553, align 1
  %.not = icmp eq i8 %new_557, 0
  br i1 %.not, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  ret i32 %storemerge

brif_next:                                        ; preds = %loop_entry
  %new_582 = add i32 %storemerge, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define internal void @print_num(i64 %_arg_0) #0 {
allocator:
  %stack_-32 = alloca [2 x i8], align 1, !notdec.alloc_size !3
  %0 = ptrtoint [2 x i8]* %stack_-32 to i32
  %new_654 = add i32 %0, 20
  %new_658 = inttoptr i32 %new_654 to i8*
  store i8 0, i8* %new_658, align 1
  %.not = icmp eq i64 %_arg_0, 0
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %allocator
  %new_702 = add i32 %0, 19
  %new_706 = inttoptr i32 %new_702 to i8*
  store i8 48, i8* %new_706, align 1
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %allocator
  %stack_-36.0 = phi i32 [ 19, %brif_next ], [ 20, %allocator ]
  %.pre = phi i64 [ 0, %brif_next ], [ %_arg_0, %allocator ]
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next12, %blk_exit
  %stack_-8.0 = phi i64 [ %_arg_0, %blk_exit ], [ %new_792, %brif_next12 ]
  %stack_-36.1 = phi i32 [ %stack_-36.0, %blk_exit ], [ %new_749, %brif_next12 ]
  %phi_723 = phi i64 [ %.pre, %blk_exit ], [ %new_792, %brif_next12 ]
  %.not21 = icmp eq i64 %phi_723, 0
  br i1 %.not21, label %blk_exit9, label %brif_next12

blk_exit9:                                        ; preds = %loop_entry
  %new_738 = add i32 %stack_-36.1, %0
  call void @print(i32 %new_738)
  ret void

brif_next12:                                      ; preds = %loop_entry
  %new_749 = add i32 %stack_-36.1, -1
  %new_757 = urem i64 %stack_-8.0, 10
  %new_767 = trunc i64 %new_757 to i8
  %new_774 = add i8 %new_767, 48
  %new_778 = add i32 %new_749, %0
  %new_782 = inttoptr i32 %new_778 to i8*
  store i8 %new_774, i8* %new_782, align 1
  %new_792 = udiv i64 %stack_-8.0, 10
  br label %loop_entry
}

attributes #0 = { null_pointer_is_valid }

!0 = !{!"true"}
!1 = !{!"4"}
!2 = !{!"negative"}
!3 = !{!"2"}
