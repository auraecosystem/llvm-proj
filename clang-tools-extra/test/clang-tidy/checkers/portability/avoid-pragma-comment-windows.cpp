// Only the "lib" pragma comment type is implemented on Linux, the rest are
// Windows-only.  Therefore, this file always targets windows-msvc.
// RUN: %check_clang_tidy %s portability-avoid-pragma-comment %t -- -- -target x86_64-pc-windows-msvc


#pragma comment(lib, "some_lib")
// CHECK-MESSAGES: :[[@LINE-1]]:9: warning: avoid 'pragma comment' directive; use the build system to link libraries [portability-avoid-pragma-comment]

_Pragma("comment(lib, \"some_lib\")")
// CHECK-MESSAGES: :[[@LINE-1]]:1: warning: avoid 'pragma comment' directive; use the build system to link libraries [portability-avoid-pragma-comment]


#pragma comment(linker, "some_linker_flag")
// CHECK-MESSAGES: :[[@LINE-1]]:9: warning: avoid 'pragma comment' directive; use the build system to set linker options [portability-avoid-pragma-comment]

#pragma comment(compiler)
// CHECK-MESSAGES: :[[@LINE-1]]:9: warning: avoid 'pragma comment' directive [portability-avoid-pragma-comment]

#pragma comment(user, "Some string")
// CHECK-MESSAGES: :[[@LINE-1]]:9: warning: avoid 'pragma comment' directive [portability-avoid-pragma-comment]

// __pragma() is a Microsoft-specific extension
__pragma(comment(lib, "some_lib"))
// CHECK-MESSAGES: :[[@LINE-1]]:10: warning: avoid 'pragma comment' directive; use the build system to link libraries [portability-avoid-pragma-comment]

__pragma(comment(linker, "some_linker_flag"))
// CHECK-MESSAGES: :[[@LINE-1]]:10: warning: avoid 'pragma comment' directive; use the build system to set linker options [portability-avoid-pragma-comment]

__pragma(comment(compiler))
// CHECK-MESSAGES: :[[@LINE-1]]:10: warning: avoid 'pragma comment' directive [portability-avoid-pragma-comment]

__pragma(comment(user, "Some string"))
// CHECK-MESSAGES: :[[@LINE-1]]:10: warning: avoid 'pragma comment' directive [portability-avoid-pragma-comment]

_Pragma("comment(linker, \"some_linker_flag\")")
// CHECK-MESSAGES: :[[@LINE-1]]:1: warning: avoid 'pragma comment' directive; use the build system to set linker options [portability-avoid-pragma-comment]

_Pragma("comment(compiler)")
// CHECK-MESSAGES: :[[@LINE-1]]:1: warning: avoid 'pragma comment' directive [portability-avoid-pragma-comment]

_Pragma("comment(user, \"Some string\")")
// CHECK-MESSAGES: :[[@LINE-1]]:1: warning: avoid 'pragma comment' directive [portability-avoid-pragma-comment]