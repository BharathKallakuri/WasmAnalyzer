; ModuleID = 'posix_demo.c'
source_filename = "posix_demo.c"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-redhat-linux-gnu"

@.str = private unnamed_addr constant [26 x i8] c"usage: posix_demo <file>\0A\00", align 1
@.str.1 = private unnamed_addr constant [13 x i8] c"open failed\0A\00", align 1

; Function Attrs: noinline nounwind optnone uwtable
define dso_local i32 @main(i32 noundef %0, ptr noundef %1) #0 {
  %3 = alloca i32, align 4
  %4 = alloca i32, align 4
  %5 = alloca ptr, align 8
  %6 = alloca ptr, align 8
  %7 = alloca i32, align 4
  %8 = alloca ptr, align 8
  %9 = alloca [256 x i8], align 16
  %10 = alloca i64, align 8
  store i32 0, ptr %3, align 4
  store i32 %0, ptr %4, align 4
  store ptr %1, ptr %5, align 8
  %11 = load i32, ptr %4, align 4
  %12 = icmp slt i32 %11, 2
  br i1 %12, label %13, label %16

13:                                               ; preds = %2
  store ptr @.str, ptr %6, align 8
  %14 = load ptr, ptr %6, align 8
  %15 = call i64 @write(i32 noundef 2, ptr noundef %14, i64 noundef 26)
  store i32 1, ptr %3, align 4
  br label %39

16:                                               ; preds = %2
  %17 = load ptr, ptr %5, align 8
  %18 = getelementptr inbounds ptr, ptr %17, i64 1
  %19 = load ptr, ptr %18, align 8
  %20 = call i32 (ptr, i32, ...) @open(ptr noundef %19, i32 noundef 0)
  store i32 %20, ptr %7, align 4
  %21 = load i32, ptr %7, align 4
  %22 = icmp slt i32 %21, 0
  br i1 %22, label %23, label %26

23:                                               ; preds = %16
  store ptr @.str.1, ptr %8, align 8
  %24 = load ptr, ptr %8, align 8
  %25 = call i64 @write(i32 noundef 2, ptr noundef %24, i64 noundef 12)
  store i32 1, ptr %3, align 4
  br label %39

26:                                               ; preds = %16
  %27 = load i32, ptr %7, align 4
  %28 = getelementptr inbounds [256 x i8], ptr %9, i64 0, i64 0
  %29 = call i64 @read(i32 noundef %27, ptr noundef %28, i64 noundef 256)
  store i64 %29, ptr %10, align 8
  %30 = load i32, ptr %7, align 4
  %31 = call i32 @close(i32 noundef %30)
  %32 = load i64, ptr %10, align 8
  %33 = icmp sle i64 %32, 0
  br i1 %33, label %34, label %35

34:                                               ; preds = %26
  store i32 0, ptr %3, align 4
  br label %39

35:                                               ; preds = %26
  %36 = getelementptr inbounds [256 x i8], ptr %9, i64 0, i64 0
  %37 = load i64, ptr %10, align 8
  %38 = call i64 @write(i32 noundef 1, ptr noundef %36, i64 noundef %37)
  store i32 0, ptr %3, align 4
  br label %39

39:                                               ; preds = %35, %34, %23, %13
  %40 = load i32, ptr %3, align 4
  ret i32 %40
}

declare dso_local i64 @write(i32 noundef, ptr noundef, i64 noundef) #1

declare dso_local i32 @open(ptr noundef, i32 noundef, ...) #1

declare dso_local i64 @read(i32 noundef, ptr noundef, i64 noundef) #1

declare dso_local i32 @close(i32 noundef) #1

attributes #0 = { noinline nounwind optnone uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }

!llvm.module.flags = !{!0, !1, !2}
!llvm.ident = !{!3}

!0 = !{i32 1, !"wchar_size", i32 4}
!1 = !{i32 7, !"uwtable", i32 2}
!2 = !{i32 7, !"frame-pointer", i32 2}
!3 = !{!"clang version 22.1.8 (Fedora 22.1.8-4.fc44)"}
