// RUN: %clang_cc1 -triple x86_64-windows-gnu -emit-llvm -o - %s \
// RUN: | FileCheck %s --check-prefix=CHECK-GNU

// RUN: %clang_cc1 -triple x86_64-linux-gnu -emit-llvm -o - %s \
// RUN: | FileCheck %s --check-prefix=CHECK-LINUX

// Test that RequiredByABI alignment works on Itanium ABI (windows-gnu) targets.

typedef float v4f32 __attribute__((vector_size(16)));
typedef float v8f32 __attribute__((vector_size(32)));

// Without pragma pack, vectors should have natural alignment on all platforms.

struct VectorStruct {
  v4f32 v;
};

// CHECK-GNU-LABEL: define {{.*}} @{{.*}}test_vector_struct
// CHECK-GNU: %v = alloca %struct.VectorStruct, align 16
// CHECK-LINUX-LABEL: define {{.*}} @{{.*}}test_vector_struct
// CHECK-LINUX: %v = alloca %struct.VectorStruct, align 16
void test_vector_struct() {
  VectorStruct v;
  v.v = (v4f32){0.0f, 0.0f, 0.0f, 0.0f};
}

#pragma pack(push, 8)
struct PackedVectorStruct {
  v4f32 v;
};

struct PackedLargeVectorStruct {
  v8f32 v;
};
#pragma pack(pop)

// On windows-gnu and Linux, #pragma pack applies normally (no special
// preservation), so vectors in packed structs get reduced alignment.
// This differs from windows-msvc where we preserve vector alignment.

// CHECK-GNU-LABEL: define {{.*}} @{{.*}}test_packed_vector_struct
// CHECK-GNU: %v = alloca %struct.PackedVectorStruct, align 8
// CHECK-LINUX-LABEL: define {{.*}} @{{.*}}test_packed_vector_struct
// CHECK-LINUX: %v = alloca %struct.PackedVectorStruct, align 8
void test_packed_vector_struct() {
  PackedVectorStruct v;
  v.v = (v4f32){0.0f, 0.0f, 0.0f, 0.0f};
}

// CHECK-GNU-LABEL: define {{.*}} @{{.*}}test_packed_large_vector_struct
// CHECK-GNU: %v = alloca %struct.PackedLargeVectorStruct, align 8
// CHECK-LINUX-LABEL: define {{.*}} @{{.*}}test_packed_large_vector_struct
// CHECK-LINUX: %v = alloca %struct.PackedLargeVectorStruct, align 8
void test_packed_large_vector_struct() {
  PackedLargeVectorStruct v;
  v.v = (v8f32){0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
}
