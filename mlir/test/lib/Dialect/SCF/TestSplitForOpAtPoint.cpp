//===- TestSplitForOpAtPoint.cpp - Pass to test splitForOpAtPoint ---------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file implements a pass to test splitForOpAtPoint.
//
//===----------------------------------------------------------------------===//

#include "mlir/Dialect/Arith/IR/Arith.h"
#include "mlir/Dialect/Func/IR/FuncOps.h"
#include "mlir/Dialect/SCF/IR/SCF.h"
#include "mlir/Dialect/SCF/Utils/Utils.h"
#include "mlir/IR/Builders.h"
#include "mlir/Pass/Pass.h"

using namespace mlir;

namespace {

static constexpr StringLiteral kSplitAtAttr = "test.split_at";

struct TestSplitForOpAtPointPass
    : public PassWrapper<TestSplitForOpAtPointPass,
                         OperationPass<func::FuncOp>> {
  MLIR_DEFINE_EXPLICIT_INTERNAL_INLINE_TYPE_ID(TestSplitForOpAtPointPass)

  StringRef getArgument() const final { return "test-split-for-op-at-point"; }

  StringRef getDescription() const final { return "test splitForOpAtPoint"; }

  TestSplitForOpAtPointPass() = default;
  TestSplitForOpAtPointPass(const TestSplitForOpAtPointPass &) {}

  void getDependentDialects(DialectRegistry &registry) const override {
    registry.insert<arith::ArithDialect>();
  }

  void runOnOperation() override {
    func::FuncOp func = getOperation();
    SmallVector<scf::ForOp> loopsToSplit;
    func.walk([&](scf::ForOp forOp) {
      if (forOp->hasAttr(kSplitAtAttr))
        loopsToSplit.push_back(forOp);
    });

    for (scf::ForOp forOp : loopsToSplit) {
      auto splitAttr = forOp->getAttrOfType<IntegerAttr>(kSplitAtAttr);
      OpBuilder builder(forOp);
      Value splitPoint =
          arith::ConstantOp::create(builder, forOp.getLoc(), splitAttr);
      forOp->removeAttr(kSplitAtAttr);
      if (failed(splitForOpAtPoint(forOp, splitPoint))) {
        emitError(forOp.getLoc(), "failed to split scf.for");
        return signalPassFailure();
      }
    }
  }
};

} // namespace

namespace mlir {
namespace test {
void registerTestSplitForOpAtPointPass() {
  PassRegistration<TestSplitForOpAtPointPass>();
}
} // namespace test
} // namespace mlir
