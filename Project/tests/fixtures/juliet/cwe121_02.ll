; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/Project/tests/fixtures/juliet/cwe121_02.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/Project/tests/fixtures/juliet/cwe121_02.wasm"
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
@table_0 = external global [1 x void ()*]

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
  %new_285 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_285, align 4
  ret i32 1132
}

; Function Attrs: null_pointer_is_valid
define i32 @fgets(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_309 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_309, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_322 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_322, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_335 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_335, align 4
  %calcOffset3 = add i32 %stack_addr, -8
  %new_348 = inttoptr i32 %calcOffset3 to i32*
  %new_352 = load i32, i32* %new_348, align 4
  %new_359 = icmp slt i32 %new_352, 1
  br i1 %new_359, label %allocator.blk_exit_crit_edge, label %brif_next

allocator.blk_exit_crit_edge:                     ; preds = %allocator
  %.pre = add i32 %stack_addr, -4
  %.pre9 = inttoptr i32 %.pre to i32*
  br label %blk_exit

blk_exit:                                         ; preds = %allocator.blk_exit_crit_edge, %brif_next
  %.pre-phi = phi i32* [ %.pre9, %allocator.blk_exit_crit_edge ], [ %new_389, %brif_next ]
  %new_378 = load i32, i32* %.pre-phi, align 4
  ret i32 %new_378

brif_next:                                        ; preds = %allocator
  %calcOffset4 = add i32 %stack_addr, -4
  %new_389 = inttoptr i32 %calcOffset4 to i32*
  %new_393 = load i32, i32* %new_389, align 4
  %new_397 = inttoptr i32 %new_393 to i8*
  store i8 53, i8* %new_397, align 1
  %new_406 = load i32, i32* %new_389, align 4
  %calcOffset7 = add i32 %new_406, 1
  %new_417 = inttoptr i32 %calcOffset7 to i8*
  store i8 0, i8* %new_417, align 1
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define i32 @printf(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_441 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_441, align 4
  ret i32 1
}

; Function Attrs: null_pointer_is_valid
define i32 @snprintf(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2, i32 %_arg_3) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_465 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_465, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_478 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_478, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_491 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_491, align 4
  ret i32 1
}

; Function Attrs: null_pointer_is_valid
define i32 @atoi(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -8
  %new_515 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_515, align 4
  %calcOffset1 = add i32 %stack_addr, -12
  %new_528 = inttoptr i32 %calcOffset1 to i32*
  store i32 0, i32* %new_528, align 4
  %calcOffset2 = add i32 %stack_addr, -8
  %new_544 = inttoptr i32 %calcOffset2 to i32*
  %new_548 = load i32, i32* %new_544, align 4
  %.not = icmp eq i32 %new_548, 0
  br i1 %.not, label %brif_next, label %loop_entry

brif_next:                                        ; preds = %allocator
  %calcOffset4 = add i32 %stack_addr, -4
  %new_566 = inttoptr i32 %calcOffset4 to i32*
  store i32 0, i32* %new_566, align 4
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit12, %brif_next
  %.pre-phi = phi i32* [ %new_655, %blk_exit12 ], [ %new_566, %brif_next ]
  %new_579 = load i32, i32* %.pre-phi, align 4
  ret i32 %new_579

loop_entry:                                       ; preds = %allocator, %brif_next14
  %phi_583 = phi i32 [ %new_548, %allocator ], [ %new_713, %brif_next14 ]
  %new_587 = inttoptr i32 %phi_583 to i8*
  %new_591 = load i8, i8* %new_587, align 1
  %new_598 = icmp slt i8 %new_591, 48
  %new_605 = icmp slt i8 %new_591, 58
  %new_609 = zext i1 %new_605 to i32
  %_local_25.0 = select i1 %new_598, i32 0, i32 %new_609
  %brif_val13.not.not = icmp eq i32 %_local_25.0, 0
  br i1 %brif_val13.not.not, label %blk_exit12, label %brif_next14

blk_exit12:                                       ; preds = %loop_entry
  %calcOffset21 = add i32 %stack_addr, -12
  %new_640 = inttoptr i32 %calcOffset21 to i32*
  %new_644 = load i32, i32* %new_640, align 4
  %calcOffset22 = add i32 %stack_addr, -4
  %new_655 = inttoptr i32 %calcOffset22 to i32*
  store i32 %new_644, i32* %new_655, align 4
  br label %blk_exit

brif_next14:                                      ; preds = %loop_entry
  %calcOffset15 = add i32 %stack_addr, -12
  %new_668 = inttoptr i32 %calcOffset15 to i32*
  %new_672 = load i32, i32* %new_668, align 4
  %new_676 = mul i32 %new_672, 10
  %new_683 = sext i8 %new_591 to i32
  %new_696 = add nsw i32 %new_683, -48
  %new_700 = add i32 %new_676, %new_696
  store i32 %new_700, i32* %new_668, align 4
  %new_706 = load i32, i32* %new_544, align 4
  %new_713 = add i32 %new_706, 1
  store i32 %new_713, i32* %new_544, align 4
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @strlen(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -8
  %new_734 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_734, align 4
  %calcOffset1 = add i32 %stack_addr, -12
  %new_747 = inttoptr i32 %calcOffset1 to i32*
  store i32 0, i32* %new_747, align 4
  %calcOffset2 = add i32 %stack_addr, -8
  %new_763 = inttoptr i32 %calcOffset2 to i32*
  %new_767 = load i32, i32* %new_763, align 4
  %.not = icmp eq i32 %new_767, 0
  br i1 %.not, label %brif_next, label %loop_entry

brif_next:                                        ; preds = %allocator
  %calcOffset4 = add i32 %stack_addr, -4
  %new_785 = inttoptr i32 %calcOffset4 to i32*
  store i32 0, i32* %new_785, align 4
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit5, %brif_next
  %.pre-phi = phi i32* [ %new_852, %blk_exit5 ], [ %new_785, %brif_next ]
  %new_798 = load i32, i32* %.pre-phi, align 4
  ret i32 %new_798

loop_entry:                                       ; preds = %allocator, %brif_next10
  %phi_802 = phi i32 [ %new_767, %allocator ], [ %.pre, %brif_next10 ]
  %new_809 = add i32 %phi_802, 1
  store i32 %new_809, i32* %new_763, align 4
  %new_815 = inttoptr i32 %phi_802 to i8*
  %new_819 = load i8, i8* %new_815, align 1
  %.not16 = icmp eq i8 %new_819, 0
  br i1 %.not16, label %blk_exit5, label %brif_next10

blk_exit5:                                        ; preds = %loop_entry
  %calcOffset13 = add i32 %stack_addr, -12
  %new_837 = inttoptr i32 %calcOffset13 to i32*
  %new_841 = load i32, i32* %new_837, align 4
  %calcOffset14 = add i32 %stack_addr, -4
  %new_852 = inttoptr i32 %calcOffset14 to i32*
  store i32 %new_841, i32* %new_852, align 4
  br label %blk_exit

brif_next10:                                      ; preds = %loop_entry
  %calcOffset11 = add i32 %stack_addr, -12
  %new_865 = inttoptr i32 %calcOffset11 to i32*
  %new_869 = load i32, i32* %new_865, align 4
  %new_876 = add i32 %new_869, 1
  store i32 %new_876, i32* %new_865, align 4
  %.pre = load i32, i32* %new_763, align 4
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @strcpy(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_901 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_901, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_914 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_914, align 4
  %calcOffset2 = add i32 %stack_addr, -4
  %new_927 = inttoptr i32 %calcOffset2 to i32*
  %new_931 = load i32, i32* %new_927, align 4
  %calcOffset3 = add i32 %stack_addr, -12
  %new_942 = inttoptr i32 %calcOffset3 to i32*
  store i32 %new_931, i32* %new_942, align 4
  br label %loop_entry

loop_entry:                                       ; preds = %loop_entry, %allocator
  %calcOffset4 = add i32 %stack_addr, -8
  %new_955 = inttoptr i32 %calcOffset4 to i32*
  %new_959 = load i32, i32* %new_955, align 4
  %new_966 = add i32 %new_959, 1
  store i32 %new_966, i32* %new_955, align 4
  %new_972 = inttoptr i32 %new_959 to i8*
  %new_976 = load i8, i8* %new_972, align 1
  %new_980 = load i32, i32* %new_942, align 4
  %new_987 = add i32 %new_980, 1
  store i32 %new_987, i32* %new_942, align 4
  %new_991 = inttoptr i32 %new_980 to i8*
  store i8 %new_976, i8* %new_991, align 1
  %.not = icmp eq i8 %new_976, 0
  br i1 %.not, label %blk_exit, label %loop_entry

blk_exit:                                         ; preds = %loop_entry
  %new_1004 = load i32, i32* %new_927, align 4
  ret i32 %new_1004
}

; Function Attrs: null_pointer_is_valid
define i32 @strncpy(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %new_1019 = add i32 %stack_addr, -16
  %calcOffset = add i32 %stack_addr, -4
  %new_1030 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1030, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1043 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1043, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1056 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_1056, align 4
  %new_1062 = inttoptr i32 %new_1019 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next11, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_1258, %brif_next11 ]
  store i32 %storemerge, i32* %new_1062, align 4
  %new_1072 = load i32, i32* %new_1056, align 4
  %.not = icmp ult i32 %storemerge, %new_1072
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %loop_entry
  %calcOffset6 = add i32 %stack_addr, -8
  %new_1087 = inttoptr i32 %calcOffset6 to i32*
  %new_1091 = load i32, i32* %new_1087, align 4
  %new_1095 = add i32 %new_1091, %storemerge
  %new_1099 = inttoptr i32 %new_1095 to i8*
  %new_1103 = load i8, i8* %new_1099, align 1
  %new_1110 = icmp ne i8 %new_1103, 0
  %new_1114 = zext i1 %new_1110 to i32
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %loop_entry
  %_local_15.0 = phi i32 [ %new_1114, %brif_next ], [ 0, %loop_entry ]
  %brif_val10.not.not = icmp eq i32 %_local_15.0, 0
  br i1 %brif_val10.not.not, label %loop_entry21, label %brif_next11

loop_entry21:                                     ; preds = %blk_exit, %brif_next25
  %phi_1129 = phi i32 [ %new_1072, %blk_exit ], [ %.pre33, %brif_next25 ]
  %phi_1133 = phi i32 [ %storemerge, %blk_exit ], [ %new_1176, %brif_next25 ]
  %.not32 = icmp ult i32 %phi_1133, %phi_1129
  br i1 %.not32, label %brif_next25, label %blk_exit20

brif_next25:                                      ; preds = %loop_entry21
  %calcOffset26 = add i32 %stack_addr, -4
  %new_1148 = inttoptr i32 %calcOffset26 to i32*
  %new_1152 = load i32, i32* %new_1148, align 4
  %new_1156 = add i32 %new_1152, %phi_1133
  %new_1160 = inttoptr i32 %new_1156 to i8*
  store i8 0, i8* %new_1160, align 1
  %new_1169 = load i32, i32* %new_1062, align 4
  %new_1176 = add i32 %new_1169, 1
  store i32 %new_1176, i32* %new_1062, align 4
  %.pre33 = load i32, i32* %new_1056, align 4
  br label %loop_entry21

blk_exit20:                                       ; preds = %loop_entry21
  %calcOffset31 = add i32 %stack_addr, -4
  %new_1191 = inttoptr i32 %calcOffset31 to i32*
  %new_1195 = load i32, i32* %new_1191, align 4
  ret i32 %new_1195

brif_next11:                                      ; preds = %blk_exit
  %calcOffset12 = add i32 %stack_addr, -8
  %new_1206 = inttoptr i32 %calcOffset12 to i32*
  %new_1210 = load i32, i32* %new_1206, align 4
  %new_1214 = add i32 %new_1210, %storemerge
  %new_1218 = inttoptr i32 %new_1214 to i8*
  %new_1222 = load i8, i8* %new_1218, align 1
  %calcOffset15 = add i32 %stack_addr, -4
  %new_1233 = inttoptr i32 %calcOffset15 to i32*
  %new_1237 = load i32, i32* %new_1233, align 4
  %new_1241 = add i32 %new_1237, %storemerge
  %new_1245 = inttoptr i32 %new_1241 to i8*
  store i8 %new_1222, i8* %new_1245, align 1
  %new_1251 = load i32, i32* %new_1062, align 4
  %new_1258 = add i32 %new_1251, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @strcat(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1328 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1328, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1341 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1341, align 4
  %calcOffset2 = add i32 %stack_addr, -4
  %new_1354 = inttoptr i32 %calcOffset2 to i32*
  %new_1358 = load i32, i32* %new_1354, align 4
  %calcOffset3 = add i32 %stack_addr, -12
  %new_1369 = inttoptr i32 %calcOffset3 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ %new_1358, %allocator ], [ %new_1457, %brif_next ]
  store i32 %storemerge, i32* %new_1369, align 4
  %new_1379 = inttoptr i32 %storemerge to i8*
  %new_1383 = load i8, i8* %new_1379, align 1
  %.not = icmp eq i8 %new_1383, 0
  br i1 %.not, label %loop_entry9, label %brif_next

loop_entry9:                                      ; preds = %loop_entry9, %loop_entry
  %calcOffset10 = add i32 %stack_addr, -8
  %new_1401 = inttoptr i32 %calcOffset10 to i32*
  %new_1405 = load i32, i32* %new_1401, align 4
  %new_1412 = add i32 %new_1405, 1
  store i32 %new_1412, i32* %new_1401, align 4
  %new_1418 = inttoptr i32 %new_1405 to i8*
  %new_1422 = load i8, i8* %new_1418, align 1
  %new_1426 = load i32, i32* %new_1369, align 4
  %new_1433 = add i32 %new_1426, 1
  store i32 %new_1433, i32* %new_1369, align 4
  %new_1437 = inttoptr i32 %new_1426 to i8*
  store i8 %new_1422, i8* %new_1437, align 1
  %.not19 = icmp eq i8 %new_1422, 0
  br i1 %.not19, label %blk_exit8, label %loop_entry9

blk_exit8:                                        ; preds = %loop_entry9
  %new_1450 = load i32, i32* %new_1354, align 4
  ret i32 %new_1450

brif_next:                                        ; preds = %loop_entry
  %new_1457 = add i32 %storemerge, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @strncat(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %new_1472 = add i32 %stack_addr, -16
  %calcOffset = add i32 %stack_addr, -4
  %new_1483 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1483, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1496 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1496, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1509 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_1509, align 4
  %calcOffset3 = add i32 %stack_addr, -4
  %new_1522 = inttoptr i32 %calcOffset3 to i32*
  %new_1526 = load i32, i32* %new_1522, align 4
  %new_1530 = inttoptr i32 %new_1472 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ %new_1526, %allocator ], [ %new_1664, %brif_next ]
  store i32 %storemerge, i32* %new_1530, align 4
  %new_1540 = inttoptr i32 %storemerge to i8*
  %new_1544 = load i8, i8* %new_1540, align 1
  %.not = icmp eq i8 %new_1544, 0
  br i1 %.not, label %loop_entry9, label %brif_next

loop_entry9:                                      ; preds = %blk_exit12, %loop_entry
  %new_1555 = load i32, i32* %new_1509, align 4
  %new_1562 = add i32 %new_1555, -1
  store i32 %new_1562, i32* %new_1509, align 4
  %new_1569 = icmp eq i32 %new_1555, 0
  br i1 %new_1569, label %blk_exit12, label %brif_next14

blk_exit12:                                       ; preds = %brif_next14, %loop_entry9
  %_local_24.0 = phi i32 [ 0, %loop_entry9 ], [ %new_1657, %brif_next14 ]
  %brif_val22.not.not = icmp eq i32 %_local_24.0, 0
  br i1 %brif_val22.not.not, label %blk_exit21, label %loop_entry9

blk_exit21:                                       ; preds = %blk_exit12
  %new_1584 = load i32, i32* %new_1530, align 4
  %new_1588 = inttoptr i32 %new_1584 to i8*
  store i8 0, i8* %new_1588, align 1
  %new_1597 = load i32, i32* %new_1522, align 4
  ret i32 %new_1597

brif_next14:                                      ; preds = %loop_entry9
  %calcOffset15 = add i32 %stack_addr, -8
  %new_1608 = inttoptr i32 %calcOffset15 to i32*
  %new_1612 = load i32, i32* %new_1608, align 4
  %new_1619 = add i32 %new_1612, 1
  store i32 %new_1619, i32* %new_1608, align 4
  %new_1625 = inttoptr i32 %new_1612 to i8*
  %new_1629 = load i8, i8* %new_1625, align 1
  %new_1633 = load i32, i32* %new_1530, align 4
  %new_1640 = add i32 %new_1633, 1
  store i32 %new_1640, i32* %new_1530, align 4
  %new_1644 = inttoptr i32 %new_1633 to i8*
  store i8 %new_1629, i8* %new_1644, align 1
  %new_1653 = icmp ne i8 %new_1629, 0
  %new_1657 = zext i1 %new_1653 to i32
  br label %blk_exit12

brif_next:                                        ; preds = %loop_entry
  %new_1664 = add i32 %storemerge, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @memset(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %new_1682 = add i32 %stack_addr, -16
  %calcOffset = add i32 %stack_addr, -4
  %new_1693 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1693, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1706 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1706, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1719 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_1719, align 4
  %calcOffset3 = add i32 %stack_addr, -4
  %new_1732 = inttoptr i32 %calcOffset3 to i32*
  %new_1736 = load i32, i32* %new_1732, align 4
  %new_1740 = inttoptr i32 %new_1682 to i32*
  store i32 %new_1736, i32* %new_1740, align 4
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %new_1746 = load i32, i32* %new_1719, align 4
  %new_1753 = add i32 %new_1746, -1
  store i32 %new_1753, i32* %new_1719, align 4
  %new_1760 = icmp eq i32 %new_1746, 0
  br i1 %new_1760, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  %new_1764 = load i32, i32* %new_1732, align 4
  ret i32 %new_1764

brif_next:                                        ; preds = %loop_entry
  %calcOffset7 = add i32 %stack_addr, -8
  %new_1775 = inttoptr i32 %calcOffset7 to i32*
  %new_1779 = load i32, i32* %new_1775, align 4
  %new_1783 = load i32, i32* %new_1740, align 4
  %new_1790 = add i32 %new_1783, 1
  store i32 %new_1790, i32* %new_1740, align 4
  %new_1794 = inttoptr i32 %new_1783 to i8*
  %new_1798 = trunc i32 %new_1779 to i8
  store i8 %new_1798, i8* %new_1794, align 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @memcpy(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1819 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1819, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1832 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1832, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1845 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_1845, align 4
  %calcOffset3 = add i32 %stack_addr, -4
  %new_1858 = inttoptr i32 %calcOffset3 to i32*
  %calcOffset4 = add i32 %stack_addr, -16
  %new_1869 = inttoptr i32 %calcOffset4 to i32*
  %calcOffset6 = add i32 %stack_addr, -20
  %new_1880 = inttoptr i32 %calcOffset6 to i32*
  %new_1884 = ptrtoint [0 x i8]* %stack to i32
  %new_1891 = add i32 %new_1884, -8
  %new_1895 = inttoptr i32 %new_1891 to i8*
  %new_1899 = ptrtoint [0 x i8]* %stack to i32
  %new_1906 = add i32 %new_1899, -20
  %new_1910 = inttoptr i32 %new_1906 to i8*
  call void @llvm.memcpy.p0i8.p0i8.i64(i8* %new_1910, i8* %new_1895, i64 8, i1 true)
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %new_1935 = load i32, i32* %new_1845, align 4
  %new_1942 = add i32 %new_1935, -1
  store i32 %new_1942, i32* %new_1845, align 4
  %new_1949 = icmp eq i32 %new_1935, 0
  br i1 %new_1949, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  %new_1953 = load i32, i32* %new_1858, align 4
  ret i32 %new_1953

brif_next:                                        ; preds = %loop_entry
  %new_1957 = load i32, i32* %new_1880, align 4
  %new_1964 = add i32 %new_1957, 1
  store i32 %new_1964, i32* %new_1880, align 4
  %new_1970 = inttoptr i32 %new_1957 to i8*
  %new_1974 = load i8, i8* %new_1970, align 1
  %new_1978 = load i32, i32* %new_1869, align 4
  %new_1985 = add i32 %new_1978, 1
  store i32 %new_1985, i32* %new_1869, align 4
  %new_1991 = inttoptr i32 %new_1978 to i8*
  store i8 %new_1974, i8* %new_1991, align 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define void @printLine(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2012 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_2012, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define void @printIntLine(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2033 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_2033, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define void @printHexCharLine(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -1
  %new_2054 = inttoptr i32 %calcOffset to i8*
  %new_2058 = trunc i32 %_arg_0 to i8
  store i8 %new_2058, i8* %new_2054, align 1
  ret void
}

; Function Attrs: null_pointer_is_valid
define void @printFloatLine(float %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2079 = inttoptr i32 %calcOffset to float*
  store float %_arg_0, float* %new_2079, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define i32 @time(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1304 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1304, align 4
  ret i32 123456789
}

; Function Attrs: null_pointer_is_valid
define void @srand(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1283 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1283, align 4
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
define void @CWE121_Stack_Based_Buffer_Overflow__CWE129_fgets_02_bad() #0 {
allocator:
  %stack = alloca [80 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [80 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -80
  %calcOffset = add i32 %stack_addr, -4
  %new_2119 = inttoptr i32 %calcOffset to i32*
  store i32 -1, i32* %new_2119, align 4
  %new_2128 = ptrtoint [80 x i8]* %stack to i32
  %new_2135 = add i32 %new_2128, -24
  %new_2139 = inttoptr i32 %new_2135 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2139, i8 0, i64 14, i1 true)
  %new_2170 = add i32 %stack_addr, -24
  %new_2180 = load i32, i32* inttoptr (i32 1120 to i32*), align 32
  %new_2187 = call i32 @fgets(i32 %new_2170, i32 14, i32 %new_2180)
  %.not = icmp eq i32 %new_2187, 0
  br i1 %.not, label %blk_exit4, label %brif_next

blk_exit4:                                        ; preds = %allocator
  call void @printLine(i32 1104)
  %.pre = add i32 %stack_addr, -4
  %.pre27 = inttoptr i32 %.pre to i32*
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit4, %brif_next
  %.pre-phi = phi i32* [ %.pre27, %blk_exit4 ], [ %new_2354, %brif_next ]
  %new_2216 = ptrtoint [80 x i8]* %stack to i32
  %new_2223 = add i32 %new_2216, -80
  %new_2227 = inttoptr i32 %new_2223 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2227, i8 0, i64 40, i1 true)
  %new_2255 = load i32, i32* %.pre-phi, align 4
  %brif_val14.not = icmp sgt i32 %new_2255, -1
  br i1 %brif_val14.not, label %brif_next15, label %blk_exit13

brif_next15:                                      ; preds = %blk_exit
  %new_2266 = shl i32 %new_2255, 2
  %new_2273 = add i32 %stack_end, %new_2266
  %new_2277 = inttoptr i32 %new_2273 to i32*
  store i32 1, i32* %new_2277, align 4
  %calcOffset18 = add i32 %stack_addr, -28
  %new_2293 = inttoptr i32 %calcOffset18 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next22, %brif_next15
  %storemerge = phi i32 [ 0, %brif_next15 ], [ %new_2336, %brif_next22 ]
  store i32 %storemerge, i32* %new_2293, align 4
  %new_2306 = icmp sgt i32 %storemerge, 9
  br i1 %new_2306, label %blk_exit12, label %brif_next22

brif_next22:                                      ; preds = %loop_entry
  %new_2310 = shl i32 %storemerge, 2
  %new_2317 = add i32 %stack_end, %new_2310
  %new_2321 = inttoptr i32 %new_2317 to i32*
  %new_2325 = load i32, i32* %new_2321, align 4
  call void @printIntLine(i32 %new_2325)
  %new_2329 = load i32, i32* %new_2293, align 4
  %new_2336 = add i32 %new_2329, 1
  br label %loop_entry

blk_exit12:                                       ; preds = %loop_entry, %blk_exit13
  ret void

blk_exit13:                                       ; preds = %blk_exit
  call void @printLine(i32 1072)
  br label %blk_exit12

brif_next:                                        ; preds = %allocator
  %new_2343 = call i32 @atoi(i32 %new_2170)
  %calcOffset5 = add i32 %stack_addr, -4
  %new_2354 = inttoptr i32 %calcOffset5 to i32*
  store i32 %new_2343, i32* %new_2354, align 4
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define void @CWE121_Stack_Based_Buffer_Overflow__CWE129_fgets_02_good() #0 {
allocator:
  call void @goodB2G1()
  call void @goodB2G2()
  call void @goodG2B1()
  call void @goodG2B2()
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @goodB2G1() #0 {
allocator:
  %stack = alloca [80 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [80 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -80
  %calcOffset = add i32 %stack_addr, -4
  %new_2385 = inttoptr i32 %calcOffset to i32*
  store i32 -1, i32* %new_2385, align 4
  %new_2394 = ptrtoint [80 x i8]* %stack to i32
  %new_2401 = add i32 %new_2394, -24
  %new_2405 = inttoptr i32 %new_2401 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2405, i8 0, i64 14, i1 true)
  %new_2436 = add i32 %stack_addr, -24
  %new_2440 = load i32, i32* inttoptr (i32 1120 to i32*), align 32
  %new_2447 = call i32 @fgets(i32 %new_2436, i32 14, i32 %new_2440)
  %.not = icmp eq i32 %new_2447, 0
  br i1 %.not, label %blk_exit4, label %brif_next

blk_exit4:                                        ; preds = %allocator
  call void @printLine(i32 1104)
  %.pre = add i32 %stack_addr, -4
  %.pre30 = inttoptr i32 %.pre to i32*
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit4, %brif_next
  %.pre-phi = phi i32* [ %.pre30, %blk_exit4 ], [ %new_2625, %brif_next ]
  %new_2476 = ptrtoint [80 x i8]* %stack to i32
  %new_2483 = add i32 %new_2476, -80
  %new_2487 = inttoptr i32 %new_2483 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2487, i8 0, i64 40, i1 true)
  %new_2515 = load i32, i32* %.pre-phi, align 4
  %brif_val14.not = icmp sle i32 %new_2515, -1
  %new_2529 = icmp sgt i32 %new_2515, 9
  %or.cond = or i1 %brif_val14.not, %new_2529
  br i1 %or.cond, label %blk_exit13, label %brif_next18

blk_exit13:                                       ; preds = %blk_exit
  call void @printLine(i32 1036)
  br label %blk_exit12

blk_exit12:                                       ; preds = %loop_entry, %blk_exit13
  ret void

brif_next18:                                      ; preds = %blk_exit
  %new_2540 = shl i32 %new_2515, 2
  %new_2547 = add i32 %stack_end, %new_2540
  %new_2551 = inttoptr i32 %new_2547 to i32*
  store i32 1, i32* %new_2551, align 4
  %calcOffset21 = add i32 %stack_addr, -28
  %new_2567 = inttoptr i32 %calcOffset21 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next25, %brif_next18
  %storemerge = phi i32 [ 0, %brif_next18 ], [ %new_2610, %brif_next25 ]
  store i32 %storemerge, i32* %new_2567, align 4
  %new_2580 = icmp sgt i32 %storemerge, 9
  br i1 %new_2580, label %blk_exit12, label %brif_next25

brif_next25:                                      ; preds = %loop_entry
  %new_2584 = shl i32 %storemerge, 2
  %new_2591 = add i32 %stack_end, %new_2584
  %new_2595 = inttoptr i32 %new_2591 to i32*
  %new_2599 = load i32, i32* %new_2595, align 4
  call void @printIntLine(i32 %new_2599)
  %new_2603 = load i32, i32* %new_2567, align 4
  %new_2610 = add i32 %new_2603, 1
  br label %loop_entry

brif_next:                                        ; preds = %allocator
  %new_2614 = call i32 @atoi(i32 %new_2436)
  %calcOffset5 = add i32 %stack_addr, -4
  %new_2625 = inttoptr i32 %calcOffset5 to i32*
  store i32 %new_2614, i32* %new_2625, align 4
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal void @goodB2G2() #0 {
allocator:
  %stack = alloca [80 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [80 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -80
  %calcOffset = add i32 %stack_addr, -4
  %new_2656 = inttoptr i32 %calcOffset to i32*
  store i32 -1, i32* %new_2656, align 4
  %new_2665 = ptrtoint [80 x i8]* %stack to i32
  %new_2672 = add i32 %new_2665, -24
  %new_2676 = inttoptr i32 %new_2672 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2676, i8 0, i64 14, i1 true)
  %new_2707 = add i32 %stack_addr, -24
  %new_2711 = load i32, i32* inttoptr (i32 1120 to i32*), align 32
  %new_2718 = call i32 @fgets(i32 %new_2707, i32 14, i32 %new_2711)
  %.not = icmp eq i32 %new_2718, 0
  br i1 %.not, label %blk_exit4, label %brif_next

blk_exit4:                                        ; preds = %allocator
  call void @printLine(i32 1104)
  %.pre = add i32 %stack_addr, -4
  %.pre30 = inttoptr i32 %.pre to i32*
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit4, %brif_next
  %.pre-phi = phi i32* [ %.pre30, %blk_exit4 ], [ %new_2896, %brif_next ]
  %new_2747 = ptrtoint [80 x i8]* %stack to i32
  %new_2754 = add i32 %new_2747, -80
  %new_2758 = inttoptr i32 %new_2754 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2758, i8 0, i64 40, i1 true)
  %new_2786 = load i32, i32* %.pre-phi, align 4
  %brif_val14.not = icmp sle i32 %new_2786, -1
  %new_2800 = icmp sgt i32 %new_2786, 9
  %or.cond = or i1 %brif_val14.not, %new_2800
  br i1 %or.cond, label %blk_exit13, label %brif_next18

blk_exit13:                                       ; preds = %blk_exit
  call void @printLine(i32 1036)
  br label %blk_exit12

blk_exit12:                                       ; preds = %loop_entry, %blk_exit13
  ret void

brif_next18:                                      ; preds = %blk_exit
  %new_2811 = shl i32 %new_2786, 2
  %new_2818 = add i32 %stack_end, %new_2811
  %new_2822 = inttoptr i32 %new_2818 to i32*
  store i32 1, i32* %new_2822, align 4
  %calcOffset21 = add i32 %stack_addr, -28
  %new_2838 = inttoptr i32 %calcOffset21 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next25, %brif_next18
  %storemerge = phi i32 [ 0, %brif_next18 ], [ %new_2881, %brif_next25 ]
  store i32 %storemerge, i32* %new_2838, align 4
  %new_2851 = icmp sgt i32 %storemerge, 9
  br i1 %new_2851, label %blk_exit12, label %brif_next25

brif_next25:                                      ; preds = %loop_entry
  %new_2855 = shl i32 %storemerge, 2
  %new_2862 = add i32 %stack_end, %new_2855
  %new_2866 = inttoptr i32 %new_2862 to i32*
  %new_2870 = load i32, i32* %new_2866, align 4
  call void @printIntLine(i32 %new_2870)
  %new_2874 = load i32, i32* %new_2838, align 4
  %new_2881 = add i32 %new_2874, 1
  br label %loop_entry

brif_next:                                        ; preds = %allocator
  %new_2885 = call i32 @atoi(i32 %new_2707)
  %calcOffset5 = add i32 %stack_addr, -4
  %new_2896 = inttoptr i32 %calcOffset5 to i32*
  store i32 %new_2885, i32* %new_2896, align 4
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal void @goodG2B1() #0 {
allocator:
  %stack = alloca [48 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [48 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -48
  %calcOffset = add i32 %stack_addr, -4
  %new_2927 = inttoptr i32 %calcOffset to i32*
  store i32 7, i32* %new_2927, align 4
  %new_2936 = ptrtoint [48 x i8]* %stack to i32
  %new_2943 = add i32 %new_2936, -48
  %new_2947 = inttoptr i32 %new_2943 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2947, i8 0, i64 40, i1 true)
  %calcOffset7 = add i32 %stack_addr, -4
  %new_2982 = inttoptr i32 %calcOffset7 to i32*
  %new_2986 = load i32, i32* %new_2982, align 4
  %brif_val.not = icmp sgt i32 %new_2986, -1
  br i1 %brif_val.not, label %brif_next, label %blk_exit8

brif_next:                                        ; preds = %allocator
  %new_2997 = shl i32 %new_2986, 2
  %new_3004 = add i32 %stack_end, %new_2997
  %new_3008 = inttoptr i32 %new_3004 to i32*
  store i32 1, i32* %new_3008, align 4
  %calcOffset11 = add i32 %stack_addr, -8
  %new_3024 = inttoptr i32 %calcOffset11 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next15, %brif_next
  %storemerge = phi i32 [ 0, %brif_next ], [ %new_3067, %brif_next15 ]
  store i32 %storemerge, i32* %new_3024, align 4
  %new_3037 = icmp sgt i32 %storemerge, 9
  br i1 %new_3037, label %blk_exit, label %brif_next15

brif_next15:                                      ; preds = %loop_entry
  %new_3041 = shl i32 %storemerge, 2
  %new_3048 = add i32 %stack_end, %new_3041
  %new_3052 = inttoptr i32 %new_3048 to i32*
  %new_3056 = load i32, i32* %new_3052, align 4
  call void @printIntLine(i32 %new_3056)
  %new_3060 = load i32, i32* %new_3024, align 4
  %new_3067 = add i32 %new_3060, 1
  br label %loop_entry

blk_exit:                                         ; preds = %loop_entry, %blk_exit8
  ret void

blk_exit8:                                        ; preds = %allocator
  call void @printLine(i32 1072)
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal void @goodG2B2() #0 {
allocator:
  %stack = alloca [48 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [48 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -48
  %calcOffset = add i32 %stack_addr, -4
  %new_3099 = inttoptr i32 %calcOffset to i32*
  store i32 7, i32* %new_3099, align 4
  %new_3108 = ptrtoint [48 x i8]* %stack to i32
  %new_3115 = add i32 %new_3108, -48
  %new_3119 = inttoptr i32 %new_3115 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_3119, i8 0, i64 40, i1 true)
  %calcOffset7 = add i32 %stack_addr, -4
  %new_3154 = inttoptr i32 %calcOffset7 to i32*
  %new_3158 = load i32, i32* %new_3154, align 4
  %brif_val.not = icmp sgt i32 %new_3158, -1
  br i1 %brif_val.not, label %brif_next, label %blk_exit8

brif_next:                                        ; preds = %allocator
  %new_3169 = shl i32 %new_3158, 2
  %new_3176 = add i32 %stack_end, %new_3169
  %new_3180 = inttoptr i32 %new_3176 to i32*
  store i32 1, i32* %new_3180, align 4
  %calcOffset11 = add i32 %stack_addr, -8
  %new_3196 = inttoptr i32 %calcOffset11 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next15, %brif_next
  %storemerge = phi i32 [ 0, %brif_next ], [ %new_3239, %brif_next15 ]
  store i32 %storemerge, i32* %new_3196, align 4
  %new_3209 = icmp sgt i32 %storemerge, 9
  br i1 %new_3209, label %blk_exit, label %brif_next15

brif_next15:                                      ; preds = %loop_entry
  %new_3213 = shl i32 %storemerge, 2
  %new_3220 = add i32 %stack_end, %new_3213
  %new_3224 = inttoptr i32 %new_3220 to i32*
  %new_3228 = load i32, i32* %new_3224, align 4
  call void @printIntLine(i32 %new_3228)
  %new_3232 = load i32, i32* %new_3196, align 4
  %new_3239 = add i32 %new_3232, 1
  br label %loop_entry

blk_exit:                                         ; preds = %loop_entry, %blk_exit8
  ret void

blk_exit8:                                        ; preds = %allocator
  call void @printLine(i32 1072)
  br label %blk_exit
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
