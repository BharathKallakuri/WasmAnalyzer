; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/13_struct_shared/13_struct_shared.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/13_struct_shared/13_struct_shared.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66576, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [9 x i8] c"total=\00\0A\00", section ".addr_0x400", align 1

declare i32 @fd_write(i32, i32, i32, i32)

; Function Attrs: null_pointer_is_valid
define void @_start() #0 {
allocator:
  %stack_-16 = alloca [12 x i8], align 1, !notdec.alloc_size !1
  %0 = ptrtoint [12 x i8]* %stack_-16 to i32
  call void @set_ab(i32 %0)
  call void @set_c(i32 %0, i32 4)
  call void @print(i32 1024)
  %new_96 = call i32 @total(i32 %0)
  %new_100 = zext i32 %new_96 to i64
  call void @print_num(i64 %new_100)
  call void @print(i32 1031)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @set_ab(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !2
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_128 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_128, align 4
  %new_134 = inttoptr i32 %_arg_0 to i32*
  store i32 1, i32* %new_134, align 4
  %new_154 = load i32, i32* %new_128, align 4
  %calcOffset4 = add i32 %new_154, 4
  %new_165 = inttoptr i32 %calcOffset4 to i32*
  store i32 2, i32* %new_165, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @set_c(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !2
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_189 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_189, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_202 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_202, align 4
  %new_223 = mul i32 %_arg_1, 10
  %new_241 = load i32, i32* %new_189, align 4
  %calcOffset4 = add i32 %new_241, 8
  %new_252 = inttoptr i32 %calcOffset4 to i32*
  store i32 %new_223, i32* %new_252, align 4
  ret void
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
  %new_327 = call i32 @str_len(i32 %_arg_0)
  %new_357 = call i32 @fd_write(i32 1, i32 %1, i32 1, i32 %0)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal i32 @total(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !2
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_376 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_376, align 4
  %new_382 = inttoptr i32 %_arg_0 to i32*
  %new_386 = load i32, i32* %new_382, align 4
  %calcOffset4 = add i32 %_arg_0, 4
  %new_412 = inttoptr i32 %calcOffset4 to i32*
  %new_416 = load i32, i32* %new_412, align 4
  %new_420 = add i32 %new_386, %new_416
  %calcOffset6 = add i32 %_arg_0, 8
  %new_431 = inttoptr i32 %calcOffset6 to i32*
  %new_435 = load i32, i32* %new_431, align 4
  %new_439 = add i32 %new_420, %new_435
  ret i32 %new_439
}

; Function Attrs: null_pointer_is_valid
define internal void @print_num(i64 %_arg_0) #0 {
allocator:
  %stack_-32 = alloca [2 x i8], align 1, !notdec.alloc_size !4
  %0 = ptrtoint [2 x i8]* %stack_-32 to i32
  %new_502 = add i32 %0, 20
  %new_506 = inttoptr i32 %new_502 to i8*
  store i8 0, i8* %new_506, align 1
  %.not = icmp eq i64 %_arg_0, 0
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %allocator
  %new_550 = add i32 %0, 19
  %new_554 = inttoptr i32 %new_550 to i8*
  store i8 48, i8* %new_554, align 1
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %allocator
  %stack_-36.0 = phi i32 [ 19, %brif_next ], [ 20, %allocator ]
  %.pre = phi i64 [ 0, %brif_next ], [ %_arg_0, %allocator ]
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next12, %blk_exit
  %stack_-8.0 = phi i64 [ %_arg_0, %blk_exit ], [ %new_637, %brif_next12 ]
  %stack_-36.1 = phi i32 [ %stack_-36.0, %blk_exit ], [ %new_597, %brif_next12 ]
  %phi_571 = phi i64 [ %.pre, %blk_exit ], [ %new_637, %brif_next12 ]
  %.not21 = icmp eq i64 %phi_571, 0
  br i1 %.not21, label %blk_exit9, label %brif_next12

blk_exit9:                                        ; preds = %loop_entry
  %new_586 = add i32 %stack_-36.1, %0
  call void @print(i32 %new_586)
  ret void

brif_next12:                                      ; preds = %loop_entry
  %new_597 = add i32 %stack_-36.1, -1
  %new_605 = urem i64 %stack_-8.0, 10
  %new_612 = trunc i64 %new_605 to i8
  %new_619 = add i8 %new_612, 48
  %new_623 = add i32 %new_597, %0
  %new_627 = inttoptr i32 %new_623 to i8*
  store i8 %new_619, i8* %new_627, align 1
  %new_637 = udiv i64 %stack_-8.0, 10
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define internal i32 @str_len(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !2
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_661 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_661, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_674 = inttoptr i32 %calcOffset1 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_735, %brif_next ]
  store i32 %storemerge, i32* %new_674, align 4
  %new_698 = load i32, i32* %new_661, align 4
  %new_702 = add i32 %new_698, %storemerge
  %new_706 = inttoptr i32 %new_702 to i8*
  %new_710 = load i8, i8* %new_706, align 1
  %.not = icmp eq i8 %new_710, 0
  br i1 %.not, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  ret i32 %storemerge

brif_next:                                        ; preds = %loop_entry
  %new_735 = add i32 %storemerge, 1
  br label %loop_entry
}

attributes #0 = { null_pointer_is_valid }

!0 = !{!"true"}
!1 = !{!"12"}
!2 = !{!"negative"}
!3 = !{!"4"}
!4 = !{!"2"}
