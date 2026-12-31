//===-- LTHLMCExpr.cpp - LTHL MC Expression -----------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "LTHLMCExpr.h"

#include "llvm/MC/MCAsmInfo.h"
#include "llvm/MC/MCAssembler.h"
#include "llvm/MC/MCContext.h"
#include "llvm/MC/MCInstPrinter.h"
#include "llvm/MC/MCStreamer.h"
#include "llvm/MC/MCValue.h"
#include "llvm/Support/raw_ostream.h"

using namespace llvm;

//===----------------------------------------------------------------------===//
// Construction
//===----------------------------------------------------------------------===//

const LTHLMCExpr *
LTHLMCExpr::create(
    VariantKind Kind,
    const MCExpr *Expr,
    MCContext &Ctx)
{
  return new (Ctx) LTHLMCExpr(Kind, Expr);
}

//===----------------------------------------------------------------------===//
// Printing
//===----------------------------------------------------------------------===//

void
LTHLMCExpr::printImpl(
    raw_ostream &OS,
    const MCAsmInfo *MAI) const
{
  switch (Kind) {
  case VK_LTHL_HI:
    OS << "%hi(";
    break;

  case VK_LTHL_LO:
    OS << "%lo(";
    break;
  }
  MAI->printExpr(OS, *Expr);
  OS << ')';
}

//===----------------------------------------------------------------------===//
// Relocation evaluation
//===----------------------------------------------------------------------===//
bool
LTHLMCExpr::evaluateAsRelocatableImpl(
    MCValue &Res,
    const MCAssembler *Asm) const
{
    return Expr->evaluateAsRelocatable(Res, Asm);
}

//===----------------------------------------------------------------------===//
// Symbol visitation
//===----------------------------------------------------------------------===//

void
LTHLMCExpr::visitUsedExpr(
    MCStreamer &Streamer) const
{
  Streamer.visitUsedExpr(*Expr);
}

//===----------------------------------------------------------------------===//
// Associated fragment
//===----------------------------------------------------------------------===//

MCFragment *
LTHLMCExpr::findAssociatedFragment() const
{
  return Expr->findAssociatedFragment();
}
