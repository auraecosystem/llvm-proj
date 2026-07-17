# Check that empty test_sub_dirs produces clean test names without double slashes.

# RUN: not %{lit} -v --no-gtest-sharding %{inputs}/googletest-empty-subdir > %t.out
# RUN: FileCheck < %t.out %s

# CHECK: FAIL: googletest-empty-subdir :: device-test.py
# CHECK: *** TEST 'googletest-empty-subdir :: device-test.py' FAILED ***

# CHECK: Failed Tests (1):
# CHECK-NEXT:   googletest-empty-subdir :: FirstTest/subTestB

# Verify no double slashes or leading slashes appear in test names
# CHECK-NOT: :: /FirstTest
# CHECK-NOT: :: device-test//FirstTest
# CHECK-NOT: :: //device-test
