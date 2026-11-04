; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/wasm-call-graphs-main/microbenchmarks/cpp-vtable-layout-source-type-info//main.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/wasm-call-graphs-main/microbenchmarks/cpp-vtable-layout-source-type-info//main.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__notdec_global_0 = internal global i32 5243968, !notdec.stackpointer !0
@__notdec_mem0 = global [16777216 x i8] zeroinitializer
@__notdec_mem0_0x408 = internal global [1 x i8] c"\01", section ".addr_0x408", align 1
@__notdec_mem0_0x414 = internal global [1 x i8] c"\02", section ".addr_0x414", align 1
@__notdec_mem0_0x420 = internal global [1 x i8] c"\03", section ".addr_0x420", align 1
@__notdec_mem0_0x42c = internal global [1 x i8] c"\04", section ".addr_0x42c", align 1
@table_0 = global [6 x void ()*] [void ()* null, void ()* bitcast (i32 (i32)* @func_7 to void ()*), void ()* bitcast (i32 (i32)* @func_8 to void ()*), void ()* bitcast (i32 (i32)* @func_9 to void ()*), void ()* bitcast (i32 (i32)* @func_10 to void ()*), void ()* @func_3]

declare i32 @wasi_snapshot_preview1.args_sizes_get(i32, i32)

declare i32 @wasi_snapshot_preview1.args_get(i32, i32)

declare void @wasi_snapshot_preview1.proc_exit(i32)

; Function Attrs: null_pointer_is_valid
define internal void @func_3() #0 {
allocator:
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal i32 @func_4(i32 %_arg_0) #0 {
allocator:
  %stack_-16 = alloca i32, align 4, !notdec.alloc_size !1
  %stack_-8 = alloca i32, align 4, !notdec.alloc_size !1
  store i32 1032, i32* %stack_-8, align 4
  store i32 1044, i32* %stack_-16, align 4
  %select_cond.not = icmp eq i32 %_arg_0, 0
  %select_249.v = select i1 %select_cond.not, i32* %stack_-16, i32* %stack_-8
  %select_249 = ptrtoint i32* %select_249.v to i32
  %new_257 = load i32, i32* %select_249.v, align 4
  %new_261 = inttoptr i32 %new_257 to i32*
  %new_265 = load i32, i32* %new_261, align 4
  %0 = getelementptr [6 x void ()*], [6 x void ()*]* @table_0, i32 0, i32 %new_265
  %new_269 = bitcast void ()** %0 to i32 (i32)**
  %callind_funcptr4 = load i32 (i32)*, i32 (i32)** %new_269, align 4
  %new_277 = call i32 %callind_funcptr4(i32 %select_249)
  ret i32 %new_277
}

; Function Attrs: null_pointer_is_valid
define internal i32 @func_5(i32 %_arg_0) #0 {
allocator:
  %stack_-16 = alloca i32, align 4, !notdec.alloc_size !1
  %stack_-8 = alloca i32, align 4, !notdec.alloc_size !1
  store i32 1056, i32* %stack_-8, align 4
  store i32 1068, i32* %stack_-16, align 4
  %select_cond.not = icmp eq i32 %_arg_0, 0
  %select_335.v = select i1 %select_cond.not, i32* %stack_-16, i32* %stack_-8
  %select_335 = ptrtoint i32* %select_335.v to i32
  %new_343 = load i32, i32* %select_335.v, align 4
  %new_347 = inttoptr i32 %new_343 to i32*
  %new_351 = load i32, i32* %new_347, align 4
  %0 = getelementptr [6 x void ()*], [6 x void ()*]* @table_0, i32 0, i32 %new_351
  %new_355 = bitcast void ()** %0 to i32 (i32)**
  %callind_funcptr4 = load i32 (i32)*, i32 (i32)** %new_355, align 4
  %new_363 = call i32 %callind_funcptr4(i32 %select_335)
  ret i32 %new_363
}

; Function Attrs: null_pointer_is_valid
define internal i32 @func_6(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %new_370 = icmp sgt i32 %_arg_0, 1
  %new_374 = zext i1 %new_370 to i32
  %new_384 = call i32 @func_4(i32 %new_374)
  %new_388 = call i32 @func_5(i32 %new_374)
  %new_392 = add i32 %new_384, %new_388
  ret i32 %new_392
}

; Function Attrs: null_pointer_is_valid
define internal i32 @func_7(i32 %_arg_0) #0 {
allocator:
  ret i32 23
}

; Function Attrs: null_pointer_is_valid
define internal i32 @func_8(i32 %_arg_0) #0 {
allocator:
  ret i32 42
}

; Function Attrs: null_pointer_is_valid
define internal i32 @func_9(i32 %_arg_0) #0 {
allocator:
  ret i32 1
}

; Function Attrs: null_pointer_is_valid
define internal i32 @func_10(i32 %_arg_0) #0 {
allocator:
  ret i32 2
}

; Function Attrs: null_pointer_is_valid
define void @_start() #0 {
allocator:
  call void @func_3()
  %new_408 = call i32 @func_12()
  call void @func_17(i32 %new_408)
  unreachable
}

; Function Attrs: null_pointer_is_valid
define internal i32 @func_12() #0 {
allocator:
  %new_418 = call i32 @func_13()
  ret i32 %new_418
}

; Function Attrs: null_pointer_is_valid
define internal i32 @func_13() #0 {
allocator:
  %stack_-16 = alloca [8 x i8], align 1, !notdec.alloc_size !2
  %stack_-8 = alloca i32, align 4, !notdec.alloc_size !1
  %0 = ptrtoint i32* %stack_-8 to i32
  %stack_-4 = alloca i32, align 4, !notdec.alloc_size !1
  %1 = ptrtoint i32* %stack_-4 to i32
  %new_464 = call i32 @wasi_snapshot_preview1.args_sizes_get(i32 %1, i32 %0)
  %new_471 = icmp eq i32 %new_464, 0
  br i1 %new_471, label %ifblk, label %ifblk_exit

ifblk:                                            ; preds = %allocator
  %2 = ptrtoint [8 x i8]* %stack_-16 to i32
  %new_486 = load i32, i32* %stack_-4, align 4
  %brif_val1.not = icmp eq i32 %new_486, 0
  br i1 %brif_val1.not, label %ifblk_exit4, label %ifblk2

ifblk_exit4:                                      ; preds = %ifblk, %brif_next
  %_local_0.0 = phi i32 [ %2, %ifblk ], [ %new_534, %brif_next ]
  %ifblk_exit4_0 = phi i32 [ 0, %ifblk ], [ %new_612, %brif_next ]
  %new_505 = call i32 @func_14(i32 %ifblk_exit4_0, i32 %_local_0.0)
  ret i32 %new_505

ifblk2:                                           ; preds = %ifblk
  %new_509 = shl i32 %new_486, 2
  %new_519 = add i32 %new_509, 19
  %new_526 = and i32 %new_519, -16
  %alloc_mem = alloca i8, i32 %new_526, align 1
  %new_534 = ptrtoint i8* %alloc_mem to i32
  %new_549 = load i32, i32* %stack_-8, align 4
  %new_556 = add i32 %new_549, 15
  %new_563 = and i32 %new_556, -16
  %alloc_mem9 = alloca i8, i32 %new_563, align 1
  %new_571 = ptrtoint i8* %alloc_mem9 to i32
  %new_575 = add i32 %new_509, %new_534
  %new_579 = inttoptr i32 %new_575 to i32*
  store i32 0, i32* %new_579, align 4
  %new_601 = call i32 @wasi_snapshot_preview1.args_get(i32 %new_534, i32 %new_571)
  %brif_val7.not = icmp eq i32 %new_601, 0
  br i1 %brif_val7.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %ifblk2
  %new_612 = load i32, i32* %stack_-4, align 4
  br label %ifblk_exit4

blk_exit:                                         ; preds = %ifblk2
  call void @wasi_snapshot_preview1.proc_exit(i32 71)
  unreachable

ifblk_exit:                                       ; preds = %allocator
  call void @wasi_snapshot_preview1.proc_exit(i32 71)
  unreachable
}

; Function Attrs: null_pointer_is_valid
define internal i32 @func_14(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %new_625 = call i32 @func_6(i32 %_arg_0, i32 %_arg_1)
  ret i32 %new_625
}

; Function Attrs: null_pointer_is_valid
define internal void @func_15(i32 %_arg_0) #0 {
allocator:
  call void @wasi_snapshot_preview1.proc_exit(i32 %_arg_0)
  unreachable
}

; Function Attrs: null_pointer_is_valid
define internal void @func_16() #0 {
allocator:
  call void @func_18()
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @func_17(i32 %_arg_0) #0 {
allocator:
  call void @func_18()
  call void @func_16()
  call void @func_18()
  call void @func_15(i32 %_arg_0)
  unreachable
}

; Function Attrs: null_pointer_is_valid
define internal void @func_18() #0 {
allocator:
  ret void
}

; Function Attrs: null_pointer_is_valid
define i32 @stackSave() #0 {
allocator:
  %new_629 = load i32, i32* @__notdec_global_0, align 4
  ret i32 %new_629
}

; Function Attrs: null_pointer_is_valid
define void @stackRestore(i32 %_arg_0) #0 {
allocator:
  store i32 %_arg_0, i32* @__notdec_global_0, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define i32 @stackAlloc(i32 %_arg_0) #0 {
allocator:
  %new_633 = load i32, i32* @__notdec_global_0, align 4
  %new_637 = sub i32 %new_633, %_arg_0
  %new_644 = and i32 %new_637, -16
  store i32 %new_644, i32* @__notdec_global_0, align 4
  ret i32 %new_644
}

; Function Attrs: null_pointer_is_valid
define i32 @__errno_location() #0 {
allocator:
  ret i32 1072
}

attributes #0 = { null_pointer_is_valid }

!0 = !{!"true"}
!1 = !{!"4"}
!2 = !{!"8"}
