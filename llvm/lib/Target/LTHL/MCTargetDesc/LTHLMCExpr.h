//===-- LTHLMCExpr.h - LTHL MC Expression ----------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_LTHL_MCTARGETDESC_LTHLMCEXPR_H
#define LLVM_LIB_TARGET_LTHL_MCTARGETDESC_LTHLMCEXPR_H

#include "llvm/MC/MCExpr.h"

namespace llvm {

class MCAssembler;
class MCContext;
class MCStreamer;
class MCFragment;
class MCAsmLayout;
class MCFixup;

class LTHLMCExpr final : public MCTargetExpr {
public:
  enum VariantKind {
    VK_LTHL_HI,
    VK_LTHL_LO
  };

private:
  VariantKind Kind;
  const MCExpr *Expr;

  explicit LTHLMCExpr(
      VariantKind Kind,
      const MCExpr *Expr)
      : Kind(Kind), Expr(Expr) {}

public:
  static const LTHLMCExpr *create(
      VariantKind Kind,
      const MCExpr *Expr,
      MCContext &Ctx);

  VariantKind getVariantKind() const {
    return Kind;
  }

  const MCExpr *getSubExpr() const {
    return Expr;
  }

  void printImpl(
      raw_ostream &OS,
      const MCAsmInfo *MAI) const override;

  bool evaluateAsRelocatableImpl(
                                 MCValue &Res,
                                 const MCAssembler *Asm) const override;

  void visitUsedExpr(
      MCStreamer &Streamer) const override;

  MCFragment *findAssociatedFragment() const override;

  static bool classof(const MCExpr *E) {
    return E->getKind() == MCExpr::Target;
  }
};

} // namespace llvm

#endif
