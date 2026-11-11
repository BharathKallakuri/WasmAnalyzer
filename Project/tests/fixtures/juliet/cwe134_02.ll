; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/Project/tests/fixtures/juliet/cwe134_02.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/Project/tests/fixtures/juliet/cwe134_02.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66640, !notdec.stackpointer !0
@__notdec_global_1 = constant i32 1060
@__notdec_global_2 = constant i32 1064
@__notdec_global_3 = constant i32 1068
@__notdec_global_4 = constant i32 1024
@__notdec_global_5 = constant i32 1028
@__notdec_global_6 = constant i32 1032
@__notdec_global_7 = constant i32 1076
@__notdec_global_8 = constant i32 1088
@__notdec_global_9 = constant i32 1080
@__notdec_global_10 = constant i32 1024
@__notdec_global_11 = constant i32 1092
@__notdec_global_12 = constant i32 1104
@__notdec_global_13 = constant i32 66640
@__notdec_global_14 = constant i32 1024
@__notdec_global_15 = constant i32 66640
@__notdec_global_16 = constant i32 131072
@__notdec_global_17 = constant i32 0
@__notdec_global_18 = constant i32 1
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [36 x i8] c"\01\00\00\00\00\00\00\00\05\00\00\00fixedstringtest\00ADD\00%s\0A\00", section ".addr_0x400", align 1
@__notdec_mem0_0x424 = internal global [24 x i8] c"<\04\00\00<\04\00\00<\04\00\0042\00\00\01\00\00\00\05\00\00\00", section ".addr_0x424", align 1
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
  ret i32 1072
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
define void @CWE134_Uncontrolled_Format_String__char_environment_printf_02_bad() #0 {
allocator:
  %stack = alloca [128 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [128 x i8]* %stack to i32
  %new_2108 = add i32 %stack_addr, -112
  %new_2118 = call i32 @memset(i32 %new_2108, i32 0, i32 100)
  %calcOffset = add i32 %stack_addr, -4
  %new_2129 = inttoptr i32 %calcOffset to i32*
  store i32 %new_2108, i32* %new_2129, align 4
  %calcOffset1 = add i32 %stack_addr, -4
  %new_2142 = inttoptr i32 %calcOffset1 to i32*
  %new_2146 = load i32, i32* %new_2142, align 4
  %new_2150 = call i32 @strlen(i32 %new_2146)
  %calcOffset2 = add i32 %stack_addr, -116
  %new_2161 = inttoptr i32 %calcOffset2 to i32*
  store i32 %new_2150, i32* %new_2161, align 4
  %new_2170 = call i32 @getenv(i32 1052)
  %calcOffset3 = add i32 %stack_addr, -120
  %new_2181 = inttoptr i32 %calcOffset3 to i32*
  store i32 %new_2170, i32* %new_2181, align 4
  %.not = icmp eq i32 %new_2170, 0
  br i1 %.not, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %brif_next, %allocator
  %new_2194 = load i32, i32* %new_2142, align 4
  %new_2201 = call i32 @printf(i32 %new_2194, i32 0)
  ret void

brif_next:                                        ; preds = %allocator
  %new_2205 = load i32, i32* %new_2142, align 4
  %new_2209 = load i32, i32* %new_2161, align 4
  %new_2213 = add i32 %new_2205, %new_2209
  %new_2220 = sub i32 99, %new_2209
  %new_2224 = call i32 @strncat(i32 %new_2213, i32 %new_2170, i32 %new_2220)
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define void @CWE134_Uncontrolled_Format_String__char_environment_printf_02_good() #0 {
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
  %stack = alloca [128 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [128 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -128
  %new_2246 = add i32 %stack_addr, -112
  %new_2256 = call i32 @memset(i32 %new_2246, i32 0, i32 100)
  %calcOffset = add i32 %stack_addr, -4
  %new_2267 = inttoptr i32 %calcOffset to i32*
  store i32 %new_2246, i32* %new_2267, align 4
  %calcOffset1 = add i32 %stack_addr, -4
  %new_2280 = inttoptr i32 %calcOffset1 to i32*
  %new_2284 = load i32, i32* %new_2280, align 4
  %new_2288 = call i32 @strlen(i32 %new_2284)
  %calcOffset2 = add i32 %stack_addr, -116
  %new_2299 = inttoptr i32 %calcOffset2 to i32*
  store i32 %new_2288, i32* %new_2299, align 4
  %new_2308 = call i32 @getenv(i32 1052)
  %calcOffset3 = add i32 %stack_addr, -120
  %new_2319 = inttoptr i32 %calcOffset3 to i32*
  store i32 %new_2308, i32* %new_2319, align 4
  %.not = icmp eq i32 %new_2308, 0
  br i1 %.not, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %brif_next, %allocator
  %new_2332 = load i32, i32* %new_2280, align 4
  %new_2336 = inttoptr i32 %stack_end to i32*
  store i32 %new_2332, i32* %new_2336, align 4
  %new_2345 = call i32 @printf(i32 1056, i32 %stack_end)
  ret void

brif_next:                                        ; preds = %allocator
  %new_2349 = load i32, i32* %new_2280, align 4
  %new_2353 = load i32, i32* %new_2299, align 4
  %new_2357 = add i32 %new_2349, %new_2353
  %new_2364 = sub i32 99, %new_2353
  %new_2368 = call i32 @strncat(i32 %new_2357, i32 %new_2308, i32 %new_2364)
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal void @goodB2G2() #0 {
allocator:
  %stack = alloca [128 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [128 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -128
  %new_2390 = add i32 %stack_addr, -112
  %new_2400 = call i32 @memset(i32 %new_2390, i32 0, i32 100)
  %calcOffset = add i32 %stack_addr, -4
  %new_2411 = inttoptr i32 %calcOffset to i32*
  store i32 %new_2390, i32* %new_2411, align 4
  %calcOffset1 = add i32 %stack_addr, -4
  %new_2424 = inttoptr i32 %calcOffset1 to i32*
  %new_2428 = load i32, i32* %new_2424, align 4
  %new_2432 = call i32 @strlen(i32 %new_2428)
  %calcOffset2 = add i32 %stack_addr, -116
  %new_2443 = inttoptr i32 %calcOffset2 to i32*
  store i32 %new_2432, i32* %new_2443, align 4
  %new_2452 = call i32 @getenv(i32 1052)
  %calcOffset3 = add i32 %stack_addr, -120
  %new_2463 = inttoptr i32 %calcOffset3 to i32*
  store i32 %new_2452, i32* %new_2463, align 4
  %.not = icmp eq i32 %new_2452, 0
  br i1 %.not, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %brif_next, %allocator
  %new_2476 = load i32, i32* %new_2424, align 4
  %new_2480 = inttoptr i32 %stack_end to i32*
  store i32 %new_2476, i32* %new_2480, align 4
  %new_2489 = call i32 @printf(i32 1056, i32 %stack_end)
  ret void

brif_next:                                        ; preds = %allocator
  %new_2493 = load i32, i32* %new_2424, align 4
  %new_2497 = load i32, i32* %new_2443, align 4
  %new_2501 = add i32 %new_2493, %new_2497
  %new_2508 = sub i32 99, %new_2497
  %new_2512 = call i32 @strncat(i32 %new_2501, i32 %new_2452, i32 %new_2508)
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal void @goodG2B1() #0 {
allocator:
  %stack = alloca [112 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [112 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -112
  %new_2537 = call i32 @memset(i32 %stack_end, i32 0, i32 100)
  %calcOffset = add i32 %stack_addr, -4
  %new_2548 = inttoptr i32 %calcOffset to i32*
  store i32 %stack_end, i32* %new_2548, align 4
  %new_2557 = call i32 @strcpy(i32 %stack_end, i32 1036)
  %calcOffset2 = add i32 %stack_addr, -4
  %new_2568 = inttoptr i32 %calcOffset2 to i32*
  %new_2572 = load i32, i32* %new_2568, align 4
  %new_2579 = call i32 @printf(i32 %new_2572, i32 0)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @goodG2B2() #0 {
allocator:
  %stack = alloca [112 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [112 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -112
  %new_2604 = call i32 @memset(i32 %stack_end, i32 0, i32 100)
  %calcOffset = add i32 %stack_addr, -4
  %new_2615 = inttoptr i32 %calcOffset to i32*
  store i32 %stack_end, i32* %new_2615, align 4
  %new_2624 = call i32 @strcpy(i32 %stack_end, i32 1036)
  %calcOffset2 = add i32 %stack_addr, -4
  %new_2635 = inttoptr i32 %calcOffset2 to i32*
  %new_2639 = load i32, i32* %new_2635, align 4
  %new_2646 = call i32 @printf(i32 %new_2639, i32 0)
  ret void
}

; Function Attrs: argmemonly nofree nounwind willreturn
declare void @llvm.memcpy.p0i8.p0i8.i64(i8* noalias nocapture writeonly, i8* noalias nocapture readonly, i64, i1 immarg) #1

attributes #0 = { null_pointer_is_valid }
attributes #1 = { argmemonly nofree nounwind willreturn }

!0 = !{!"true"}
!1 = !{!"negative"}
