; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/Project/tests/fixtures/juliet/cwe121_44.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/Project/tests/fixtures/juliet/cwe121_44.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66688, !notdec.stackpointer !0
@__notdec_global_1 = constant i32 1120
@__notdec_global_2 = constant i32 1124
@__notdec_global_3 = constant i32 1128
@__notdec_global_4 = constant i32 1024
@__notdec_global_5 = constant i32 1028
@__notdec_global_6 = constant i32 1032
@__notdec_global_7 = constant i32 1136
@__notdec_global_8 = constant i32 1148
@__notdec_global_9 = constant i32 1140
@__notdec_global_10 = constant i32 1024
@__notdec_global_11 = constant i32 1152
@__notdec_global_12 = constant i32 1152
@__notdec_global_13 = constant i32 66688
@__notdec_global_14 = constant i32 1024
@__notdec_global_15 = constant i32 66688
@__notdec_global_16 = constant i32 131072
@__notdec_global_17 = constant i32 0
@__notdec_global_18 = constant i32 1
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [96 x i8] c"\01\00\00\00\00\00\00\00\05\00\00\00ERROR: Array index is out-of-bounds\00ERROR: Array index is negative.\00fgets() failed.\00", section ".addr_0x400", align 1
@__notdec_mem0_0x460 = internal global [24 x i8] c"x\04\00\00x\04\00\00x\04\00\0042\00\00\01\00\00\00\05\00\00\00", section ".addr_0x460", align 1
@table_0 = global [4 x void ()*] [void ()* null, void ()* bitcast (void (i32)* @badSink to void ()*), void ()* bitcast (void (i32)* @goodG2BSink to void ()*), void ()* bitcast (void (i32)* @goodB2GSink to void ()*)]

; Function Attrs: null_pointer_is_valid
define void @__wasm_call_ctors() #0 {
allocator:
  ret void
}

; Function Attrs: null_pointer_is_valid
define i32 @getenv(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_298 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_298, align 4
  ret i32 1132
}

; Function Attrs: null_pointer_is_valid
define i32 @fgets(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_322 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_322, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_335 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_335, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_348 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_348, align 4
  %calcOffset3 = add i32 %stack_addr, -8
  %new_361 = inttoptr i32 %calcOffset3 to i32*
  %new_365 = load i32, i32* %new_361, align 4
  %new_372 = icmp slt i32 %new_365, 1
  br i1 %new_372, label %allocator.blk_exit_crit_edge, label %brif_next

allocator.blk_exit_crit_edge:                     ; preds = %allocator
  %.pre = add i32 %stack_addr, -4
  %.pre9 = inttoptr i32 %.pre to i32*
  br label %blk_exit

blk_exit:                                         ; preds = %allocator.blk_exit_crit_edge, %brif_next
  %.pre-phi = phi i32* [ %.pre9, %allocator.blk_exit_crit_edge ], [ %new_402, %brif_next ]
  %new_391 = load i32, i32* %.pre-phi, align 4
  ret i32 %new_391

brif_next:                                        ; preds = %allocator
  %calcOffset4 = add i32 %stack_addr, -4
  %new_402 = inttoptr i32 %calcOffset4 to i32*
  %new_406 = load i32, i32* %new_402, align 4
  %new_410 = inttoptr i32 %new_406 to i8*
  store i8 53, i8* %new_410, align 1
  %new_419 = load i32, i32* %new_402, align 4
  %calcOffset7 = add i32 %new_419, 1
  %new_430 = inttoptr i32 %calcOffset7 to i8*
  store i8 0, i8* %new_430, align 1
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define i32 @printf(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_454 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_454, align 4
  ret i32 1
}

; Function Attrs: null_pointer_is_valid
define i32 @snprintf(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2, i32 %_arg_3) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_478 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_478, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_491 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_491, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_504 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_504, align 4
  ret i32 1
}

; Function Attrs: null_pointer_is_valid
define i32 @atoi(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -8
  %new_528 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_528, align 4
  %calcOffset1 = add i32 %stack_addr, -12
  %new_541 = inttoptr i32 %calcOffset1 to i32*
  store i32 0, i32* %new_541, align 4
  %calcOffset2 = add i32 %stack_addr, -8
  %new_557 = inttoptr i32 %calcOffset2 to i32*
  %new_561 = load i32, i32* %new_557, align 4
  %.not = icmp eq i32 %new_561, 0
  br i1 %.not, label %brif_next, label %loop_entry

brif_next:                                        ; preds = %allocator
  %calcOffset4 = add i32 %stack_addr, -4
  %new_579 = inttoptr i32 %calcOffset4 to i32*
  store i32 0, i32* %new_579, align 4
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit12, %brif_next
  %.pre-phi = phi i32* [ %new_668, %blk_exit12 ], [ %new_579, %brif_next ]
  %new_592 = load i32, i32* %.pre-phi, align 4
  ret i32 %new_592

loop_entry:                                       ; preds = %allocator, %brif_next14
  %phi_596 = phi i32 [ %new_561, %allocator ], [ %new_726, %brif_next14 ]
  %new_600 = inttoptr i32 %phi_596 to i8*
  %new_604 = load i8, i8* %new_600, align 1
  %new_611 = icmp slt i8 %new_604, 48
  %new_618 = icmp slt i8 %new_604, 58
  %new_622 = zext i1 %new_618 to i32
  %_local_25.0 = select i1 %new_611, i32 0, i32 %new_622
  %brif_val13.not.not = icmp eq i32 %_local_25.0, 0
  br i1 %brif_val13.not.not, label %blk_exit12, label %brif_next14

blk_exit12:                                       ; preds = %loop_entry
  %calcOffset21 = add i32 %stack_addr, -12
  %new_653 = inttoptr i32 %calcOffset21 to i32*
  %new_657 = load i32, i32* %new_653, align 4
  %calcOffset22 = add i32 %stack_addr, -4
  %new_668 = inttoptr i32 %calcOffset22 to i32*
  store i32 %new_657, i32* %new_668, align 4
  br label %blk_exit

brif_next14:                                      ; preds = %loop_entry
  %calcOffset15 = add i32 %stack_addr, -12
  %new_681 = inttoptr i32 %calcOffset15 to i32*
  %new_685 = load i32, i32* %new_681, align 4
  %new_689 = mul i32 %new_685, 10
  %new_696 = sext i8 %new_604 to i32
  %new_709 = add nsw i32 %new_696, -48
  %new_713 = add i32 %new_689, %new_709
  store i32 %new_713, i32* %new_681, align 4
  %new_719 = load i32, i32* %new_557, align 4
  %new_726 = add i32 %new_719, 1
  store i32 %new_726, i32* %new_557, align 4
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @strlen(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -8
  %new_747 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_747, align 4
  %calcOffset1 = add i32 %stack_addr, -12
  %new_760 = inttoptr i32 %calcOffset1 to i32*
  store i32 0, i32* %new_760, align 4
  %calcOffset2 = add i32 %stack_addr, -8
  %new_776 = inttoptr i32 %calcOffset2 to i32*
  %new_780 = load i32, i32* %new_776, align 4
  %.not = icmp eq i32 %new_780, 0
  br i1 %.not, label %brif_next, label %loop_entry

brif_next:                                        ; preds = %allocator
  %calcOffset4 = add i32 %stack_addr, -4
  %new_798 = inttoptr i32 %calcOffset4 to i32*
  store i32 0, i32* %new_798, align 4
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit5, %brif_next
  %.pre-phi = phi i32* [ %new_865, %blk_exit5 ], [ %new_798, %brif_next ]
  %new_811 = load i32, i32* %.pre-phi, align 4
  ret i32 %new_811

loop_entry:                                       ; preds = %allocator, %brif_next10
  %phi_815 = phi i32 [ %new_780, %allocator ], [ %.pre, %brif_next10 ]
  %new_822 = add i32 %phi_815, 1
  store i32 %new_822, i32* %new_776, align 4
  %new_828 = inttoptr i32 %phi_815 to i8*
  %new_832 = load i8, i8* %new_828, align 1
  %.not16 = icmp eq i8 %new_832, 0
  br i1 %.not16, label %blk_exit5, label %brif_next10

blk_exit5:                                        ; preds = %loop_entry
  %calcOffset13 = add i32 %stack_addr, -12
  %new_850 = inttoptr i32 %calcOffset13 to i32*
  %new_854 = load i32, i32* %new_850, align 4
  %calcOffset14 = add i32 %stack_addr, -4
  %new_865 = inttoptr i32 %calcOffset14 to i32*
  store i32 %new_854, i32* %new_865, align 4
  br label %blk_exit

brif_next10:                                      ; preds = %loop_entry
  %calcOffset11 = add i32 %stack_addr, -12
  %new_878 = inttoptr i32 %calcOffset11 to i32*
  %new_882 = load i32, i32* %new_878, align 4
  %new_889 = add i32 %new_882, 1
  store i32 %new_889, i32* %new_878, align 4
  %.pre = load i32, i32* %new_776, align 4
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @strcpy(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_914 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_914, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_927 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_927, align 4
  %calcOffset2 = add i32 %stack_addr, -4
  %new_940 = inttoptr i32 %calcOffset2 to i32*
  %new_944 = load i32, i32* %new_940, align 4
  %calcOffset3 = add i32 %stack_addr, -12
  %new_955 = inttoptr i32 %calcOffset3 to i32*
  store i32 %new_944, i32* %new_955, align 4
  br label %loop_entry

loop_entry:                                       ; preds = %loop_entry, %allocator
  %calcOffset4 = add i32 %stack_addr, -8
  %new_968 = inttoptr i32 %calcOffset4 to i32*
  %new_972 = load i32, i32* %new_968, align 4
  %new_979 = add i32 %new_972, 1
  store i32 %new_979, i32* %new_968, align 4
  %new_985 = inttoptr i32 %new_972 to i8*
  %new_989 = load i8, i8* %new_985, align 1
  %new_993 = load i32, i32* %new_955, align 4
  %new_1000 = add i32 %new_993, 1
  store i32 %new_1000, i32* %new_955, align 4
  %new_1004 = inttoptr i32 %new_993 to i8*
  store i8 %new_989, i8* %new_1004, align 1
  %.not = icmp eq i8 %new_989, 0
  br i1 %.not, label %blk_exit, label %loop_entry

blk_exit:                                         ; preds = %loop_entry
  %new_1017 = load i32, i32* %new_940, align 4
  ret i32 %new_1017
}

; Function Attrs: null_pointer_is_valid
define i32 @strncpy(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %new_1032 = add i32 %stack_addr, -16
  %calcOffset = add i32 %stack_addr, -4
  %new_1043 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1043, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1056 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1056, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1069 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_1069, align 4
  %new_1075 = inttoptr i32 %new_1032 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next11, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_1271, %brif_next11 ]
  store i32 %storemerge, i32* %new_1075, align 4
  %new_1085 = load i32, i32* %new_1069, align 4
  %.not = icmp ult i32 %storemerge, %new_1085
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %loop_entry
  %calcOffset6 = add i32 %stack_addr, -8
  %new_1100 = inttoptr i32 %calcOffset6 to i32*
  %new_1104 = load i32, i32* %new_1100, align 4
  %new_1108 = add i32 %new_1104, %storemerge
  %new_1112 = inttoptr i32 %new_1108 to i8*
  %new_1116 = load i8, i8* %new_1112, align 1
  %new_1123 = icmp ne i8 %new_1116, 0
  %new_1127 = zext i1 %new_1123 to i32
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %loop_entry
  %_local_15.0 = phi i32 [ %new_1127, %brif_next ], [ 0, %loop_entry ]
  %brif_val10.not.not = icmp eq i32 %_local_15.0, 0
  br i1 %brif_val10.not.not, label %loop_entry21, label %brif_next11

loop_entry21:                                     ; preds = %blk_exit, %brif_next25
  %phi_1142 = phi i32 [ %new_1085, %blk_exit ], [ %.pre33, %brif_next25 ]
  %phi_1146 = phi i32 [ %storemerge, %blk_exit ], [ %new_1189, %brif_next25 ]
  %.not32 = icmp ult i32 %phi_1146, %phi_1142
  br i1 %.not32, label %brif_next25, label %blk_exit20

brif_next25:                                      ; preds = %loop_entry21
  %calcOffset26 = add i32 %stack_addr, -4
  %new_1161 = inttoptr i32 %calcOffset26 to i32*
  %new_1165 = load i32, i32* %new_1161, align 4
  %new_1169 = add i32 %new_1165, %phi_1146
  %new_1173 = inttoptr i32 %new_1169 to i8*
  store i8 0, i8* %new_1173, align 1
  %new_1182 = load i32, i32* %new_1075, align 4
  %new_1189 = add i32 %new_1182, 1
  store i32 %new_1189, i32* %new_1075, align 4
  %.pre33 = load i32, i32* %new_1069, align 4
  br label %loop_entry21

blk_exit20:                                       ; preds = %loop_entry21
  %calcOffset31 = add i32 %stack_addr, -4
  %new_1204 = inttoptr i32 %calcOffset31 to i32*
  %new_1208 = load i32, i32* %new_1204, align 4
  ret i32 %new_1208

brif_next11:                                      ; preds = %blk_exit
  %calcOffset12 = add i32 %stack_addr, -8
  %new_1219 = inttoptr i32 %calcOffset12 to i32*
  %new_1223 = load i32, i32* %new_1219, align 4
  %new_1227 = add i32 %new_1223, %storemerge
  %new_1231 = inttoptr i32 %new_1227 to i8*
  %new_1235 = load i8, i8* %new_1231, align 1
  %calcOffset15 = add i32 %stack_addr, -4
  %new_1246 = inttoptr i32 %calcOffset15 to i32*
  %new_1250 = load i32, i32* %new_1246, align 4
  %new_1254 = add i32 %new_1250, %storemerge
  %new_1258 = inttoptr i32 %new_1254 to i8*
  store i8 %new_1235, i8* %new_1258, align 1
  %new_1264 = load i32, i32* %new_1075, align 4
  %new_1271 = add i32 %new_1264, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @strcat(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1341 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1341, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1354 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1354, align 4
  %calcOffset2 = add i32 %stack_addr, -4
  %new_1367 = inttoptr i32 %calcOffset2 to i32*
  %new_1371 = load i32, i32* %new_1367, align 4
  %calcOffset3 = add i32 %stack_addr, -12
  %new_1382 = inttoptr i32 %calcOffset3 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ %new_1371, %allocator ], [ %new_1470, %brif_next ]
  store i32 %storemerge, i32* %new_1382, align 4
  %new_1392 = inttoptr i32 %storemerge to i8*
  %new_1396 = load i8, i8* %new_1392, align 1
  %.not = icmp eq i8 %new_1396, 0
  br i1 %.not, label %loop_entry9, label %brif_next

loop_entry9:                                      ; preds = %loop_entry9, %loop_entry
  %calcOffset10 = add i32 %stack_addr, -8
  %new_1414 = inttoptr i32 %calcOffset10 to i32*
  %new_1418 = load i32, i32* %new_1414, align 4
  %new_1425 = add i32 %new_1418, 1
  store i32 %new_1425, i32* %new_1414, align 4
  %new_1431 = inttoptr i32 %new_1418 to i8*
  %new_1435 = load i8, i8* %new_1431, align 1
  %new_1439 = load i32, i32* %new_1382, align 4
  %new_1446 = add i32 %new_1439, 1
  store i32 %new_1446, i32* %new_1382, align 4
  %new_1450 = inttoptr i32 %new_1439 to i8*
  store i8 %new_1435, i8* %new_1450, align 1
  %.not19 = icmp eq i8 %new_1435, 0
  br i1 %.not19, label %blk_exit8, label %loop_entry9

blk_exit8:                                        ; preds = %loop_entry9
  %new_1463 = load i32, i32* %new_1367, align 4
  ret i32 %new_1463

brif_next:                                        ; preds = %loop_entry
  %new_1470 = add i32 %storemerge, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @strncat(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %new_1485 = add i32 %stack_addr, -16
  %calcOffset = add i32 %stack_addr, -4
  %new_1496 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1496, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1509 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1509, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1522 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_1522, align 4
  %calcOffset3 = add i32 %stack_addr, -4
  %new_1535 = inttoptr i32 %calcOffset3 to i32*
  %new_1539 = load i32, i32* %new_1535, align 4
  %new_1543 = inttoptr i32 %new_1485 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ %new_1539, %allocator ], [ %new_1677, %brif_next ]
  store i32 %storemerge, i32* %new_1543, align 4
  %new_1553 = inttoptr i32 %storemerge to i8*
  %new_1557 = load i8, i8* %new_1553, align 1
  %.not = icmp eq i8 %new_1557, 0
  br i1 %.not, label %loop_entry9, label %brif_next

loop_entry9:                                      ; preds = %blk_exit12, %loop_entry
  %new_1568 = load i32, i32* %new_1522, align 4
  %new_1575 = add i32 %new_1568, -1
  store i32 %new_1575, i32* %new_1522, align 4
  %new_1582 = icmp eq i32 %new_1568, 0
  br i1 %new_1582, label %blk_exit12, label %brif_next14

blk_exit12:                                       ; preds = %brif_next14, %loop_entry9
  %_local_24.0 = phi i32 [ 0, %loop_entry9 ], [ %new_1670, %brif_next14 ]
  %brif_val22.not.not = icmp eq i32 %_local_24.0, 0
  br i1 %brif_val22.not.not, label %blk_exit21, label %loop_entry9

blk_exit21:                                       ; preds = %blk_exit12
  %new_1597 = load i32, i32* %new_1543, align 4
  %new_1601 = inttoptr i32 %new_1597 to i8*
  store i8 0, i8* %new_1601, align 1
  %new_1610 = load i32, i32* %new_1535, align 4
  ret i32 %new_1610

brif_next14:                                      ; preds = %loop_entry9
  %calcOffset15 = add i32 %stack_addr, -8
  %new_1621 = inttoptr i32 %calcOffset15 to i32*
  %new_1625 = load i32, i32* %new_1621, align 4
  %new_1632 = add i32 %new_1625, 1
  store i32 %new_1632, i32* %new_1621, align 4
  %new_1638 = inttoptr i32 %new_1625 to i8*
  %new_1642 = load i8, i8* %new_1638, align 1
  %new_1646 = load i32, i32* %new_1543, align 4
  %new_1653 = add i32 %new_1646, 1
  store i32 %new_1653, i32* %new_1543, align 4
  %new_1657 = inttoptr i32 %new_1646 to i8*
  store i8 %new_1642, i8* %new_1657, align 1
  %new_1666 = icmp ne i8 %new_1642, 0
  %new_1670 = zext i1 %new_1666 to i32
  br label %blk_exit12

brif_next:                                        ; preds = %loop_entry
  %new_1677 = add i32 %storemerge, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @memset(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %new_1695 = add i32 %stack_addr, -16
  %calcOffset = add i32 %stack_addr, -4
  %new_1706 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1706, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1719 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1719, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1732 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_1732, align 4
  %calcOffset3 = add i32 %stack_addr, -4
  %new_1745 = inttoptr i32 %calcOffset3 to i32*
  %new_1749 = load i32, i32* %new_1745, align 4
  %new_1753 = inttoptr i32 %new_1695 to i32*
  store i32 %new_1749, i32* %new_1753, align 4
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %new_1759 = load i32, i32* %new_1732, align 4
  %new_1766 = add i32 %new_1759, -1
  store i32 %new_1766, i32* %new_1732, align 4
  %new_1773 = icmp eq i32 %new_1759, 0
  br i1 %new_1773, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  %new_1777 = load i32, i32* %new_1745, align 4
  ret i32 %new_1777

brif_next:                                        ; preds = %loop_entry
  %calcOffset7 = add i32 %stack_addr, -8
  %new_1788 = inttoptr i32 %calcOffset7 to i32*
  %new_1792 = load i32, i32* %new_1788, align 4
  %new_1796 = load i32, i32* %new_1753, align 4
  %new_1803 = add i32 %new_1796, 1
  store i32 %new_1803, i32* %new_1753, align 4
  %new_1807 = inttoptr i32 %new_1796 to i8*
  %new_1811 = trunc i32 %new_1792 to i8
  store i8 %new_1811, i8* %new_1807, align 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @memcpy(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1832 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1832, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1845 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1845, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1858 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_1858, align 4
  %calcOffset3 = add i32 %stack_addr, -4
  %new_1871 = inttoptr i32 %calcOffset3 to i32*
  %calcOffset4 = add i32 %stack_addr, -16
  %new_1882 = inttoptr i32 %calcOffset4 to i32*
  %calcOffset6 = add i32 %stack_addr, -20
  %new_1893 = inttoptr i32 %calcOffset6 to i32*
  %new_1897 = ptrtoint [0 x i8]* %stack to i32
  %new_1904 = add i32 %new_1897, -8
  %new_1908 = inttoptr i32 %new_1904 to i8*
  %new_1912 = ptrtoint [0 x i8]* %stack to i32
  %new_1919 = add i32 %new_1912, -20
  %new_1923 = inttoptr i32 %new_1919 to i8*
  call void @llvm.memcpy.p0i8.p0i8.i64(i8* %new_1923, i8* %new_1908, i64 8, i1 true)
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %new_1948 = load i32, i32* %new_1858, align 4
  %new_1955 = add i32 %new_1948, -1
  store i32 %new_1955, i32* %new_1858, align 4
  %new_1962 = icmp eq i32 %new_1948, 0
  br i1 %new_1962, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  %new_1966 = load i32, i32* %new_1871, align 4
  ret i32 %new_1966

brif_next:                                        ; preds = %loop_entry
  %new_1970 = load i32, i32* %new_1893, align 4
  %new_1977 = add i32 %new_1970, 1
  store i32 %new_1977, i32* %new_1893, align 4
  %new_1983 = inttoptr i32 %new_1970 to i8*
  %new_1987 = load i8, i8* %new_1983, align 1
  %new_1991 = load i32, i32* %new_1882, align 4
  %new_1998 = add i32 %new_1991, 1
  store i32 %new_1998, i32* %new_1882, align 4
  %new_2004 = inttoptr i32 %new_1991 to i8*
  store i8 %new_1987, i8* %new_2004, align 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define void @printLine(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2025 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_2025, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define void @printIntLine(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2046 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_2046, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define void @printHexCharLine(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -1
  %new_2067 = inttoptr i32 %calcOffset to i8*
  %new_2071 = trunc i32 %_arg_0 to i8
  store i8 %new_2071, i8* %new_2067, align 1
  ret void
}

; Function Attrs: null_pointer_is_valid
define void @printFloatLine(float %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2092 = inttoptr i32 %calcOffset to float*
  store float %_arg_0, float* %new_2092, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define i32 @time(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1317 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1317, align 4
  ret i32 123456789
}

; Function Attrs: null_pointer_is_valid
define void @srand(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1296 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1296, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define i32 @rand() #0 {
allocator:
  ret i32 42
}

; Function Attrs: null_pointer_is_valid
define i32 @globalReturnsTrue() #0 {
allocator:
  ret i32 1
}

; Function Attrs: null_pointer_is_valid
define i32 @globalReturnsFalse() #0 {
allocator:
  ret i32 0
}

; Function Attrs: null_pointer_is_valid
define i32 @globalReturnsTrueOrFalse() #0 {
allocator:
  ret i32 1
}

; Function Attrs: null_pointer_is_valid
define void @CWE121_Stack_Based_Buffer_Overflow__CWE129_fgets_44_bad() #0 {
allocator:
  %stack = alloca [32 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [32 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -8
  %new_2125 = inttoptr i32 %calcOffset to i32*
  store i32 1, i32* %new_2125, align 4
  %calcOffset1 = add i32 %stack_addr, -4
  %new_2141 = inttoptr i32 %calcOffset1 to i32*
  store i32 -1, i32* %new_2141, align 4
  %calcOffset3 = add i32 %stack_addr, -24
  %new_2157 = ptrtoint [32 x i8]* %stack to i32
  %new_2164 = add i32 %new_2157, -24
  %new_2168 = inttoptr i32 %new_2164 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2168, i8 0, i64 14, i1 true)
  %new_2202 = load i32, i32* inttoptr (i32 1120 to i32*), align 32
  %new_2209 = call i32 @fgets(i32 %calcOffset3, i32 14, i32 %new_2202)
  %.not = icmp eq i32 %new_2209, 0
  br i1 %.not, label %blk_exit5, label %brif_next

blk_exit5:                                        ; preds = %allocator
  call void @printLine(i32 1104)
  %.pre = add i32 %stack_addr, -4
  %.pre10 = inttoptr i32 %.pre to i32*
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit5, %brif_next
  %.pre-phi = phi i32* [ %.pre10, %blk_exit5 ], [ %new_2276, %brif_next ]
  %calcOffset7 = add i32 %stack_addr, -8
  %new_2245 = inttoptr i32 %calcOffset7 to i32*
  %new_2249 = load i32, i32* %new_2245, align 4
  %new_2253 = load i32, i32* %.pre-phi, align 4
  %0 = getelementptr [4 x void ()*], [4 x void ()*]* @table_0, i32 0, i32 %new_2249
  %new_2257 = bitcast void ()** %0 to void (i32)**
  %callind_funcptr9 = load void (i32)*, void (i32)** %new_2257, align 4
  call void %callind_funcptr9(i32 %new_2253)
  ret void

brif_next:                                        ; preds = %allocator
  %new_2265 = call i32 @atoi(i32 %calcOffset3)
  %calcOffset6 = add i32 %stack_addr, -4
  %new_2276 = inttoptr i32 %calcOffset6 to i32*
  store i32 %new_2265, i32* %new_2276, align 4
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal void @badSink(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [48 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [48 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -48
  %calcOffset = add i32 %stack_addr, -4
  %new_2304 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_2304, align 4
  %new_2310 = ptrtoint [48 x i8]* %stack to i32
  %new_2317 = add i32 %new_2310, -48
  %new_2321 = inttoptr i32 %new_2317 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2321, i8 0, i64 40, i1 true)
  %calcOffset6 = add i32 %stack_addr, -4
  %new_2356 = inttoptr i32 %calcOffset6 to i32*
  %new_2360 = load i32, i32* %new_2356, align 4
  %brif_val.not = icmp sgt i32 %new_2360, -1
  br i1 %brif_val.not, label %brif_next, label %blk_exit7

brif_next:                                        ; preds = %allocator
  %new_2371 = shl i32 %new_2360, 2
  %new_2378 = add i32 %stack_end, %new_2371
  %new_2382 = inttoptr i32 %new_2378 to i32*
  store i32 1, i32* %new_2382, align 4
  %calcOffset10 = add i32 %stack_addr, -8
  %new_2398 = inttoptr i32 %calcOffset10 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next14, %brif_next
  %storemerge = phi i32 [ 0, %brif_next ], [ %new_2441, %brif_next14 ]
  store i32 %storemerge, i32* %new_2398, align 4
  %new_2411 = icmp sgt i32 %storemerge, 9
  br i1 %new_2411, label %blk_exit, label %brif_next14

brif_next14:                                      ; preds = %loop_entry
  %new_2415 = shl i32 %storemerge, 2
  %new_2422 = add i32 %stack_end, %new_2415
  %new_2426 = inttoptr i32 %new_2422 to i32*
  %new_2430 = load i32, i32* %new_2426, align 4
  call void @printIntLine(i32 %new_2430)
  %new_2434 = load i32, i32* %new_2398, align 4
  %new_2441 = add i32 %new_2434, 1
  br label %loop_entry

blk_exit:                                         ; preds = %loop_entry, %blk_exit7
  ret void

blk_exit7:                                        ; preds = %allocator
  call void @printLine(i32 1072)
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define void @CWE121_Stack_Based_Buffer_Overflow__CWE129_fgets_44_good() #0 {
allocator:
  call void @goodG2B()
  call void @goodB2G()
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @goodG2B() #0 {
allocator:
  %stack = alloca [16 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [16 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -8
  %new_2466 = inttoptr i32 %calcOffset to i32*
  store i32 2, i32* %new_2466, align 4
  %calcOffset1 = add i32 %stack_addr, -4
  %new_2482 = inttoptr i32 %calcOffset1 to i32*
  store i32 -1, i32* %new_2482, align 4
  %calcOffset2 = add i32 %stack_addr, -4
  %new_2498 = inttoptr i32 %calcOffset2 to i32*
  store i32 7, i32* %new_2498, align 4
  %calcOffset3 = add i32 %stack_addr, -8
  %new_2514 = inttoptr i32 %calcOffset3 to i32*
  %new_2518 = load i32, i32* %new_2514, align 4
  %0 = getelementptr [4 x void ()*], [4 x void ()*]* @table_0, i32 0, i32 %new_2518
  %new_2522 = bitcast void ()** %0 to void (i32)**
  %callind_funcptr5 = load void (i32)*, void (i32)** %new_2522, align 4
  call void %callind_funcptr5(i32 7)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @goodB2G() #0 {
allocator:
  %stack = alloca [32 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [32 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -8
  %new_2545 = inttoptr i32 %calcOffset to i32*
  store i32 3, i32* %new_2545, align 4
  %calcOffset1 = add i32 %stack_addr, -4
  %new_2561 = inttoptr i32 %calcOffset1 to i32*
  store i32 -1, i32* %new_2561, align 4
  %calcOffset3 = add i32 %stack_addr, -24
  %new_2577 = ptrtoint [32 x i8]* %stack to i32
  %new_2584 = add i32 %new_2577, -24
  %new_2588 = inttoptr i32 %new_2584 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2588, i8 0, i64 14, i1 true)
  %new_2616 = load i32, i32* inttoptr (i32 1120 to i32*), align 32
  %new_2623 = call i32 @fgets(i32 %calcOffset3, i32 14, i32 %new_2616)
  %.not = icmp eq i32 %new_2623, 0
  br i1 %.not, label %blk_exit5, label %brif_next

blk_exit5:                                        ; preds = %allocator
  call void @printLine(i32 1104)
  %.pre = add i32 %stack_addr, -4
  %.pre10 = inttoptr i32 %.pre to i32*
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit5, %brif_next
  %.pre-phi = phi i32* [ %.pre10, %blk_exit5 ], [ %new_2690, %brif_next ]
  %calcOffset7 = add i32 %stack_addr, -8
  %new_2659 = inttoptr i32 %calcOffset7 to i32*
  %new_2663 = load i32, i32* %new_2659, align 4
  %new_2667 = load i32, i32* %.pre-phi, align 4
  %0 = getelementptr [4 x void ()*], [4 x void ()*]* @table_0, i32 0, i32 %new_2663
  %new_2671 = bitcast void ()** %0 to void (i32)**
  %callind_funcptr9 = load void (i32)*, void (i32)** %new_2671, align 4
  call void %callind_funcptr9(i32 %new_2667)
  ret void

brif_next:                                        ; preds = %allocator
  %new_2679 = call i32 @atoi(i32 %calcOffset3)
  %calcOffset6 = add i32 %stack_addr, -4
  %new_2690 = inttoptr i32 %calcOffset6 to i32*
  store i32 %new_2679, i32* %new_2690, align 4
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal void @goodG2BSink(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [48 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [48 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -48
  %calcOffset = add i32 %stack_addr, -4
  %new_2718 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_2718, align 4
  %new_2724 = ptrtoint [48 x i8]* %stack to i32
  %new_2731 = add i32 %new_2724, -48
  %new_2735 = inttoptr i32 %new_2731 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2735, i8 0, i64 40, i1 true)
  %calcOffset6 = add i32 %stack_addr, -4
  %new_2770 = inttoptr i32 %calcOffset6 to i32*
  %new_2774 = load i32, i32* %new_2770, align 4
  %brif_val.not = icmp sgt i32 %new_2774, -1
  br i1 %brif_val.not, label %brif_next, label %blk_exit7

brif_next:                                        ; preds = %allocator
  %new_2785 = shl i32 %new_2774, 2
  %new_2792 = add i32 %stack_end, %new_2785
  %new_2796 = inttoptr i32 %new_2792 to i32*
  store i32 1, i32* %new_2796, align 4
  %calcOffset10 = add i32 %stack_addr, -8
  %new_2812 = inttoptr i32 %calcOffset10 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next14, %brif_next
  %storemerge = phi i32 [ 0, %brif_next ], [ %new_2855, %brif_next14 ]
  store i32 %storemerge, i32* %new_2812, align 4
  %new_2825 = icmp sgt i32 %storemerge, 9
  br i1 %new_2825, label %blk_exit, label %brif_next14

brif_next14:                                      ; preds = %loop_entry
  %new_2829 = shl i32 %storemerge, 2
  %new_2836 = add i32 %stack_end, %new_2829
  %new_2840 = inttoptr i32 %new_2836 to i32*
  %new_2844 = load i32, i32* %new_2840, align 4
  call void @printIntLine(i32 %new_2844)
  %new_2848 = load i32, i32* %new_2812, align 4
  %new_2855 = add i32 %new_2848, 1
  br label %loop_entry

blk_exit:                                         ; preds = %loop_entry, %blk_exit7
  ret void

blk_exit7:                                        ; preds = %allocator
  call void @printLine(i32 1072)
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal void @goodB2GSink(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [48 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [48 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -48
  %calcOffset = add i32 %stack_addr, -4
  %new_2887 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_2887, align 4
  %new_2893 = ptrtoint [48 x i8]* %stack to i32
  %new_2900 = add i32 %new_2893, -48
  %new_2904 = inttoptr i32 %new_2900 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2904, i8 0, i64 40, i1 true)
  %calcOffset6 = add i32 %stack_addr, -4
  %new_2939 = inttoptr i32 %calcOffset6 to i32*
  %new_2943 = load i32, i32* %new_2939, align 4
  %brif_val.not = icmp sle i32 %new_2943, -1
  %new_2957 = icmp sgt i32 %new_2943, 9
  %or.cond = or i1 %brif_val.not, %new_2957
  br i1 %or.cond, label %blk_exit7, label %brif_next10

blk_exit7:                                        ; preds = %allocator
  call void @printLine(i32 1036)
  br label %blk_exit

blk_exit:                                         ; preds = %loop_entry, %blk_exit7
  ret void

brif_next10:                                      ; preds = %allocator
  %new_2968 = shl i32 %new_2943, 2
  %new_2975 = add i32 %stack_end, %new_2968
  %new_2979 = inttoptr i32 %new_2975 to i32*
  store i32 1, i32* %new_2979, align 4
  %calcOffset13 = add i32 %stack_addr, -8
  %new_2995 = inttoptr i32 %calcOffset13 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next17, %brif_next10
  %storemerge = phi i32 [ 0, %brif_next10 ], [ %new_3038, %brif_next17 ]
  store i32 %storemerge, i32* %new_2995, align 4
  %new_3008 = icmp sgt i32 %storemerge, 9
  br i1 %new_3008, label %blk_exit, label %brif_next17

brif_next17:                                      ; preds = %loop_entry
  %new_3012 = shl i32 %storemerge, 2
  %new_3019 = add i32 %stack_end, %new_3012
  %new_3023 = inttoptr i32 %new_3019 to i32*
  %new_3027 = load i32, i32* %new_3023, align 4
  call void @printIntLine(i32 %new_3027)
  %new_3031 = load i32, i32* %new_2995, align 4
  %new_3038 = add i32 %new_3031, 1
  br label %loop_entry
}

; Function Attrs: argmemonly nofree nounwind willreturn writeonly
declare void @llvm.memset.p0i8.i64(i8* nocapture writeonly, i8, i64, i1 immarg) #1

; Function Attrs: argmemonly nofree nounwind willreturn
declare void @llvm.memcpy.p0i8.p0i8.i64(i8* noalias nocapture writeonly, i8* noalias nocapture readonly, i64, i1 immarg) #2

attributes #0 = { null_pointer_is_valid }
attributes #1 = { argmemonly nofree nounwind willreturn writeonly }
attributes #2 = { argmemonly nofree nounwind willreturn }

!0 = !{!"true"}
!1 = !{!"negative"}
