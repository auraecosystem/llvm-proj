// Only the "lib" pragma comment type is implemented on Linux, the rest are
// Windows-only.  Therefore, this file always targets linux.
// RUN: %check_clang_tidy %s portability-avoid-pragma-comment %t -- -- -target x86_64-unknown-linux-gnu

#pragma comment(lib, "some_lib")
// CHECK-MESSAGES: :[[@LINE-1]]:9: warning: avoid 'pragma comment' directive; use the build system to link libraries [portability-avoid-pragma-comment]

_Pragma("comment(lib, \"some_lib\")")
// CHECK-MESSAGES: :[[@LINE-1]]:1: warning: avoid 'pragma comment' directive; use the build system to link libraries [portability-avoid-pragma-comment]

// Only the "lib" pragma comment type is implemented on Linux, the rest are
// Windows-only and should be caught by "-Wunknown-pragmas" or
// "-Wignored-pragmas" on Linux.  They won't show up in the Linux AST, so
// portability-avoid-pragma-comment won't detect the below instances.
#pragma comment(linker, "some_linker_flag")
#pragma comment(compiler)
#pragma comment(user, "Some string")

_Pragma("comment(linker, \"some_linker_flag\")")
_Pragma("comment(compiler)")
_Pragma("comment(user, \"Some string\")")
