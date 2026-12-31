//===-- LTHLFixupKinds.h - LTHL Specific Fixup Entries ---------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_LTHL_MCTARGETDESC_LTHLFIXUPKINDS_H
#define LLVM_LIB_TARGET_LTHL_MCTARGETDESC_LTHLFIXUPKINDS_H

#include "llvm/MC/MCFixup.h"

#undef LTHL

namespace llvm {
namespace LTHL {

// This table must stay in the same order as MCFixupKindInfo Infos[] in
// LTHLAsmBackend.cpp's getFixupKindInfo(). LTHLAsmBackend.cpp now
// exists and calls applyFixup on these (see its file comment); this
// header only defines the kind IDs themselves, used by both
// LTHLMCCodeEmitter.cpp (to tag the fixups it creates) and
// LTHLAsmBackend.cpp/LTHLELFObjectWriter.cpp (to resolve/relocate them).
enum Fixups {
  // A 16-bit signed, PC-relative fixup for J/JZ/JC/JV/JN's `rel`
  // operand (FormJRL, arch-base.md's SHORT-REL field). Per
  // arch-base.md, SHORT-REL is "relative to current address" -- by the
  // same convention arch-base.md establishes for ADDPC's r31 read (an
  // R-type instruction reading r31 gets *that instruction's own*
  // address, not yet incremented, per LTHLInstrInfo.td's ADDPC
  // comment), this is computed as (target - address of this J*
  // instruction itself), NOT PC+4. ASSUMPTION, not yet independently
  // confirmed against real hardware/an assembler-behavior spec for this
  // specific field -- flagged here for Cory to verify.
  fixup_lthl_pc16 = FirstTargetFixupKind,
  fixup_lthl_imm24,

  // Upper 16 bits of a 32-bit absolute address.
  // Used by LA_PSEUDO.
  fixup_lthl_hi16,

  // Lower 16 bits of a 32-bit absolute address.
  // Used by LA_PSEUDO.
  fixup_lthl_lo16,

  fixup_lthl_calltarget,

  // Marker
  LastTargetFixupKind,
  NumTargetFixupKinds = LastTargetFixupKind - FirstTargetFixupKind
};

} // namespace LTHL
} // namespace llvm

#endif // LLVM_LIB_TARGET_LTHL_MCTARGETDESC_LTHLFIXUPKINDS_H
