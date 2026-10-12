; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/05_random/05_random.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/05_random/05_random.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66576, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [12 x i8] c"xor=\00sum=\00\0A\00", section ".addr_0x400", align 1

declare i32 @random_get(i32, i32)

declare i32 @fd_write(i32, i32, i32, i32)

; Function Attrs: null_pointer_is_valid
define void @_start() #0 {
allocator:
  %stack_-24 = alloca [24 x i8], align 1, !notdec.alloc_size !1
  %0 = ptrtoint [24 x i8]* %stack_-24 to i32
  %calcOffset3 = add i32 %0, 16
  %calcOffset12 = add i32 %0, 20
  call void @fill(i32 %0)
  call void @print(i32 1029)
  %new_93 = inttoptr i32 %calcOffset3 to i32*
  %new_97 = load i32, i32* %new_93, align 4
  %new_101 = zext i32 %new_97 to i64
  call void @print_num(i64 %new_101)
  call void @print(i32 1034)
  call void @print(i32 1024)
  %new_124 = inttoptr i32 %calcOffset12 to i32*
  %new_128 = load i32, i32* %new_124, align 4
  %new_132 = zext i32 %new_128 to i64
  call void @print_num(i64 %new_132)
  call void @print(i32 1034)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @fill(i32 %_arg_0) #0 {
allocator:
  %new_196 = call i32 @random_get(i32 %_arg_0, i32 16)
  %calcOffset4 = add i32 %_arg_0, 16
  %new_222 = inttoptr i32 %calcOffset4 to i32*
  store i32 0, i32* %new_222, align 4
  %calcOffset6 = add i32 %_arg_0, 20
  %new_242 = inttoptr i32 %calcOffset6 to i32*
  store i32 0, i32* %new_242, align 4
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %stack_-8.0 = phi i32 [ 0, %allocator ], [ %new_369, %brif_next ]
  %new_269 = icmp ugt i32 %stack_-8.0, 15
  br i1 %new_269, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  ret void

brif_next:                                        ; preds = %loop_entry
  %new_277 = add i32 %stack_-8.0, %_arg_0
  %new_281 = inttoptr i32 %new_277 to i8*
  %new_285 = load i8, i8* %new_281, align 1
  %new_289 = zext i8 %new_285 to i32
  %new_307 = load i32, i32* %new_222, align 4
  %new_311 = add i32 %new_307, %new_289
  store i32 %new_311, i32* %new_222, align 4
  %new_333 = load i8, i8* %new_281, align 1
  %new_337 = zext i8 %new_333 to i32
  %new_352 = load i32, i32* %new_242, align 4
  %new_356 = xor i32 %new_352, %new_337
  store i32 %new_356, i32* %new_242, align 4
  %new_369 = add i32 %stack_-8.0, 1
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
  %new_444 = call i32 @str_len(i32 %_arg_0)
  %new_474 = call i32 @fd_write(i32 1, i32 %1, i32 1, i32 %0)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @print_num(i64 %_arg_0) #0 {
allocator:
  %stack_-32 = alloca [2 x i8], align 1, !notdec.alloc_size !3
  %0 = ptrtoint [2 x i8]* %stack_-32 to i32
  %new_537 = add i32 %0, 20
  %new_541 = inttoptr i32 %new_537 to i8*
  store i8 0, i8* %new_541, align 1
  %.not = icmp eq i64 %_arg_0, 0
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %allocator
  %new_585 = add i32 %0, 19
  %new_589 = inttoptr i32 %new_585 to i8*
  store i8 48, i8* %new_589, align 1
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %allocator
  %stack_-36.0 = phi i32 [ 19, %brif_next ], [ 20, %allocator ]
  %.pre = phi i64 [ 0, %brif_next ], [ %_arg_0, %allocator ]
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next12, %blk_exit
  %stack_-8.0 = phi i64 [ %_arg_0, %blk_exit ], [ %new_672, %brif_next12 ]
  %stack_-36.1 = phi i32 [ %stack_-36.0, %blk_exit ], [ %new_632, %brif_next12 ]
  %phi_606 = phi i64 [ %.pre, %blk_exit ], [ %new_672, %brif_next12 ]
  %.not21 = icmp eq i64 %phi_606, 0
  br i1 %.not21, label %blk_exit9, label %brif_next12

blk_exit9:                                        ; preds = %loop_entry
  %new_621 = add i32 %stack_-36.1, %0
  call void @print(i32 %new_621)
  ret void

brif_next12:                                      ; preds = %loop_entry
  %new_632 = add i32 %stack_-36.1, -1
  %new_640 = urem i64 %stack_-8.0, 10
  %new_647 = trunc i64 %new_640 to i8
  %new_654 = add i8 %new_647, 48
  %new_658 = add i32 %new_632, %0
  %new_662 = inttoptr i32 %new_658 to i8*
  store i8 %new_654, i8* %new_662, align 1
  %new_672 = udiv i64 %stack_-8.0, 10
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define internal i32 @str_len(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !4
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_696 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_696, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_709 = inttoptr i32 %calcOffset1 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_770, %brif_next ]
  store i32 %storemerge, i32* %new_709, align 4
  %new_733 = load i32, i32* %new_696, align 4
  %new_737 = add i32 %new_733, %storemerge
  %new_741 = inttoptr i32 %new_737 to i8*
  %new_745 = load i8, i8* %new_741, align 1
  %.not = icmp eq i8 %new_745, 0
  br i1 %.not, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  ret i32 %storemerge

brif_next:                                        ; preds = %loop_entry
  %new_770 = add i32 %storemerge, 1
  br label %loop_entry
}

attributes #0 = { null_pointer_is_valid }

!0 = !{!"true"}
!1 = !{!"24"}
!2 = !{!"4"}
!3 = !{!"2"}
!4 = !{!"negative"}
