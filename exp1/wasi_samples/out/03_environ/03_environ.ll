; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/03_environ/03_environ.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/03_environ/03_environ.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 68880, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [16 x i8] c"env count=\00  \00\0A\00", section ".addr_0x400", align 1

declare i32 @environ_sizes_get(i32, i32)

declare i32 @environ_get(i32, i32)

declare i32 @fd_write(i32, i32, i32, i32)

; Function Attrs: null_pointer_is_valid
define void @_start() #0 {
allocator:
  %stack_-12 = alloca i32, align 4, !notdec.alloc_size !1
  %stack_-8 = alloca i32, align 4, !notdec.alloc_size !1
  %0 = ptrtoint i32* %stack_-8 to i32
  %stack_-4 = alloca i32, align 4, !notdec.alloc_size !1
  %1 = ptrtoint i32* %stack_-4 to i32
  %new_104 = bitcast i32* %stack_-12 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_104, i8 0, i64 12, i1 true)
  %new_159 = call i32 @environ_sizes_get(i32 %1, i32 %0)
  %new_166 = and i32 %new_159, 65535
  %brif_val.not = icmp ne i32 %new_166, 0
  %new_181 = load i32, i32* %stack_-4, align 4
  %new_188 = icmp ugt i32 %new_181, 64
  %or.cond = select i1 %brif_val.not, i1 true, i1 %new_188
  %new_196 = load i32, i32* %stack_-8, align 4
  %new_203 = icmp ugt i32 %new_196, 2048
  %or.cond27 = select i1 %or.cond, i1 true, i1 %new_203
  br i1 %or.cond27, label %blk_exit, label %brif_next8

blk_exit:                                         ; preds = %loop_entry, %allocator
  ret void

brif_next8:                                       ; preds = %allocator
  %new_226 = call i32 @environ_get(i32 1040, i32 1296)
  call void @print(i32 1024)
  %new_233 = load i32, i32* %stack_-4, align 4
  %new_237 = zext i32 %new_233 to i64
  call void @print_num(i64 %new_237)
  call void @print(i32 1038)
  %.pre = load i32, i32* %stack_-12, align 4
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next18, %brif_next8
  %phi_254 = phi i32 [ %new_333, %brif_next18 ], [ %.pre, %brif_next8 ]
  %new_258 = load i32, i32* %stack_-4, align 4
  %.not = icmp uge i32 %phi_254, %new_258
  %new_269 = icmp ugt i32 %phi_254, 2
  %brif_val17.not.not = or i1 %.not, %new_269
  br i1 %brif_val17.not.not, label %blk_exit, label %brif_next18

brif_next18:                                      ; preds = %loop_entry
  call void @print(i32 1035)
  %new_297 = load i32, i32* %stack_-12, align 4
  %new_301 = shl i32 %new_297, 2
  %new_311 = add i32 %new_301, 1040
  %new_315 = inttoptr i32 %new_311 to i32*
  %new_319 = load i32, i32* %new_315, align 4
  call void @print(i32 %new_319)
  call void @print(i32 1038)
  %new_326 = load i32, i32* %stack_-12, align 4
  %new_333 = add i32 %new_326, 1
  store i32 %new_333, i32* %stack_-12, align 4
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
  %new_408 = call i32 @str_len(i32 %_arg_0)
  %new_438 = call i32 @fd_write(i32 1, i32 %1, i32 1, i32 %0)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @print_num(i64 %_arg_0) #0 {
allocator:
  %stack_-32 = alloca [2 x i8], align 1, !notdec.alloc_size !2
  %0 = ptrtoint [2 x i8]* %stack_-32 to i32
  %new_501 = add i32 %0, 20
  %new_505 = inttoptr i32 %new_501 to i8*
  store i8 0, i8* %new_505, align 1
  %.not = icmp eq i64 %_arg_0, 0
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %allocator
  %new_549 = add i32 %0, 19
  %new_553 = inttoptr i32 %new_549 to i8*
  store i8 48, i8* %new_553, align 1
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %allocator
  %stack_-36.0 = phi i32 [ 19, %brif_next ], [ 20, %allocator ]
  %.pre = phi i64 [ 0, %brif_next ], [ %_arg_0, %allocator ]
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next12, %blk_exit
  %stack_-8.0 = phi i64 [ %_arg_0, %blk_exit ], [ %new_636, %brif_next12 ]
  %stack_-36.1 = phi i32 [ %stack_-36.0, %blk_exit ], [ %new_596, %brif_next12 ]
  %phi_570 = phi i64 [ %.pre, %blk_exit ], [ %new_636, %brif_next12 ]
  %.not21 = icmp eq i64 %phi_570, 0
  br i1 %.not21, label %blk_exit9, label %brif_next12

blk_exit9:                                        ; preds = %loop_entry
  %new_585 = add i32 %stack_-36.1, %0
  call void @print(i32 %new_585)
  ret void

brif_next12:                                      ; preds = %loop_entry
  %new_596 = add i32 %stack_-36.1, -1
  %new_604 = urem i64 %stack_-8.0, 10
  %new_611 = trunc i64 %new_604 to i8
  %new_618 = add i8 %new_611, 48
  %new_622 = add i32 %new_596, %0
  %new_626 = inttoptr i32 %new_622 to i8*
  store i8 %new_618, i8* %new_626, align 1
  %new_636 = udiv i64 %stack_-8.0, 10
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define internal i32 @str_len(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !3
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_660 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_660, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_673 = inttoptr i32 %calcOffset1 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_734, %brif_next ]
  store i32 %storemerge, i32* %new_673, align 4
  %new_697 = load i32, i32* %new_660, align 4
  %new_701 = add i32 %new_697, %storemerge
  %new_705 = inttoptr i32 %new_701 to i8*
  %new_709 = load i8, i8* %new_705, align 1
  %.not = icmp eq i8 %new_709, 0
  br i1 %.not, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  ret i32 %storemerge

brif_next:                                        ; preds = %loop_entry
  %new_734 = add i32 %storemerge, 1
  br label %loop_entry
}

; Function Attrs: argmemonly nofree nounwind willreturn writeonly
declare void @llvm.memset.p0i8.i64(i8* nocapture writeonly, i8, i64, i1 immarg) #1

attributes #0 = { null_pointer_is_valid }
attributes #1 = { argmemonly nofree nounwind willreturn writeonly }

!0 = !{!"true"}
!1 = !{!"4"}
!2 = !{!"2"}
!3 = !{!"negative"}
