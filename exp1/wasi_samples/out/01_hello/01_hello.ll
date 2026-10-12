; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/01_hello/01_hello.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/exp1/wasi_samples/out/01_hello/01_hello.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66592, !notdec.stackpointer !0
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [17 x i8] c"hello from wasi\0A\00", section ".addr_0x400", align 1

declare i32 @fd_write(i32, i32, i32, i32)

; Function Attrs: null_pointer_is_valid
define void @_start() #0 {
allocator:
  %stack_-16 = alloca [8 x i8], align 1, !notdec.alloc_size !1
  %0 = ptrtoint [8 x i8]* %stack_-16 to i32
  %new_742 = add i32 %0, 4
  %stack_-8 = alloca i32, align 4, !notdec.alloc_size !2
  %1 = ptrtoint i32* %stack_-8 to i32
  store i32 1024, i32* %stack_-8, align 4
  %new_84 = call i32 @fd_write(i32 1, i32 %1, i32 1, i32 %new_742)
  ret void
}

attributes #0 = { null_pointer_is_valid }

!0 = !{!"true"}
!1 = !{!"8"}
!2 = !{!"4"}
