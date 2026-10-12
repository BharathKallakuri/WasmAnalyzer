; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/tricky_12_exit/tricky_12_exit.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/tricky_12_exit/tricky_12_exit.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66576, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [5 x i8] c"bye\0A\00", section ".addr_0x400", align 1

declare i32 @sched_yield()

declare void @proc_exit(i32)

declare i32 @fd_write(i32, i32, i32, i32)

; Function Attrs: null_pointer_is_valid
define void @_start() #0 {
allocator:
  %new_62 = call i32 @sched_yield()
  call void @print(i32 1024)
  call void @proc_exit(i32 3)
  unreachable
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
  %new_148 = call i32 @str_len(i32 %_arg_0)
  %new_178 = call i32 @fd_write(i32 1, i32 %1, i32 1, i32 %0)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal i32 @str_len(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !2
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_197 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_197, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_210 = inttoptr i32 %calcOffset1 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_271, %brif_next ]
  store i32 %storemerge, i32* %new_210, align 4
  %new_234 = load i32, i32* %new_197, align 4
  %new_238 = add i32 %new_234, %storemerge
  %new_242 = inttoptr i32 %new_238 to i8*
  %new_246 = load i8, i8* %new_242, align 1
  %.not = icmp eq i8 %new_246, 0
  br i1 %.not, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  ret i32 %storemerge

brif_next:                                        ; preds = %loop_entry
  %new_271 = add i32 %storemerge, 1
  br label %loop_entry
}

attributes #0 = { null_pointer_is_valid }

!0 = !{!"true"}
!1 = !{!"4"}
!2 = !{!"negative"}
