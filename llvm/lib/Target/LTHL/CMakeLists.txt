add_llvm_component_group(LTHL)

set(LLVM_TARGET_DEFINITIONS LTHL.td)

# TableGen generation.
llvm_tablegen(LTHLGenAsmWriter.inc -gen-asm-writer)
llvm_tablegen(LTHLGenAsmMatcher.inc -gen-asm-matcher)
llvm_tablegen(LTHLGenRegisterInfo.inc -gen-register-info)
llvm_tablegen(LTHLGenInstrInfo.inc -gen-instr-info)
llvm_tablegen(LTHLGenSubtargetInfo.inc -gen-subtarget)
llvm_tablegen(LTHLGenCallingConv.inc -gen-callingconv)
llvm_tablegen(LTHLGenDAGISel.inc -gen-dag-isel)
llvm_tablegen(LTHLGenMCCodeEmitter.inc -gen-emitter)
llvm_tablegen(LTHLGenDisassemblerTables.inc -gen-disassembler)

add_public_tablegen_target(LTHLCommonTableGen)

add_llvm_target(LTHLCodeGen
  LTHL.h
  LTHLAsmPrinter.cpp
  LTHLFrameLowering.cpp
  LTHLInstrInfo.cpp
  LTHLISelDAGToDAG.cpp
  LTHLMCInstLower.cpp
  LTHLRegisterInfo.cpp
  LTHLSelectionDAGInfo.cpp
  LTHLSubtarget.cpp
  LTHLISelLowering.cpp
  LTHLTargetMachine.cpp

  LINK_COMPONENTS
  AsmPrinter
  Core
  CodeGen
  MC
  LTHLDesc
  LTHLInfo
  Support
  Target

  ADD_TO_COMPONENT
  LTHL
  )

add_subdirectory(TargetInfo)
add_subdirectory(MCTargetDesc)
add_subdirectory(AsmParser)
add_subdirectory(Disassembler)
