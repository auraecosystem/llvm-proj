// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -fclangir -emit-cir %s -o %t.cir
// RUN: FileCheck --check-prefix=CIR --input-file=%t.cir %s
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -fclangir -emit-llvm %s -o %t-cir.ll
// RUN: FileCheck --check-prefix=LLVM --input-file=%t-cir.ll %s

extern "C" {

// CIR-LABEL: @test_sync_val_compare_and_swap(
// CIR: cir.atomic.cmpxchg success(seq_cst) failure(seq_cst) syncscope(system) %{{[0-9]+}}, %{{[0-9]+}}, %{{[0-9]+}} : (!cir.ptr<!s32i>, !s32i, !s32i) -> (!s32i, !cir.bool)
// CIR: cir.return
int test_sync_val_compare_and_swap(int *p, int old, int newval) {
  return __sync_val_compare_and_swap(p, old, newval);
}

// CIR-LABEL: @test_sync_bool_compare_and_swap(
// CIR: cir.atomic.cmpxchg success(seq_cst) failure(seq_cst) syncscope(system) %{{[0-9]+}}, %{{[0-9]+}}, %{{[0-9]+}} : (!cir.ptr<!s32i>, !s32i, !s32i) -> (!s32i, !cir.bool)
// CIR: cir.return
int test_sync_bool_compare_and_swap(int *p, int old, int newval) {
  return __sync_bool_compare_and_swap(p, old, newval);
}

// CIR-LABEL: @test_sync_swap(
// CIR: cir.atomic.xchg seq_cst syncscope(system) %{{[0-9]+}}, %{{[0-9]+}} : (!cir.ptr<!s32i>, !s32i) -> !s32i
// CIR: cir.return
int test_sync_swap(int *p, int val) {
  return __sync_swap(p, val);
}

// CIR-LABEL: @test_sync_lock_test_and_set(
// CIR: cir.atomic.xchg acquire syncscope(system) %{{[0-9]+}}, %{{[0-9]+}} : (!cir.ptr<!s32i>, !s32i) -> !s32i
// CIR: cir.return
int test_sync_lock_test_and_set(int *p, int val) {
  return __sync_lock_test_and_set(p, val);
}

// CIR-LABEL: @test_sync_lock_release(
// CIR: cir.store {{.*}}atomic(release) {{.*}} : !s32i, !cir.ptr<!s32i>
// CIR: cir.return
void test_sync_lock_release(int *p) {
  __sync_lock_release(p);
}

}

// LLVM-LABEL: @test_sync_val_compare_and_swap(
// LLVM: cmpxchg ptr %{{[0-9]+}}, i32 %{{[0-9]+}}, i32 %{{[0-9]+}} seq_cst seq_cst, align 4

// LLVM-LABEL: @test_sync_bool_compare_and_swap(
// LLVM: cmpxchg ptr %{{[0-9]+}}, i32 %{{[0-9]+}}, i32 %{{[0-9]+}} seq_cst seq_cst, align 4

// LLVM-LABEL: @test_sync_swap(
// LLVM: atomicrmw xchg ptr %{{[0-9]+}}, i32 %{{[0-9]+}} seq_cst, align 4

// LLVM-LABEL: @test_sync_lock_test_and_set(
// LLVM: atomicrmw xchg ptr %{{[0-9]+}}, i32 %{{[0-9]+}} acquire, align 4

// LLVM-LABEL: @test_sync_lock_release(
// LLVM: store atomic i32 0, ptr %{{[0-9]+}} release, align 4
