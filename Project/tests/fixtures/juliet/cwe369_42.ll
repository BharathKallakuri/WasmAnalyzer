; ModuleID = '/home/bharath-kallakuri/NotDecAnalysis/Project/tests/fixtures/juliet/cwe369_42.wasm'
source_filename = "/home/bharath-kallakuri/NotDecAnalysis/Project/tests/fixtures/juliet/cwe369_42.wasm"
target datalayout = "e-m:e-p:32:32-i64:64-n32:64-S128"
target triple = "wasm32-unknown-wasi"

@__stack_pointer = internal global i32 66672, !notdec.stackpointer !0
@__notdec_global_1 = constant i32 1092
@__notdec_global_2 = constant i32 1096
@__notdec_global_3 = constant i32 1100
@__notdec_global_4 = constant i32 1024
@__notdec_global_5 = constant i32 1028
@__notdec_global_6 = constant i32 1032
@__notdec_global_7 = constant i32 1108
@__notdec_global_8 = constant i32 1120
@__notdec_global_9 = constant i32 1112
@__notdec_global_10 = constant i32 1024
@__notdec_global_11 = constant i32 1124
@__notdec_global_12 = constant i32 1136
@__notdec_global_13 = constant i32 66672
@__notdec_global_14 = constant i32 1024
@__notdec_global_15 = constant i32 66672
@__notdec_global_16 = constant i32 131072
@__notdec_global_17 = constant i32 0
@__notdec_global_18 = constant i32 1
@__notdec_mem0 = global [131072 x i8] zeroinitializer
@__notdec_mem0_0x400 = internal constant [66 x i8] c"\01\00\00\00\00\00\00\00\05\00\00\00This would result in a divide by zero\00fgets() failed.\00", section ".addr_0x400", align 1
@__notdec_mem0_0x444 = internal global [24 x i8] c"\\\04\00\00\\\04\00\00\\\04\00\0042\00\00\01\00\00\00\05\00\00\00", section ".addr_0x444", align 1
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
  %new_307 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_307, align 4
  ret i32 1104
}

; Function Attrs: null_pointer_is_valid
define i32 @fgets(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_331 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_331, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_344 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_344, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_357 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_357, align 4
  %calcOffset3 = add i32 %stack_addr, -8
  %new_370 = inttoptr i32 %calcOffset3 to i32*
  %new_374 = load i32, i32* %new_370, align 4
  %new_381 = icmp slt i32 %new_374, 1
  br i1 %new_381, label %allocator.blk_exit_crit_edge, label %brif_next

allocator.blk_exit_crit_edge:                     ; preds = %allocator
  %.pre = add i32 %stack_addr, -4
  %.pre9 = inttoptr i32 %.pre to i32*
  br label %blk_exit

blk_exit:                                         ; preds = %allocator.blk_exit_crit_edge, %brif_next
  %.pre-phi = phi i32* [ %.pre9, %allocator.blk_exit_crit_edge ], [ %new_411, %brif_next ]
  %new_400 = load i32, i32* %.pre-phi, align 4
  ret i32 %new_400

brif_next:                                        ; preds = %allocator
  %calcOffset4 = add i32 %stack_addr, -4
  %new_411 = inttoptr i32 %calcOffset4 to i32*
  %new_415 = load i32, i32* %new_411, align 4
  %new_419 = inttoptr i32 %new_415 to i8*
  store i8 53, i8* %new_419, align 1
  %new_428 = load i32, i32* %new_411, align 4
  %calcOffset7 = add i32 %new_428, 1
  %new_439 = inttoptr i32 %calcOffset7 to i8*
  store i8 0, i8* %new_439, align 1
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define i32 @printf(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_463 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_463, align 4
  ret i32 1
}

; Function Attrs: null_pointer_is_valid
define i32 @snprintf(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2, i32 %_arg_3) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_487 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_487, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_500 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_500, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_513 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_513, align 4
  ret i32 1
}

; Function Attrs: null_pointer_is_valid
define i32 @atoi(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -8
  %new_537 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_537, align 4
  %calcOffset1 = add i32 %stack_addr, -12
  %new_550 = inttoptr i32 %calcOffset1 to i32*
  store i32 0, i32* %new_550, align 4
  %calcOffset2 = add i32 %stack_addr, -8
  %new_566 = inttoptr i32 %calcOffset2 to i32*
  %new_570 = load i32, i32* %new_566, align 4
  %.not = icmp eq i32 %new_570, 0
  br i1 %.not, label %brif_next, label %loop_entry

brif_next:                                        ; preds = %allocator
  %calcOffset4 = add i32 %stack_addr, -4
  %new_588 = inttoptr i32 %calcOffset4 to i32*
  store i32 0, i32* %new_588, align 4
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit12, %brif_next
  %.pre-phi = phi i32* [ %new_677, %blk_exit12 ], [ %new_588, %brif_next ]
  %new_601 = load i32, i32* %.pre-phi, align 4
  ret i32 %new_601

loop_entry:                                       ; preds = %allocator, %brif_next14
  %phi_605 = phi i32 [ %new_570, %allocator ], [ %new_735, %brif_next14 ]
  %new_609 = inttoptr i32 %phi_605 to i8*
  %new_613 = load i8, i8* %new_609, align 1
  %new_620 = icmp slt i8 %new_613, 48
  %new_627 = icmp slt i8 %new_613, 58
  %new_631 = zext i1 %new_627 to i32
  %_local_25.0 = select i1 %new_620, i32 0, i32 %new_631
  %brif_val13.not.not = icmp eq i32 %_local_25.0, 0
  br i1 %brif_val13.not.not, label %blk_exit12, label %brif_next14

blk_exit12:                                       ; preds = %loop_entry
  %calcOffset21 = add i32 %stack_addr, -12
  %new_662 = inttoptr i32 %calcOffset21 to i32*
  %new_666 = load i32, i32* %new_662, align 4
  %calcOffset22 = add i32 %stack_addr, -4
  %new_677 = inttoptr i32 %calcOffset22 to i32*
  store i32 %new_666, i32* %new_677, align 4
  br label %blk_exit

brif_next14:                                      ; preds = %loop_entry
  %calcOffset15 = add i32 %stack_addr, -12
  %new_690 = inttoptr i32 %calcOffset15 to i32*
  %new_694 = load i32, i32* %new_690, align 4
  %new_698 = mul i32 %new_694, 10
  %new_705 = sext i8 %new_613 to i32
  %new_718 = add nsw i32 %new_705, -48
  %new_722 = add i32 %new_698, %new_718
  store i32 %new_722, i32* %new_690, align 4
  %new_728 = load i32, i32* %new_566, align 4
  %new_735 = add i32 %new_728, 1
  store i32 %new_735, i32* %new_566, align 4
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @strlen(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -8
  %new_756 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_756, align 4
  %calcOffset1 = add i32 %stack_addr, -12
  %new_769 = inttoptr i32 %calcOffset1 to i32*
  store i32 0, i32* %new_769, align 4
  %calcOffset2 = add i32 %stack_addr, -8
  %new_785 = inttoptr i32 %calcOffset2 to i32*
  %new_789 = load i32, i32* %new_785, align 4
  %.not = icmp eq i32 %new_789, 0
  br i1 %.not, label %brif_next, label %loop_entry

brif_next:                                        ; preds = %allocator
  %calcOffset4 = add i32 %stack_addr, -4
  %new_807 = inttoptr i32 %calcOffset4 to i32*
  store i32 0, i32* %new_807, align 4
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit5, %brif_next
  %.pre-phi = phi i32* [ %new_874, %blk_exit5 ], [ %new_807, %brif_next ]
  %new_820 = load i32, i32* %.pre-phi, align 4
  ret i32 %new_820

loop_entry:                                       ; preds = %allocator, %brif_next10
  %phi_824 = phi i32 [ %new_789, %allocator ], [ %.pre, %brif_next10 ]
  %new_831 = add i32 %phi_824, 1
  store i32 %new_831, i32* %new_785, align 4
  %new_837 = inttoptr i32 %phi_824 to i8*
  %new_841 = load i8, i8* %new_837, align 1
  %.not16 = icmp eq i8 %new_841, 0
  br i1 %.not16, label %blk_exit5, label %brif_next10

blk_exit5:                                        ; preds = %loop_entry
  %calcOffset13 = add i32 %stack_addr, -12
  %new_859 = inttoptr i32 %calcOffset13 to i32*
  %new_863 = load i32, i32* %new_859, align 4
  %calcOffset14 = add i32 %stack_addr, -4
  %new_874 = inttoptr i32 %calcOffset14 to i32*
  store i32 %new_863, i32* %new_874, align 4
  br label %blk_exit

brif_next10:                                      ; preds = %loop_entry
  %calcOffset11 = add i32 %stack_addr, -12
  %new_887 = inttoptr i32 %calcOffset11 to i32*
  %new_891 = load i32, i32* %new_887, align 4
  %new_898 = add i32 %new_891, 1
  store i32 %new_898, i32* %new_887, align 4
  %.pre = load i32, i32* %new_785, align 4
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @strcpy(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_923 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_923, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_936 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_936, align 4
  %calcOffset2 = add i32 %stack_addr, -4
  %new_949 = inttoptr i32 %calcOffset2 to i32*
  %new_953 = load i32, i32* %new_949, align 4
  %calcOffset3 = add i32 %stack_addr, -12
  %new_964 = inttoptr i32 %calcOffset3 to i32*
  store i32 %new_953, i32* %new_964, align 4
  br label %loop_entry

loop_entry:                                       ; preds = %loop_entry, %allocator
  %calcOffset4 = add i32 %stack_addr, -8
  %new_977 = inttoptr i32 %calcOffset4 to i32*
  %new_981 = load i32, i32* %new_977, align 4
  %new_988 = add i32 %new_981, 1
  store i32 %new_988, i32* %new_977, align 4
  %new_994 = inttoptr i32 %new_981 to i8*
  %new_998 = load i8, i8* %new_994, align 1
  %new_1002 = load i32, i32* %new_964, align 4
  %new_1009 = add i32 %new_1002, 1
  store i32 %new_1009, i32* %new_964, align 4
  %new_1013 = inttoptr i32 %new_1002 to i8*
  store i8 %new_998, i8* %new_1013, align 1
  %.not = icmp eq i8 %new_998, 0
  br i1 %.not, label %blk_exit, label %loop_entry

blk_exit:                                         ; preds = %loop_entry
  %new_1026 = load i32, i32* %new_949, align 4
  ret i32 %new_1026
}

; Function Attrs: null_pointer_is_valid
define i32 @strncpy(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %new_1041 = add i32 %stack_addr, -16
  %calcOffset = add i32 %stack_addr, -4
  %new_1052 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1052, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1065 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1065, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1078 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_1078, align 4
  %new_1084 = inttoptr i32 %new_1041 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next11, %allocator
  %storemerge = phi i32 [ 0, %allocator ], [ %new_1280, %brif_next11 ]
  store i32 %storemerge, i32* %new_1084, align 4
  %new_1094 = load i32, i32* %new_1078, align 4
  %.not = icmp ult i32 %storemerge, %new_1094
  br i1 %.not, label %brif_next, label %blk_exit

brif_next:                                        ; preds = %loop_entry
  %calcOffset6 = add i32 %stack_addr, -8
  %new_1109 = inttoptr i32 %calcOffset6 to i32*
  %new_1113 = load i32, i32* %new_1109, align 4
  %new_1117 = add i32 %new_1113, %storemerge
  %new_1121 = inttoptr i32 %new_1117 to i8*
  %new_1125 = load i8, i8* %new_1121, align 1
  %new_1132 = icmp ne i8 %new_1125, 0
  %new_1136 = zext i1 %new_1132 to i32
  br label %blk_exit

blk_exit:                                         ; preds = %brif_next, %loop_entry
  %_local_15.0 = phi i32 [ %new_1136, %brif_next ], [ 0, %loop_entry ]
  %brif_val10.not.not = icmp eq i32 %_local_15.0, 0
  br i1 %brif_val10.not.not, label %loop_entry21, label %brif_next11

loop_entry21:                                     ; preds = %blk_exit, %brif_next25
  %phi_1151 = phi i32 [ %new_1094, %blk_exit ], [ %.pre33, %brif_next25 ]
  %phi_1155 = phi i32 [ %storemerge, %blk_exit ], [ %new_1198, %brif_next25 ]
  %.not32 = icmp ult i32 %phi_1155, %phi_1151
  br i1 %.not32, label %brif_next25, label %blk_exit20

brif_next25:                                      ; preds = %loop_entry21
  %calcOffset26 = add i32 %stack_addr, -4
  %new_1170 = inttoptr i32 %calcOffset26 to i32*
  %new_1174 = load i32, i32* %new_1170, align 4
  %new_1178 = add i32 %new_1174, %phi_1155
  %new_1182 = inttoptr i32 %new_1178 to i8*
  store i8 0, i8* %new_1182, align 1
  %new_1191 = load i32, i32* %new_1084, align 4
  %new_1198 = add i32 %new_1191, 1
  store i32 %new_1198, i32* %new_1084, align 4
  %.pre33 = load i32, i32* %new_1078, align 4
  br label %loop_entry21

blk_exit20:                                       ; preds = %loop_entry21
  %calcOffset31 = add i32 %stack_addr, -4
  %new_1213 = inttoptr i32 %calcOffset31 to i32*
  %new_1217 = load i32, i32* %new_1213, align 4
  ret i32 %new_1217

brif_next11:                                      ; preds = %blk_exit
  %calcOffset12 = add i32 %stack_addr, -8
  %new_1228 = inttoptr i32 %calcOffset12 to i32*
  %new_1232 = load i32, i32* %new_1228, align 4
  %new_1236 = add i32 %new_1232, %storemerge
  %new_1240 = inttoptr i32 %new_1236 to i8*
  %new_1244 = load i8, i8* %new_1240, align 1
  %calcOffset15 = add i32 %stack_addr, -4
  %new_1255 = inttoptr i32 %calcOffset15 to i32*
  %new_1259 = load i32, i32* %new_1255, align 4
  %new_1263 = add i32 %new_1259, %storemerge
  %new_1267 = inttoptr i32 %new_1263 to i8*
  store i8 %new_1244, i8* %new_1267, align 1
  %new_1273 = load i32, i32* %new_1084, align 4
  %new_1280 = add i32 %new_1273, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @strcat(i32 %_arg_0, i32 %_arg_1) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1350 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1350, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1363 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1363, align 4
  %calcOffset2 = add i32 %stack_addr, -4
  %new_1376 = inttoptr i32 %calcOffset2 to i32*
  %new_1380 = load i32, i32* %new_1376, align 4
  %calcOffset3 = add i32 %stack_addr, -12
  %new_1391 = inttoptr i32 %calcOffset3 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ %new_1380, %allocator ], [ %new_1479, %brif_next ]
  store i32 %storemerge, i32* %new_1391, align 4
  %new_1401 = inttoptr i32 %storemerge to i8*
  %new_1405 = load i8, i8* %new_1401, align 1
  %.not = icmp eq i8 %new_1405, 0
  br i1 %.not, label %loop_entry9, label %brif_next

loop_entry9:                                      ; preds = %loop_entry9, %loop_entry
  %calcOffset10 = add i32 %stack_addr, -8
  %new_1423 = inttoptr i32 %calcOffset10 to i32*
  %new_1427 = load i32, i32* %new_1423, align 4
  %new_1434 = add i32 %new_1427, 1
  store i32 %new_1434, i32* %new_1423, align 4
  %new_1440 = inttoptr i32 %new_1427 to i8*
  %new_1444 = load i8, i8* %new_1440, align 1
  %new_1448 = load i32, i32* %new_1391, align 4
  %new_1455 = add i32 %new_1448, 1
  store i32 %new_1455, i32* %new_1391, align 4
  %new_1459 = inttoptr i32 %new_1448 to i8*
  store i8 %new_1444, i8* %new_1459, align 1
  %.not19 = icmp eq i8 %new_1444, 0
  br i1 %.not19, label %blk_exit8, label %loop_entry9

blk_exit8:                                        ; preds = %loop_entry9
  %new_1472 = load i32, i32* %new_1376, align 4
  ret i32 %new_1472

brif_next:                                        ; preds = %loop_entry
  %new_1479 = add i32 %storemerge, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @strncat(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %new_1494 = add i32 %stack_addr, -16
  %calcOffset = add i32 %stack_addr, -4
  %new_1505 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1505, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1518 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1518, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1531 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_1531, align 4
  %calcOffset3 = add i32 %stack_addr, -4
  %new_1544 = inttoptr i32 %calcOffset3 to i32*
  %new_1548 = load i32, i32* %new_1544, align 4
  %new_1552 = inttoptr i32 %new_1494 to i32*
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %storemerge = phi i32 [ %new_1548, %allocator ], [ %new_1686, %brif_next ]
  store i32 %storemerge, i32* %new_1552, align 4
  %new_1562 = inttoptr i32 %storemerge to i8*
  %new_1566 = load i8, i8* %new_1562, align 1
  %.not = icmp eq i8 %new_1566, 0
  br i1 %.not, label %loop_entry9, label %brif_next

loop_entry9:                                      ; preds = %blk_exit12, %loop_entry
  %new_1577 = load i32, i32* %new_1531, align 4
  %new_1584 = add i32 %new_1577, -1
  store i32 %new_1584, i32* %new_1531, align 4
  %new_1591 = icmp eq i32 %new_1577, 0
  br i1 %new_1591, label %blk_exit12, label %brif_next14

blk_exit12:                                       ; preds = %brif_next14, %loop_entry9
  %_local_24.0 = phi i32 [ 0, %loop_entry9 ], [ %new_1679, %brif_next14 ]
  %brif_val22.not.not = icmp eq i32 %_local_24.0, 0
  br i1 %brif_val22.not.not, label %blk_exit21, label %loop_entry9

blk_exit21:                                       ; preds = %blk_exit12
  %new_1606 = load i32, i32* %new_1552, align 4
  %new_1610 = inttoptr i32 %new_1606 to i8*
  store i8 0, i8* %new_1610, align 1
  %new_1619 = load i32, i32* %new_1544, align 4
  ret i32 %new_1619

brif_next14:                                      ; preds = %loop_entry9
  %calcOffset15 = add i32 %stack_addr, -8
  %new_1630 = inttoptr i32 %calcOffset15 to i32*
  %new_1634 = load i32, i32* %new_1630, align 4
  %new_1641 = add i32 %new_1634, 1
  store i32 %new_1641, i32* %new_1630, align 4
  %new_1647 = inttoptr i32 %new_1634 to i8*
  %new_1651 = load i8, i8* %new_1647, align 1
  %new_1655 = load i32, i32* %new_1552, align 4
  %new_1662 = add i32 %new_1655, 1
  store i32 %new_1662, i32* %new_1552, align 4
  %new_1666 = inttoptr i32 %new_1655 to i8*
  store i8 %new_1651, i8* %new_1666, align 1
  %new_1675 = icmp ne i8 %new_1651, 0
  %new_1679 = zext i1 %new_1675 to i32
  br label %blk_exit12

brif_next:                                        ; preds = %loop_entry
  %new_1686 = add i32 %storemerge, 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @memset(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %new_1704 = add i32 %stack_addr, -16
  %calcOffset = add i32 %stack_addr, -4
  %new_1715 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1715, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1728 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1728, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1741 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_1741, align 4
  %calcOffset3 = add i32 %stack_addr, -4
  %new_1754 = inttoptr i32 %calcOffset3 to i32*
  %new_1758 = load i32, i32* %new_1754, align 4
  %new_1762 = inttoptr i32 %new_1704 to i32*
  store i32 %new_1758, i32* %new_1762, align 4
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %new_1768 = load i32, i32* %new_1741, align 4
  %new_1775 = add i32 %new_1768, -1
  store i32 %new_1775, i32* %new_1741, align 4
  %new_1782 = icmp eq i32 %new_1768, 0
  br i1 %new_1782, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  %new_1786 = load i32, i32* %new_1754, align 4
  ret i32 %new_1786

brif_next:                                        ; preds = %loop_entry
  %calcOffset7 = add i32 %stack_addr, -8
  %new_1797 = inttoptr i32 %calcOffset7 to i32*
  %new_1801 = load i32, i32* %new_1797, align 4
  %new_1805 = load i32, i32* %new_1762, align 4
  %new_1812 = add i32 %new_1805, 1
  store i32 %new_1812, i32* %new_1762, align 4
  %new_1816 = inttoptr i32 %new_1805 to i8*
  %new_1820 = trunc i32 %new_1801 to i8
  store i8 %new_1820, i8* %new_1816, align 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define i32 @memcpy(i32 %_arg_0, i32 %_arg_1, i32 %_arg_2) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1841 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1841, align 4
  %calcOffset1 = add i32 %stack_addr, -8
  %new_1854 = inttoptr i32 %calcOffset1 to i32*
  store i32 %_arg_1, i32* %new_1854, align 4
  %calcOffset2 = add i32 %stack_addr, -12
  %new_1867 = inttoptr i32 %calcOffset2 to i32*
  store i32 %_arg_2, i32* %new_1867, align 4
  %calcOffset3 = add i32 %stack_addr, -4
  %new_1880 = inttoptr i32 %calcOffset3 to i32*
  %calcOffset4 = add i32 %stack_addr, -16
  %new_1891 = inttoptr i32 %calcOffset4 to i32*
  %calcOffset6 = add i32 %stack_addr, -20
  %new_1902 = inttoptr i32 %calcOffset6 to i32*
  %new_1906 = ptrtoint [0 x i8]* %stack to i32
  %new_1913 = add i32 %new_1906, -8
  %new_1917 = inttoptr i32 %new_1913 to i8*
  %new_1921 = ptrtoint [0 x i8]* %stack to i32
  %new_1928 = add i32 %new_1921, -20
  %new_1932 = inttoptr i32 %new_1928 to i8*
  call void @llvm.memcpy.p0i8.p0i8.i64(i8* %new_1932, i8* %new_1917, i64 8, i1 true)
  br label %loop_entry

loop_entry:                                       ; preds = %brif_next, %allocator
  %new_1957 = load i32, i32* %new_1867, align 4
  %new_1964 = add i32 %new_1957, -1
  store i32 %new_1964, i32* %new_1867, align 4
  %new_1971 = icmp eq i32 %new_1957, 0
  br i1 %new_1971, label %blk_exit, label %brif_next

blk_exit:                                         ; preds = %loop_entry
  %new_1975 = load i32, i32* %new_1880, align 4
  ret i32 %new_1975

brif_next:                                        ; preds = %loop_entry
  %new_1979 = load i32, i32* %new_1902, align 4
  %new_1986 = add i32 %new_1979, 1
  store i32 %new_1986, i32* %new_1902, align 4
  %new_1992 = inttoptr i32 %new_1979 to i8*
  %new_1996 = load i8, i8* %new_1992, align 1
  %new_2000 = load i32, i32* %new_1891, align 4
  %new_2007 = add i32 %new_2000, 1
  store i32 %new_2007, i32* %new_1891, align 4
  %new_2013 = inttoptr i32 %new_2000 to i8*
  store i8 %new_1996, i8* %new_2013, align 1
  br label %loop_entry
}

; Function Attrs: null_pointer_is_valid
define void @printLine(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2034 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_2034, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define void @printIntLine(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2055 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_2055, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define void @printHexCharLine(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -1
  %new_2076 = inttoptr i32 %calcOffset to i8*
  %new_2080 = trunc i32 %_arg_0 to i8
  store i8 %new_2080, i8* %new_2076, align 1
  ret void
}

; Function Attrs: null_pointer_is_valid
define void @printFloatLine(float %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2101 = inttoptr i32 %calcOffset to float*
  store float %_arg_0, float* %new_2101, align 4
  ret void
}

; Function Attrs: null_pointer_is_valid
define i32 @time(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1326 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1326, align 4
  ret i32 123456789
}

; Function Attrs: null_pointer_is_valid
define void @srand(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_1305 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_1305, align 4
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
define void @CWE369_Divide_by_Zero__int_fgets_divide_42_bad() #0 {
allocator:
  %stack = alloca [16 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [16 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2134 = inttoptr i32 %calcOffset to i32*
  store i32 -1, i32* %new_2134, align 4
  %new_2146 = call i32 @badSource(i32 -1)
  %calcOffset2 = add i32 %stack_addr, -4
  %new_2157 = inttoptr i32 %calcOffset2 to i32*
  store i32 %new_2146, i32* %new_2157, align 4
  %new_2163 = sdiv i32 100, %new_2146
  call void @printIntLine(i32 %new_2163)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal i32 @badSource(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [32 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [32 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2185 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_2185, align 4
  %new_2191 = ptrtoint [32 x i8]* %stack to i32
  %new_2198 = add i32 %new_2191, -24
  %new_2202 = inttoptr i32 %new_2198 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2202, i8 0, i64 14, i1 true)
  %new_2233 = add i32 %stack_addr, -24
  %new_2243 = load i32, i32* inttoptr (i32 1092 to i32*), align 4
  %new_2250 = call i32 @fgets(i32 %new_2233, i32 14, i32 %new_2243)
  %.not = icmp eq i32 %new_2250, 0
  br i1 %.not, label %blk_exit4, label %brif_next

blk_exit4:                                        ; preds = %allocator
  call void @printLine(i32 1074)
  %.pre = add i32 %stack_addr, -4
  %.pre7 = inttoptr i32 %.pre to i32*
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit4, %brif_next
  %.pre-phi = phi i32* [ %.pre7, %blk_exit4 ], [ %new_2294, %brif_next ]
  %new_2279 = load i32, i32* %.pre-phi, align 4
  ret i32 %new_2279

brif_next:                                        ; preds = %allocator
  %new_2283 = call i32 @atoi(i32 %new_2233)
  %calcOffset5 = add i32 %stack_addr, -4
  %new_2294 = inttoptr i32 %calcOffset5 to i32*
  store i32 %new_2283, i32* %new_2294, align 4
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define void @CWE369_Divide_by_Zero__int_fgets_divide_42_good() #0 {
allocator:
  call void @goodB2G()
  call void @goodG2B()
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal void @goodB2G() #0 {
allocator:
  %stack = alloca [16 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [16 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2315 = inttoptr i32 %calcOffset to i32*
  store i32 -1, i32* %new_2315, align 4
  %new_2327 = call i32 @goodB2GSource(i32 -1)
  %calcOffset2 = add i32 %stack_addr, -4
  %new_2338 = inttoptr i32 %calcOffset2 to i32*
  store i32 %new_2327, i32* %new_2338, align 4
  %new_2347 = icmp eq i32 %new_2327, 0
  br i1 %new_2347, label %blk_exit4, label %brif_next

blk_exit4:                                        ; preds = %allocator
  call void @printLine(i32 1036)
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit4, %brif_next
  ret void

brif_next:                                        ; preds = %allocator
  %new_2354 = sdiv i32 100, %new_2327
  call void @printIntLine(i32 %new_2354)
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal void @goodG2B() #0 {
allocator:
  %stack = alloca [16 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [16 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2376 = inttoptr i32 %calcOffset to i32*
  store i32 -1, i32* %new_2376, align 4
  %new_2388 = call i32 @goodG2BSource(i32 -1)
  %calcOffset2 = add i32 %stack_addr, -4
  %new_2399 = inttoptr i32 %calcOffset2 to i32*
  store i32 %new_2388, i32* %new_2399, align 4
  %new_2405 = sdiv i32 100, %new_2388
  call void @printIntLine(i32 %new_2405)
  ret void
}

; Function Attrs: null_pointer_is_valid
define internal i32 @goodB2GSource(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [32 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [32 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2427 = inttoptr i32 %calcOffset to i32*
  store i32 %_arg_0, i32* %new_2427, align 4
  %new_2433 = ptrtoint [32 x i8]* %stack to i32
  %new_2440 = add i32 %new_2433, -24
  %new_2444 = inttoptr i32 %new_2440 to i8*
  call void @llvm.memset.p0i8.i64(i8* %new_2444, i8 0, i64 14, i1 true)
  %new_2475 = add i32 %stack_addr, -24
  %new_2479 = load i32, i32* inttoptr (i32 1092 to i32*), align 4
  %new_2486 = call i32 @fgets(i32 %new_2475, i32 14, i32 %new_2479)
  %.not = icmp eq i32 %new_2486, 0
  br i1 %.not, label %blk_exit4, label %brif_next

blk_exit4:                                        ; preds = %allocator
  call void @printLine(i32 1074)
  %.pre = add i32 %stack_addr, -4
  %.pre7 = inttoptr i32 %.pre to i32*
  br label %blk_exit

blk_exit:                                         ; preds = %blk_exit4, %brif_next
  %.pre-phi = phi i32* [ %.pre7, %blk_exit4 ], [ %new_2530, %brif_next ]
  %new_2515 = load i32, i32* %.pre-phi, align 4
  ret i32 %new_2515

brif_next:                                        ; preds = %allocator
  %new_2519 = call i32 @atoi(i32 %new_2475)
  %calcOffset5 = add i32 %stack_addr, -4
  %new_2530 = inttoptr i32 %calcOffset5 to i32*
  store i32 %new_2519, i32* %new_2530, align 4
  br label %blk_exit
}

; Function Attrs: null_pointer_is_valid
define internal i32 @goodG2BSource(i32 %_arg_0) #0 {
allocator:
  %stack = alloca [0 x i8], align 1, !notdec.stack_direction !1
  %stack_addr = ptrtoint [0 x i8]* %stack to i32
  %calcOffset = add i32 %stack_addr, -4
  %new_2551 = inttoptr i32 %calcOffset to i32*
  store i32 7, i32* %new_2551, align 4
  %calcOffset2 = add i32 %stack_addr, -4
  %new_2567 = inttoptr i32 %calcOffset2 to i32*
  %new_2571 = load i32, i32* %new_2567, align 4
  ret i32 %new_2571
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
