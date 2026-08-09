// RUN: mlir-opt %s -test-split-for-op-at-point -split-input-file -verify-diagnostics | FileCheck %s

// Split [0, 10) at 9 into [0, 9) and [9, 10).
func.func @basic_split(%mem: memref<?xf32>) {
  %cst = arith.constant 0.0 : f32
  %c0 = arith.constant 0 : index
  %c10 = arith.constant 10 : index
  %c1 = arith.constant 1 : index
  scf.for %i = %c0 to %c10 step %c1 {
    memref.store %cst, %mem[%i] : memref<?xf32>
  } {test.split_at = 9 : index}
  return
}
// CHECK-LABEL: func @basic_split
//       CHECK: scf.for %{{.*}} = %c0 to %c9 step %c1
//  CHECK-NEXT: memref.store
//       CHECK: scf.for %{{.*}} = %c9 to %c10 step %c1
//  CHECK-NEXT: memref.store

// -----

// Chain loop-carried values across the split.
func.func @split_with_iter_args() -> i32 {
  %c0 = arith.constant 0 : index
  %c10 = arith.constant 10 : index
  %c1 = arith.constant 1 : index
  %c0_i32 = arith.constant 0 : i32
  %r = scf.for %i = %c0 to %c10 step %c1 iter_args(%arg = %c0_i32) -> i32 {
    %one = arith.constant 1 : i32
    %add = arith.addi %arg, %one : i32
    scf.yield %add : i32
  } {test.split_at = 9 : index}
  return %r : i32
}
// CHECK-LABEL: func @split_with_iter_args
//       CHECK: %[[FIRST:.*]] = scf.for %{{.*}} = %c0 to %c9 step %c1 iter_args(%{{.*}} = %c0_i32) -> (i32)
//       CHECK: %[[RESULT:.*]] = scf.for %{{.*}} = %c9 to %c10 step %c1 iter_args(%{{.*}} = %[[FIRST]]) -> (i32)
//       CHECK: return %[[RESULT]] : i32

// -----

// Invalid split point is rejected when bounds are constant.
func.func @invalid_split(%mem: memref<?xf32>) {
  %cst = arith.constant 0.0 : f32
  %c0 = arith.constant 0 : index
  %c10 = arith.constant 10 : index
  %c1 = arith.constant 1 : index
  // expected-error @+1 {{failed to split scf.for}}
  scf.for %i = %c0 to %c10 step %c1 {
    memref.store %cst, %mem[%i] : memref<?xf32>
  } {test.split_at = 10 : index}
  return
}
