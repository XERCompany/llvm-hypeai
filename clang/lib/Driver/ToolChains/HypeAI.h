//===--- HypeAI.h - HypeAI OS Tool and ToolChain -----------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_CLANG_LIB_DRIVER_TOOLCHAINS_HYPEAI_H
#define LLVM_CLANG_LIB_DRIVER_TOOLCHAINS_HYPEAI_H

#include "Gnu.h"
#include "clang/Driver/ToolChain.h"

namespace clang {
namespace driver {
namespace toolchains {

/// HypeAI OS toolchain: proprietary kernel, freestanding userland.
/// Programs are `.hxer` flat binaries running in ring3, built without any
/// host libc: compilation is freestanding and linking is static against
/// libc-hypeai / hcpp runtime when available.
class LLVM_LIBRARY_VISIBILITY HypeAI : public Generic_ELF {
public:
  HypeAI(const Driver &D, const llvm::Triple &Triple,
         const llvm::opt::ArgList &Args);
  ~HypeAI() override = default;

  bool HasNativeLLVMSupport() const override { return true; }
  bool isCrossCompiling() const override { return true; }
  bool isPICDefault() const override { return false; }
  bool isPIEDefault(const llvm::opt::ArgList &Args) const override {
    return false;
  }
  bool isPICDefaultForced() const override { return false; }
  bool SupportsProfiling() const override { return false; }

  StringRef getOSLibName() const override { return "hypeai"; }

  UnwindTableLevel
  getDefaultUnwindTableLevel(const llvm::opt::ArgList &Args) const override {
    return UnwindTableLevel::None;
  }

  RuntimeLibType GetDefaultRuntimeLibType() const override {
    return RuntimeLibType::CompilerRT;
  }

  UnwindLibType GetUnwindLibType(const llvm::opt::ArgList &Args) const override {
    return UnwindLibType::None;
  }

  void
  AddClangSystemIncludeArgs(const llvm::opt::ArgList &DriverArgs,
                            llvm::opt::ArgStringList &CC1Args) const override;
  void
  addClangTargetOptions(const llvm::opt::ArgList &DriverArgs,
                        llvm::opt::ArgStringList &CC1Args, BoundArch BA,
                        Action::OffloadKind DeviceOffloadKind) const override;

  SanitizerMask
  getSupportedSanitizers(BoundArch BA,
                         Action::OffloadKind DeviceOffloadKind) const override;

  std::string computeSysRoot() const override;

protected:
  Tool *buildAssembler() const override;
  Tool *buildLinker() const override;
};

} // end namespace toolchains
} // end namespace driver
} // end namespace clang

#endif // LLVM_CLANG_LIB_DRIVER_TOOLCHAINS_HYPEAI_H
