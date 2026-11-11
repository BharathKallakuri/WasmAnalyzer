; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/Project/tests/fixtures/juliet/cwe121_17.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/Project/tests/fixtures/juliet/cwe121_17.wasm"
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
  %new_277 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_277, align 4
  ret i32 1132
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
define void @CWE121_Stack_Based_Buffer_Overflow__CWE129_fgets_17_bad() #0 {
allocator:
  %stack = alloca [80 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [80 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -80
  %calcOffset = add i32 %stack_addr, -12
  %new_2111 = inttoptr i32 %calcOffset to i32*
  store i32 -1, i32* %new_2111, align 4
  %calcOffset1 = add i32 %stack_addr, -4
  %new_2127 = inttoptr i32 %calcOffset1 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %blk_exit6, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_2397, %blk_exit6 ]
  store i32 %storemerge, i32* %new_2127, align 4
  %new_2140 = icmp sgt i32 %storemerge, 0
  br i1 %new_2140, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  %calcOffset13 = add i32 %stack_addr, -8
  %new_2151 = inttoptr i32 %calcOffset13 to i32*
  br label %loop_entry15

loop_entry15:                                     ; preds = %blk_exit25, %blk_exit
  %storemerge44 = phi i32 [ 0, %blk_exit ], [ %new_2310, %blk_exit25 ]
  store i32 %storemerge44, i32* %new_2151, align 4
  %new_2164 = icmp sgt i32 %storemerge44, 0
  br i1 %new_2164, label %blk_exit14, label %brif_next18

blk_exit14:                                       ; preds = %loop_entry15
  ret void

brif_next18:                                      ; preds = %loop_entry15
  %new_2168 = ptrtoint [80 x i8]* %stack to i32
  %new_2175 = add i32 %new_2168, -80
  %new_2179 = inttoptr i32 %new_2175 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2179, i8 0, i64 40, i1 true)
  %calcOffset24 = add i32 %stack_addr, -12
  %new_2214 = inttoptr i32 %calcOffset24 to i32*
  %new_2218 = load i32, i32* %new_2214, align 4
  %brif_val27.not = icmp sgt i32 %new_2218, -1
  br i1 %brif_val27.not, label %brif_next28, label %blk_exit26

brif_next28:                                      ; preds = %brif_next18
  %new_2229 = shl i32 %new_2218, 2
  %new_2236 = add i32 %stack_end, %new_2229
  %new_2240 = inttoptr i32 %new_2236 to i32*
  store i32 1, i32* %new_2240, align 4
  %calcOffset31 = add i32 %stack_addr, -36
  %new_2256 = inttoptr i32 %calcOffset31 to i32*
  br label %loop_entry33

loop_entry33:                                     ; preds = %brif_next36, %brif_next28
  %storemerge45 = phi i32 [ 0, %brif_next28 ], [ %new_2299, %brif_next36 ]
  store i32 %storemerge45, i32* %new_2256, align 4
  %new_2269 = icmp sgt i32 %storemerge45, 9
  br i1 %new_2269, label %blk_exit25, label %brif_next36

brif_next36:                                      ; preds = %loop_entry33
  %new_2273 = shl i32 %storemerge45, 2
  %new_2280 = add i32 %stack_end, %new_2273
  %new_2284 = inttoptr i32 %new_2280 to i32*
  %new_2288 = load i32, i32* %new_2284, align 4
  call void @printIntLine(i32 %new_2288)
  %new_2292 = load i32, i32* %new_2256, align 4
  %new_2299 = add i32 %new_2292, 1
  br label %loop_entry33

blk_exit25:                                       ; preds = %loop_entry33, %blk_exit26
  %new_2303 = load i32, i32* %new_2151, align 4
  %new_2310 = add i32 %new_2303, 1
  br label %loop_entry15

blk_exit26:                                       ; preds = %brif_next18
  call void @printLine(i32 1072)
  br label %blk_exit25

brif_next:                                        ; preds = %loop_entry
  %calcOffset4 = add i32 %stack_addr, -32
  %new_2324 = ptrtoint [80 x i8]* %stack to i32
  %new_2331 = add i32 %new_2324, -32
  %new_2335 = inttoptr i32 %new_2331 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2335, i8 0, i64 14, i1 true)
  %new_2369 = load i32, i32* inttoptr (i32 1120 to i32*), align 32
  %new_2376 = call i32 @fgets(i32 %calcOffset4, i32 14, i32 %new_2369)
  %.not = icmp eq i32 %new_2376, 0
  br i1 %.not, label %blk_exit7, label %brif_next9

blk_exit7:                                        ; preds = %brif_next
  call void @printLine(i32 1104)
  br label %blk_exit6

blk_exit6:                                        ; preds = %blk_exit7, %brif_next9
  %new_2390 = load i32, i32* %new_2127, align 4
  %new_2397 = add i32 %new_2390, 1
  br label %loop_entry

brif_next9:                                       ; preds = %brif_next
  %new_2401 = call i32 @atoi(i32 %calcOffset4)
  %calcOffset10 = add i32 %stack_addr, -12
  %new_2412 = inttoptr i32 %calcOffset10 to i32*
  store i32 %new_2401, i32* %new_2412, align 4
  br label %blk_exit6
}

; Function Attrs: null_pointer_is_valid
define void @CWE121_Stack_Based_Buffer_Overflow__CWE129_fgets_17_good() #0 {
allocator:
  call void @goodB2G()
  call void @goodG2B()
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @goodB2G() #0 {
allocator:
  %stack = alloca [80 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [80 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -80
  %calcOffset = add i32 %stack_addr, -12
  %new_2449 = inttoptr i32 %calcOffset to i32*
  store i32 -1, i32* %new_2449, align 4
  %calcOffset1 = add i32 %stack_addr, -4
  %new_2465 = inttoptr i32 %calcOffset1 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %blk_exit6, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_2740, %blk_exit6 ]
  store i32 %storemerge, i32* %new_2465, align 4
  %new_2478 = icmp sgt i32 %storemerge, 0
  br i1 %new_2478, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  %calcOffset13 = add i32 %stack_addr, -8
  %new_2489 = inttoptr i32 %calcOffset13 to i32*
  br label %loop_entry15

loop_entry15:                                     ; preds = %blk_exit25, %blk_exit
  %storemerge47 = phi i32 [ 0, %blk_exit ], [ %new_2588, %blk_exit25 ]
  store i32 %storemerge47, i32* %new_2489, align 4
  %new_2502 = icmp sgt i32 %storemerge47, 0
  br i1 %new_2502, label %blk_exit14, label %brif_next18

blk_exit14:                                       ; preds = %loop_entry15
  ret void

brif_next18:                                      ; preds = %loop_entry15
  %new_2506 = ptrtoint [80 x i8]* %stack to i32
  %new_2513 = add i32 %new_2506, -80
  %new_2517 = inttoptr i32 %new_2513 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2517, i8 0, i64 40, i1 true)
  %calcOffset24 = add i32 %stack_addr, -12
  %new_2552 = inttoptr i32 %calcOffset24 to i32*
  %new_2556 = load i32, i32* %new_2552, align 4
  %brif_val27.not = icmp sle i32 %new_2556, -1
  %new_2570 = icmp sgt i32 %new_2556, 9
  %or.cond = or i1 %brif_val27.not, %new_2570
  br i1 %or.cond, label %blk_exit26, label %brif_next31

blk_exit26:                                       ; preds = %brif_next18
  call void @printLine(i32 1036)
  br label %blk_exit25

blk_exit25:                                       ; preds = %loop_entry36, %blk_exit26
  %new_2581 = load i32, i32* %new_2489, align 4
  %new_2588 = add i32 %new_2581, 1
  br label %loop_entry15

brif_next31:                                      ; preds = %brif_next18
  %new_2592 = shl i32 %new_2556, 2
  %new_2599 = add i32 %stack_end, %new_2592
  %new_2603 = inttoptr i32 %new_2599 to i32*
  store i32 1, i32* %new_2603, align 4
  %calcOffset34 = add i32 %stack_addr, -36
  %new_2619 = inttoptr i32 %calcOffset34 to i32*
  br label %loop_entry36

loop_entry36:                                     ; preds = %brif_next39, %brif_next31
  %storemerge48 = phi i32 [ 0, %brif_next31 ], [ %new_2662, %brif_next39 ]
  store i32 %storemerge48, i32* %new_2619, align 4
  %new_2632 = icmp sgt i32 %storemerge48, 9
  br i1 %new_2632, label %blk_exit25, label %brif_next39

brif_next39:                                      ; preds = %loop_entry36
  %new_2636 = shl i32 %storemerge48, 2
  %new_2643 = add i32 %stack_end, %new_2636
  %new_2647 = inttoptr i32 %new_2643 to i32*
  %new_2651 = load i32, i32* %new_2647, align 4
  call void @printIntLine(i32 %new_2651)
  %new_2655 = load i32, i32* %new_2619, align 4
  %new_2662 = add i32 %new_2655, 1
  br label %loop_entry36

brif_next:                                        ; preds = %loop_entry
  %calcOffset4 = add i32 %stack_addr, -32
  %new_2673 = ptrtoint [80 x i8]* %stack to i32
  %new_2680 = add i32 %new_2673, -32
  %new_2684 = inttoptr i32 %new_2680 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2684, i8 0, i64 14, i1 true)
  %new_2712 = load i32, i32* inttoptr (i32 1120 to i32*), align 32
  %new_2719 = call i32 @fgets(i32 %calcOffset4, i32 14, i32 %new_2712)
  %.not = icmp eq i32 %new_2719, 0
  br i1 %.not, label %blk_exit7, label %brif_next9

blk_exit7:                                        ; preds = %brif_next
  call void @printLine(i32 1104)
  br label %blk_exit6

blk_exit6:                                        ; preds = %blk_exit7, %brif_next9
  %new_2733 = load i32, i32* %new_2465, align 4
  %new_2740 = add i32 %new_2733, 1
  br label %loop_entry

brif_next9:                                       ; preds = %brif_next
  %new_2744 = call i32 @atoi(i32 %calcOffset4)
  %calcOffset10 = add i32 %stack_addr, -12
  %new_2755 = inttoptr i32 %calcOffset10 to i32*
  store i32 %new_2744, i32* %new_2755, align 4
  br label %blk_exit6
}

; Function Attrs: null_pointer_is_valid
define internal void @goodG2B() #0 {
allocator:
  %stack = alloca [64 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [64 x i8]* %stack to i32
  %stack_end = add i32 %stack_addr, -64
  %calcOffset = add i32 %stack_addr, -12
  %new_2792 = inttoptr i32 %calcOffset to i32*
  store i32 -1, i32* %new_2792, align 4
  %calcOffset1 = add i32 %stack_addr, -4
  %new_2808 = inttoptr i32 %calcOffset1 to i32*
  store i32 0, i32* %new_2808, align 4
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %phi_2817 = phi i32 [ %.pre, %brif_next ], [ 0, %allocator ]
  %calcOffset2 = add i32 %stack_addr, -4
  %new_2828 = inttoptr i32 %calcOffset2 to i32*
  %new_2835 = icmp sgt i32 %phi_2817, 0
  br i1 %new_2835, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  %calcOffset6 = add i32 %stack_addr, -8
  %new_2846 = inttoptr i32 %calcOffset6 to i32*
  br label %loop_entry8

loop_entry8:                                      ; preds = %blk_exit18, %blk_exit
  %storemerge = phi i32 [ 0, %blk_exit ], [ %new_3005, %blk_exit18 ]
  store i32 %storemerge, i32* %new_2846, align 4
  %new_2859 = icmp sgt i32 %storemerge, 0
  br i1 %new_2859, label %blk_exit7, label %brif_next11

blk_exit7:                                        ; preds = %loop_entry8
  ret void

brif_next11:                                      ; preds = %loop_entry8
  %new_2863 = ptrtoint [64 x i8]* %stack to i32
  %new_2870 = add i32 %new_2863, -64
  %new_2874 = inttoptr i32 %new_2870 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2874, i8 0, i64 40, i1 true)
  %calcOffset17 = add i32 %stack_addr, -12
  %new_2909 = inttoptr i32 %calcOffset17 to i32*
  %new_2913 = load i32, i32* %new_2909, align 4
  %brif_val20.not = icmp sgt i32 %new_2913, -1
  br i1 %brif_val20.not, label %brif_next21, label %blk_exit19

brif_next21:                                      ; preds = %brif_next11
  %new_2924 = shl i32 %new_2913, 2
  %new_2931 = add i32 %stack_end, %new_2924
  %new_2935 = inttoptr i32 %new_2931 to i32*
  store i32 1, i32* %new_2935, align 4
  %calcOffset24 = add i32 %stack_addr, -16
  %new_2951 = inttoptr i32 %calcOffset24 to i32*
  br label %loop_entry26

loop_entry26:                                     ; preds = %brif_next29, %brif_next21
  %storemerge38 = phi i32 [ 0, %brif_next21 ], [ %new_2994, %brif_next29 ]
  store i32 %storemerge38, i32* %new_2951, align 4
  %new_2964 = icmp sgt i32 %storemerge38, 9
  br i1 %new_2964, label %blk_exit18, label %brif_next29

brif_next29:                                      ; preds = %loop_entry26
  %new_2968 = shl i32 %storemerge38, 2
  %new_2975 = add i32 %stack_end, %new_2968
  %new_2979 = inttoptr i32 %new_2975 to i32*
  %new_2983 = load i32, i32* %new_2979, align 4
  call void @printIntLine(i32 %new_2983)
  %new_2987 = load i32, i32* %new_2951, align 4
  %new_2994 = add i32 %new_2987, 1
  br label %loop_entry26

blk_exit18:                                       ; preds = %loop_entry26, %blk_exit19
  %new_2998 = load i32, i32* %new_2846, align 4
  %new_3005 = add i32 %new_2998, 1
  br label %loop_entry8

blk_exit19:                                       ; preds = %brif_next11
  call void @printLine(i32 1072)
  br label %blk_exit18

brif_next:                                        ; preds = %loop_entry
  %calcOffset3 = add i32 %stack_addr, -12
  %new_3019 = inttoptr i32 %calcOffset3 to i32*
  store i32 7, i32* %new_3019, align 4
  %new_3028 = load i32, i32* %new_2828, align 4
  %new_3035 = add i32 %new_3028, 1
  store i32 %new_3035, i32* %new_2828, align 4
  %.pre = load i32, i32* %new_2808, align 4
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
