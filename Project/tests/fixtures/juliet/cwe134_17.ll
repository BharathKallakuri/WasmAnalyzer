; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/Project/tests/fixtures/juliet/cwe134_17.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/Project/tests/fixtures/juliet/cwe134_17.wasm"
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
  %new_277 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_277, align 4
  ret i32 1072
}

; Function Attrs: null_pointer_is_valid
define i32 @fgets(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_301 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_301, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_314 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_314, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_327 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_327, align 4
  %calcOffset3 = add i32 %stack_addr, -8
  %new_340 = inttoptr i32 %calcOffset3 to i32*
  %new_344 = load i32, i32* %new_340, align 4
  %new_351 = icmp slt i32 %new_344, 1
  br i1 %new_351, label %allocator.blk_exit_crit_edge, label %brif_next

allocator.blk_exit_crit_edge:                     ; preds = %allocator
  %.pre = add i32 %stack_addr, -4
  %.pre9 = inttoptr i32 %.pre to i32*
  br label %blk_exit

blk_exit:                                         ; preds = %allocator.blk_exit_crit_edge, %brif_next
  %.pre-phi = phi i32* [ %.pre9, %allocator.blk_exit_crit_edge ], [ %new_381, %brif_next ]
  %new_370 = load i32, i32* %.pre-phi, align 4
  ret i32 %new_370

brif_next:                                        ; preds = %allocator
  %calcOffset4 = add i32 %stack_addr, -4
  %new_381 = inttoptr i32 %calcOffset4 to i32*
  %new_385 = load i32, i32* %new_381, align 4
  %new_389 = inttoptr i32 %new_385 to i8*
  store i8 53, i8* %new_389, align 1
  %new_398 = load i32, i32* %new_381, align 4
  %calcOffset7 = add i32 %new_398, 1
  %new_409 = inttoptr i32 %calcOffset7 to i8*
  store i8 0, i8* %new_409, align 1
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define i32 @printf(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_433 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_433, align 4
  ret i32 1
}

; Function Attrs: null_pointer_is_valid
define i32 @snprintf(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2, i32 %_arg_3) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_457 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_457, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_470 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_470, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_483 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_483, align 4
  ret i32 1
}

; Function Attrs: null_pointer_is_valid
define i32 @atoi(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -8
  %new_507 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_507, align 4
  %calcOffset1 = add i32 %stack_addr, -12
  %new_520 = inttoptr i32 %calcOffset1 to i32*
  store i32 0, i32* %new_520, align 4
  %calcOffset2 = add i32 %stack_addr, -8
  %new_536 = inttoptr i32 %calcOffset2 to i32*
  %new_540 = load i32, i32* %new_536, align 4
  %.not = icmp eq i32 %new_540, 0
  br i1 %.not, label %brif_next, label %loop_entry

brif_next:                                        ; preds = %allocator
  %calcOffset4 = add i32 %stack_addr, -4
  %new_558 = inttoptr i32 %calcOffset4 to i32*
  store i32 0, i32* %new_558, align 4
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit12, %brif_next
  %.pre-phi = phi i32* [ %new_647, %blk_exit12 ], [ %new_558, %brif_next ]
  %new_571 = load i32, i32* %.pre-phi, align 4
  ret i32 %new_571

loop_entry:                                       ; preds = %allocator, %brif_next14
  %phi_575 = phi i32 [ %new_540, %allocator ], [ %new_705, %brif_next14 ]
  %new_579 = inttoptr i32 %phi_575 to i8*
  %new_583 = load i8, i8* %new_579, align 1
  %new_590 = icmp slt i8 %new_583, 48
  %new_597 = icmp slt i8 %new_583, 58
  %new_601 = zext i1 %new_597 to i32
  %_local_25.0 = select i1 %new_590, i32 0, i32 %new_601
  %brif_val13.not.not = icmp eq i32 %_local_25.0, 0
  br i1 %brif_val13.not.not, label %blk_exit12, label %brif_next14

blk_exit12:                                       ; preds = %loop_entry
  %calcOffset21 = add i32 %stack_addr, -12
  %new_632 = inttoptr i32 %calcOffset21 to i32*
  %new_636 = load i32, i32* %new_632, align 4
  %calcOffset22 = add i32 %stack_addr, -4
  %new_647 = inttoptr i32 %calcOffset22 to i32*
  store i32 %new_636, i32* %new_647, align 4
  br label %blk_exit

brif_next14:                                      ; preds = %loop_entry
  %calcOffset15 = add i32 %stack_addr, -12
  %new_660 = inttoptr i32 %calcOffset15 to i32*
  %new_664 = load i32, i32* %new_660, align 4
  %new_668 = mul i32 %new_664, 10
  %new_675 = sext i8 %new_583 to i32
  %new_688 = add nsw i32 %new_675, -48
  %new_692 = add i32 %new_668, %new_688
  store i32 %new_692, i32* %new_660, align 4
  %new_698 = load i32, i32* %new_536, align 4
  %new_705 = add i32 %new_698, 1
  store i32 %new_705, i32* %new_536, align 4
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @strlen(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -8
  %new_726 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_726, align 4
  %calcOffset1 = add i32 %stack_addr, -12
  %new_739 = inttoptr i32 %calcOffset1 to i32*
  store i32 0, i32* %new_739, align 4
  %calcOffset2 = add i32 %stack_addr, -8
  %new_755 = inttoptr i32 %calcOffset2 to i32*
  %new_759 = load i32, i32* %new_755, align 4
  %.not = icmp eq i32 %new_759, 0
  br i1 %.not, label %brif_next, label %loop_entry

brif_next:                                        ; preds = %allocator
  %calcOffset4 = add i32 %stack_addr, -4
  %new_777 = inttoptr i32 %calcOffset4 to i32*
  store i32 0, i32* %new_777, align 4
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit5, %brif_next
  %.pre-phi = phi i32* [ %new_844, %blk_exit5 ], [ %new_777, %brif_next ]
  %new_790 = load i32, i32* %.pre-phi, align 4
  ret i32 %new_790

loop_entry:                                       ; preds = %allocator, %brif_next10
  %phi_794 = phi i32 [ %new_759, %allocator ], [ %.pre, %brif_next10 ]
  %new_801 = add i32 %phi_794, 1
  store i32 %new_801, i32* %new_755, align 4
  %new_807 = inttoptr i32 %phi_794 to i8*
  %new_811 = load i8, i8* %new_807, align 1
  %.not16 = icmp eq i8 %new_811, 0
  br i1 %.not16, label %blk_exit5, label %brif_next10

blk_exit5:                                        ; preds = %loop_entry
  %calcOffset13 = add i32 %stack_addr, -12
  %new_829 = inttoptr i32 %calcOffset13 to i32*
  %new_833 = load i32, i32* %new_829, align 4
  %calcOffset14 = add i32 %stack_addr, -4
  %new_844 = inttoptr i32 %calcOffset14 to i32*
  store i32 %new_833, i32* %new_844, align 4
  br label %blk_exit

brif_next10:                                      ; preds = %loop_entry
  %calcOffset11 = add i32 %stack_addr, -12
  %new_857 = inttoptr i32 %calcOffset11 to i32*
  %new_861 = load i32, i32* %new_857, align 4
  %new_868 = add i32 %new_861, 1
  store i32 %new_868, i32* %new_857, align 4
  %.pre = load i32, i32* %new_755, align 4
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @strcpy(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_893 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_893, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_906 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_906, align 4
  %calcOffset2 = add i32 %stack_addr, -4
  %new_919 = inttoptr i32 %calcOffset2 to i32*
  %new_923 = load i32, i32* %new_919, align 4
  %calcOffset3 = add i32 %stack_addr, -12
  %new_934 = inttoptr i32 %calcOffset3 to i32*
  store i32 %new_923, i32* %new_934, align 4
  br label %loop_entry

loop_entry:                                       ; preds = %loop_entry, %allocator
  %calcOffset4 = add i32 %stack_addr, -8
  %new_947 = inttoptr i32 %calcOffset4 to i32*
  %new_951 = load i32, i32* %new_947, align 4
  %new_958 = add i32 %new_951, 1
  store i32 %new_958, i32* %new_947, align 4
  %new_964 = inttoptr i32 %new_951 to i8*
  %new_968 = load i8, i8* %new_964, align 1
  %new_972 = load i32, i32* %new_934, align 4
  %new_979 = add i32 %new_972, 1
  store i32 %new_979, i32* %new_934, align 4
  %new_983 = inttoptr i32 %new_972 to i8*
  store i8 %new_968, i8* %new_983, align 1
  %.not = icmp eq i8 %new_968, 0
  br i1 %.not, label %blk_exit, label %loop_entry

blk_exit:                                         ; preds = %loop_entry
  %new_996 = load i32, i32* %new_919, align 4
  ret i32 %new_996
}

; Function Attrs: null_pointer_is_valid
define i32 @strncpy(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %new_1011 = add i32 %stack_addr, -16
  %calcOffset = add i32 %stack_addr, -4
  %new_1022 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1022, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1035 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1035, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1048 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_1048, align 4
  %new_1054 = inttoptr i32 %new_1011 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next11, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_1250, %brif_next11 ]
  store i32 %storemerge, i32* %new_1054, align 4
  %new_1064 = load i32, i32* %new_1048, align 4
  %.not = icmp ult i32 %storemerge, %new_1064
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %loop_entry
  %calcOffset6 = add i32 %stack_addr, -8
  %new_1079 = inttoptr i32 %calcOffset6 to i32*
  %new_1083 = load i32, i32* %new_1079, align 4
  %new_1087 = add i32 %new_1083, %storemerge
  %new_1091 = inttoptr i32 %new_1087 to i8*
  %new_1095 = load i8, i8* %new_1091, align 1
  %new_1102 = icmp ne i8 %new_1095, 0
  %new_1106 = zext i1 %new_1102 to i32
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %loop_entry
  %_local_15.0 = phi i32 [ %new_1106, %brif_next ], [ 0, %loop_entry ]
  %brif_val10.not.not = icmp eq i32 %_local_15.0, 0
  br i1 %brif_val10.not.not, label %loop_entry21, label %brif_next11

loop_entry21:                                     ; preds = %blk_exit, %brif_next25
  %phi_1121 = phi i32 [ %new_1064, %blk_exit ], [ %.pre33, %brif_next25 ]
  %phi_1125 = phi i32 [ %storemerge, %blk_exit ], [ %new_1168, %brif_next25 ]
  %.not32 = icmp ult i32 %phi_1125, %phi_1121
  br i1 %.not32, label %brif_next25, label %blk_exit20

brif_next25:                                      ; preds = %loop_entry21
  %calcOffset26 = add i32 %stack_addr, -4
  %new_1140 = inttoptr i32 %calcOffset26 to i32*
  %new_1144 = load i32, i32* %new_1140, align 4
  %new_1148 = add i32 %new_1144, %phi_1125
  %new_1152 = inttoptr i32 %new_1148 to i8*
  store i8 0, i8* %new_1152, align 1
  %new_1161 = load i32, i32* %new_1054, align 4
  %new_1168 = add i32 %new_1161, 1
  store i32 %new_1168, i32* %new_1054, align 4
  %.pre33 = load i32, i32* %new_1048, align 4
  br label %loop_entry21

blk_exit20:                                       ; preds = %loop_entry21
  %calcOffset31 = add i32 %stack_addr, -4
  %new_1183 = inttoptr i32 %calcOffset31 to i32*
  %new_1187 = load i32, i32* %new_1183, align 4
  ret i32 %new_1187

brif_next11:                                      ; preds = %blk_exit
  %calcOffset12 = add i32 %stack_addr, -8
  %new_1198 = inttoptr i32 %calcOffset12 to i32*
  %new_1202 = load i32, i32* %new_1198, align 4
  %new_1206 = add i32 %new_1202, %storemerge
  %new_1210 = inttoptr i32 %new_1206 to i8*
  %new_1214 = load i8, i8* %new_1210, align 1
  %calcOffset15 = add i32 %stack_addr, -4
  %new_1225 = inttoptr i32 %calcOffset15 to i32*
  %new_1229 = load i32, i32* %new_1225, align 4
  %new_1233 = add i32 %new_1229, %storemerge
  %new_1237 = inttoptr i32 %new_1233 to i8*
  store i8 %new_1214, i8* %new_1237, align 1
  %new_1243 = load i32, i32* %new_1054, align 4
  %new_1250 = add i32 %new_1243, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @strcat(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1320 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1320, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1333 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1333, align 4
  %calcOffset2 = add i32 %stack_addr, -4
  %new_1346 = inttoptr i32 %calcOffset2 to i32*
  %new_1350 = load i32, i32* %new_1346, align 4
  %calcOffset3 = add i32 %stack_addr, -12
  %new_1361 = inttoptr i32 %calcOffset3 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ %new_1350, %allocator ], [ %new_1449, %brif_next ]
  store i32 %storemerge, i32* %new_1361, align 4
  %new_1371 = inttoptr i32 %storemerge to i8*
  %new_1375 = load i8, i8* %new_1371, align 1
  %.not = icmp eq i8 %new_1375, 0
  br i1 %.not, label %loop_entry9, label %brif_next

loop_entry9:                                      ; preds = %loop_entry9, %loop_entry
  %calcOffset10 = add i32 %stack_addr, -8
  %new_1393 = inttoptr i32 %calcOffset10 to i32*
  %new_1397 = load i32, i32* %new_1393, align 4
  %new_1404 = add i32 %new_1397, 1
  store i32 %new_1404, i32* %new_1393, align 4
  %new_1410 = inttoptr i32 %new_1397 to i8*
  %new_1414 = load i8, i8* %new_1410, align 1
  %new_1418 = load i32, i32* %new_1361, align 4
  %new_1425 = add i32 %new_1418, 1
  store i32 %new_1425, i32* %new_1361, align 4
  %new_1429 = inttoptr i32 %new_1418 to i8*
  store i8 %new_1414, i8* %new_1429, align 1
  %.not19 = icmp eq i8 %new_1414, 0
  br i1 %.not19, label %blk_exit8, label %loop_entry9

blk_exit8:                                        ; preds = %loop_entry9
  %new_1442 = load i32, i32* %new_1346, align 4
  ret i32 %new_1442

brif_next:                                        ; preds = %loop_entry
  %new_1449 = add i32 %storemerge, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @strncat(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %new_1464 = add i32 %stack_addr, -16
  %calcOffset = add i32 %stack_addr, -4
  %new_1475 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1475, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1488 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1488, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1501 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_1501, align 4
  %calcOffset3 = add i32 %stack_addr, -4
  %new_1514 = inttoptr i32 %calcOffset3 to i32*
  %new_1518 = load i32, i32* %new_1514, align 4
  %new_1522 = inttoptr i32 %new_1464 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ %new_1518, %allocator ], [ %new_1656, %brif_next ]
  store i32 %storemerge, i32* %new_1522, align 4
  %new_1532 = inttoptr i32 %storemerge to i8*
  %new_1536 = load i8, i8* %new_1532, align 1
  %.not = icmp eq i8 %new_1536, 0
  br i1 %.not, label %loop_entry9, label %brif_next

loop_entry9:                                      ; preds = %blk_exit12, %loop_entry
  %new_1547 = load i32, i32* %new_1501, align 4
  %new_1554 = add i32 %new_1547, -1
  store i32 %new_1554, i32* %new_1501, align 4
  %new_1561 = icmp eq i32 %new_1547, 0
  br i1 %new_1561, label %blk_exit12, label %brif_next14

blk_exit12:                                       ; preds = %brif_next14, %loop_entry9
  %_local_24.0 = phi i32 [ 0, %loop_entry9 ], [ %new_1649, %brif_next14 ]
  %brif_val22.not.not = icmp eq i32 %_local_24.0, 0
  br i1 %brif_val22.not.not, label %blk_exit21, label %loop_entry9

blk_exit21:                                       ; preds = %blk_exit12
  %new_1576 = load i32, i32* %new_1522, align 4
  %new_1580 = inttoptr i32 %new_1576 to i8*
  store i8 0, i8* %new_1580, align 1
  %new_1589 = load i32, i32* %new_1514, align 4
  ret i32 %new_1589

brif_next14:                                      ; preds = %loop_entry9
  %calcOffset15 = add i32 %stack_addr, -8
  %new_1600 = inttoptr i32 %calcOffset15 to i32*
  %new_1604 = load i32, i32* %new_1600, align 4
  %new_1611 = add i32 %new_1604, 1
  store i32 %new_1611, i32* %new_1600, align 4
  %new_1617 = inttoptr i32 %new_1604 to i8*
  %new_1621 = load i8, i8* %new_1617, align 1
  %new_1625 = load i32, i32* %new_1522, align 4
  %new_1632 = add i32 %new_1625, 1
  store i32 %new_1632, i32* %new_1522, align 4
  %new_1636 = inttoptr i32 %new_1625 to i8*
  store i8 %new_1621, i8* %new_1636, align 1
  %new_1645 = icmp ne i8 %new_1621, 0
  %new_1649 = zext i1 %new_1645 to i32
  br label %blk_exit12

brif_next:                                        ; preds = %loop_entry
  %new_1656 = add i32 %storemerge, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @memset(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %new_1674 = add i32 %stack_addr, -16
  %calcOffset = add i32 %stack_addr, -4
  %new_1685 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1685, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1698 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1698, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1711 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_1711, align 4
  %calcOffset3 = add i32 %stack_addr, -4
  %new_1724 = inttoptr i32 %calcOffset3 to i32*
  %new_1728 = load i32, i32* %new_1724, align 4
  %new_1732 = inttoptr i32 %new_1674 to i32*
  store i32 %new_1728, i32* %new_1732, align 4
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %new_1738 = load i32, i32* %new_1711, align 4
  %new_1745 = add i32 %new_1738, -1
  store i32 %new_1745, i32* %new_1711, align 4
  %new_1752 = icmp eq i32 %new_1738, 0
  br i1 %new_1752, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  %new_1756 = load i32, i32* %new_1724, align 4
  ret i32 %new_1756

brif_next:                                        ; preds = %loop_entry
  %calcOffset7 = add i32 %stack_addr, -8
  %new_1767 = inttoptr i32 %calcOffset7 to i32*
  %new_1771 = load i32, i32* %new_1767, align 4
  %new_1775 = load i32, i32* %new_1732, align 4
  %new_1782 = add i32 %new_1775, 1
  store i32 %new_1782, i32* %new_1732, align 4
  %new_1786 = inttoptr i32 %new_1775 to i8*
  %new_1790 = trunc i32 %new_1771 to i8
  store i8 %new_1790, i8* %new_1786, align 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @memcpy(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1811 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1811, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1824 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1824, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1837 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_1837, align 4
  %calcOffset3 = add i32 %stack_addr, -4
  %new_1850 = inttoptr i32 %calcOffset3 to i32*
  %calcOffset4 = add i32 %stack_addr, -16
  %new_1861 = inttoptr i32 %calcOffset4 to i32*
  %calcOffset6 = add i32 %stack_addr, -20
  %new_1872 = inttoptr i32 %calcOffset6 to i32*
  %new_1876 = ptrtoint [0 x i8]* %stack to i32
  %new_1883 = add i32 %new_1876, -8
  %new_1887 = inttoptr i32 %new_1883 to i8*
  %new_1891 = ptrtoint [0 x i8]* %stack to i32
  %new_1898 = add i32 %new_1891, -20
  %new_1902 = inttoptr i32 %new_1898 to i8*
  call void @llvm.memcpy.p0i8.p0i8.i64(i8* %new_1902, i8* %new_1887, i64 8, i1 true)
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %new_1927 = load i32, i32* %new_1837, align 4
  %new_1934 = add i32 %new_1927, -1
  store i32 %new_1934, i32* %new_1837, align 4
  %new_1941 = icmp eq i32 %new_1927, 0
  br i1 %new_1941, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  %new_1945 = load i32, i32* %new_1850, align 4
  ret i32 %new_1945

brif_next:                                        ; preds = %loop_entry
  %new_1949 = load i32, i32* %new_1872, align 4
  %new_1956 = add i32 %new_1949, 1
  store i32 %new_1956, i32* %new_1872, align 4
  %new_1962 = inttoptr i32 %new_1949 to i8*
  %new_1966 = load i8, i8* %new_1962, align 1
  %new_1970 = load i32, i32* %new_1861, align 4
  %new_1977 = add i32 %new_1970, 1
  store i32 %new_1977, i32* %new_1861, align 4
  %new_1983 = inttoptr i32 %new_1970 to i8*
  store i8 %new_1966, i8* %new_1983, align 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define void @printLine(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2004 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_2004, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define void @printIntLine(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2025 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_2025, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define void @printHexCharLine(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -1
  %new_2046 = inttoptr i32 %calcOffset to i8*
  %new_2050 = trunc i32 %_arg_0 to i8
  store i8 %new_2050, i8* %new_2046, align 1
  ret void
}

; Function Attrs: null_pointer_is_valid
define void @printFloatLine(float %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2071 = inttoptr i32 %calcOffset to float*
  store float %_arg_0, float* %new_2071, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define i32 @time(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1296 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1296, align 4
  ret i32 123456789
}

; Function Attrs: null_pointer_is_valid
define void @srand(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1275 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1275, align 4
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
define void @CWE134_Uncontrolled_Format_String__char_environment_printf_17_bad() #0 {
allocator:
  %stack = alloca [128 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [128 x i8]* %stack to i32
  %new_2100 = add i32 %stack_addr, -112
  %new_2110 = call i32 @memset(i32 %new_2100, i32 0, i32 100)
  %calcOffset = add i32 %stack_addr, -12
  %new_2121 = inttoptr i32 %calcOffset to i32*
  store i32 %new_2100, i32* %new_2121, align 4
  %calcOffset1 = add i32 %stack_addr, -4
  %new_2134 = inttoptr i32 %calcOffset1 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %blk_exit7, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_2274, %blk_exit7 ]
  store i32 %storemerge, i32* %new_2134, align 4
  %new_2147 = icmp sgt i32 %storemerge, 0
  br i1 %new_2147, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  %calcOffset16 = add i32 %stack_addr, -8
  %new_2158 = inttoptr i32 %calcOffset16 to i32*
  br label %loop_entry18

loop_entry18:                                     ; preds = %brif_next21, %blk_exit
  %storemerge25 = phi i32 [ 0, %blk_exit ], [ %new_2204, %brif_next21 ]
  store i32 %storemerge25, i32* %new_2158, align 4
  %new_2171 = icmp sgt i32 %storemerge25, 0
  br i1 %new_2171, label %blk_exit17, label %brif_next21

blk_exit17:                                       ; preds = %loop_entry18
  ret void

brif_next21:                                      ; preds = %loop_entry18
  %calcOffset22 = add i32 %stack_addr, -12
  %new_2182 = inttoptr i32 %calcOffset22 to i32*
  %new_2186 = load i32, i32* %new_2182, align 4
  %new_2193 = call i32 @printf(i32 %new_2186, i32 0)
  %new_2197 = load i32, i32* %new_2158, align 4
  %new_2204 = add i32 %new_2197, 1
  br label %loop_entry18

brif_next:                                        ; preds = %loop_entry
  %calcOffset3 = add i32 %stack_addr, -12
  %new_2215 = inttoptr i32 %calcOffset3 to i32*
  %new_2219 = load i32, i32* %new_2215, align 4
  %new_2223 = call i32 @strlen(i32 %new_2219)
  %calcOffset4 = add i32 %stack_addr, -116
  %new_2234 = inttoptr i32 %calcOffset4 to i32*
  store i32 %new_2223, i32* %new_2234, align 4
  %new_2243 = call i32 @getenv(i32 1052)
  %calcOffset5 = add i32 %stack_addr, -120
  %new_2254 = inttoptr i32 %calcOffset5 to i32*
  store i32 %new_2243, i32* %new_2254, align 4
  %.not = icmp eq i32 %new_2243, 0
  br i1 %.not, label %blk_exit7, label %brif_next9

blk_exit7:                                        ; preds = %brif_next9, %brif_next
  %new_2267 = load i32, i32* %new_2134, align 4
  %new_2274 = add i32 %new_2267, 1
  br label %loop_entry

brif_next9:                                       ; preds = %brif_next
  %new_2278 = load i32, i32* %new_2215, align 4
  %new_2282 = load i32, i32* %new_2234, align 4
  %new_2286 = add i32 %new_2278, %new_2282
  %new_2293 = sub i32 99, %new_2282
  %new_2297 = call i32 @strncat(i32 %new_2286, i32 %new_2243, i32 %new_2293)
  br label %blk_exit7
}

; Function Attrs: null_pointer_is_valid
define void @CWE134_Uncontrolled_Format_String__char_environment_printf_17_good() #0 {
allocator:
  call void @goodB2G()
  call void @goodG2B()
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @goodB2G() #0 {
allocator:
  %stack = alloca [128 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [128 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -128
  %new_2325 = add i32 %stack_addr, -112
  %new_2335 = call i32 @memset(i32 %new_2325, i32 0, i32 100)
  %calcOffset = add i32 %stack_addr, -12
  %new_2346 = inttoptr i32 %calcOffset to i32*
  store i32 %new_2325, i32* %new_2346, align 4
  %calcOffset1 = add i32 %stack_addr, -4
  %new_2359 = inttoptr i32 %calcOffset1 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %blk_exit7, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_2505, %blk_exit7 ]
  store i32 %storemerge, i32* %new_2359, align 4
  %new_2372 = icmp sgt i32 %storemerge, 0
  br i1 %new_2372, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  %calcOffset16 = add i32 %stack_addr, -8
  %new_2383 = inttoptr i32 %calcOffset16 to i32*
  br label %loop_entry18

loop_entry18:                                     ; preds = %brif_next21, %blk_exit
  %storemerge26 = phi i32 [ 0, %blk_exit ], [ %new_2435, %brif_next21 ]
  store i32 %storemerge26, i32* %new_2383, align 4
  %new_2396 = icmp sgt i32 %storemerge26, 0
  br i1 %new_2396, label %blk_exit17, label %brif_next21

blk_exit17:                                       ; preds = %loop_entry18
  ret void

brif_next21:                                      ; preds = %loop_entry18
  %calcOffset22 = add i32 %stack_addr, -12
  %new_2407 = inttoptr i32 %calcOffset22 to i32*
  %new_2411 = load i32, i32* %new_2407, align 4
  %new_2415 = inttoptr i32 %stack_end to i32*
  store i32 %new_2411, i32* %new_2415, align 4
  %new_2424 = call i32 @printf(i32 1056, i32 %stack_end)
  %new_2428 = load i32, i32* %new_2383, align 4
  %new_2435 = add i32 %new_2428, 1
  br label %loop_entry18

brif_next:                                        ; preds = %loop_entry
  %calcOffset3 = add i32 %stack_addr, -12
  %new_2446 = inttoptr i32 %calcOffset3 to i32*
  %new_2450 = load i32, i32* %new_2446, align 4
  %new_2454 = call i32 @strlen(i32 %new_2450)
  %calcOffset4 = add i32 %stack_addr, -116
  %new_2465 = inttoptr i32 %calcOffset4 to i32*
  store i32 %new_2454, i32* %new_2465, align 4
  %new_2474 = call i32 @getenv(i32 1052)
  %calcOffset5 = add i32 %stack_addr, -120
  %new_2485 = inttoptr i32 %calcOffset5 to i32*
  store i32 %new_2474, i32* %new_2485, align 4
  %.not = icmp eq i32 %new_2474, 0
  br i1 %.not, label %blk_exit7, label %brif_next9

blk_exit7:                                        ; preds = %brif_next9, %brif_next
  %new_2498 = load i32, i32* %new_2359, align 4
  %new_2505 = add i32 %new_2498, 1
  br label %loop_entry

brif_next9:                                       ; preds = %brif_next
  %new_2509 = load i32, i32* %new_2446, align 4
  %new_2513 = load i32, i32* %new_2465, align 4
  %new_2517 = add i32 %new_2509, %new_2513
  %new_2524 = sub i32 99, %new_2513
  %new_2528 = call i32 @strncat(i32 %new_2517, i32 %new_2474, i32 %new_2524)
  br label %blk_exit7
}

; Function Attrs: null_pointer_is_valid
define internal void @goodG2B() #0 {
allocator:
  %stack = alloca [112 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [112 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -112
  %new_2559 = call i32 @memset(i32 %stack_end, i32 0, i32 100)
  %calcOffset = add i32 %stack_addr, -12
  %new_2570 = inttoptr i32 %calcOffset to i32*
  store i32 %stack_end, i32* %new_2570, align 4
  %calcOffset1 = add i32 %stack_addr, -4
  %new_2583 = inttoptr i32 %calcOffset1 to i32*
  store i32 0, i32* %new_2583, align 4
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %phi_2592 = phi i32 [ %.pre, %brif_next ], [ 0, %allocator ]
  %calcOffset2 = add i32 %stack_addr, -4
  %new_2603 = inttoptr i32 %calcOffset2 to i32*
  %new_2610 = icmp sgt i32 %phi_2592, 0
  br i1 %new_2610, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  %calcOffset6 = add i32 %stack_addr, -8
  %new_2621 = inttoptr i32 %calcOffset6 to i32*
  br label %loop_entry8

loop_entry8:                                      ; preds = %brif_next11, %blk_exit
  %storemerge = phi i32 [ 0, %blk_exit ], [ %new_2667, %brif_next11 ]
  store i32 %storemerge, i32* %new_2621, align 4
  %new_2634 = icmp sgt i32 %storemerge, 0
  br i1 %new_2634, label %blk_exit7, label %brif_next11

blk_exit7:                                        ; preds = %loop_entry8
  ret void

brif_next11:                                      ; preds = %loop_entry8
  %calcOffset12 = add i32 %stack_addr, -12
  %new_2645 = inttoptr i32 %calcOffset12 to i32*
  %new_2649 = load i32, i32* %new_2645, align 4
  %new_2656 = call i32 @printf(i32 %new_2649, i32 0)
  %new_2660 = load i32, i32* %new_2621, align 4
  %new_2667 = add i32 %new_2660, 1
  br label %loop_entry8

brif_next:                                        ; preds = %loop_entry
  %calcOffset3 = add i32 %stack_addr, -12
  %new_2678 = inttoptr i32 %calcOffset3 to i32*
  %new_2682 = load i32, i32* %new_2678, align 4
  %new_2689 = call i32 @strcpy(i32 %new_2682, i32 1036)
  %new_2693 = load i32, i32* %new_2603, align 4
  %new_2700 = add i32 %new_2693, 1
  store i32 %new_2700, i32* %new_2603, align 4
  %.pre = load i32, i32* %new_2583, align 4
  br label %loop_entry
}

; Function Attrs: argmemonly nofree nounwind willreturn
declare void @llvm.memcpy.p0i8.p0i8.i64(i8* noalias nocapture writeonly, i8* noalias nocapture readonly, i64, i1 immarg) #1

attributes #0 = { null_pointer_is_valid }
attributes #1 = { argmemonly nofree nounwind willreturn }

!0 = !{!"true"}
!1 = !{!"negative"}
