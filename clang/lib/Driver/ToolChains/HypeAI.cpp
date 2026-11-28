//===--- HypeAI.cpp - HypeAI OS Tool and ToolChain ---------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "HypeAI.h"
#include "clang/Driver/CommonArgs.h"
#include "clang/Driver/Driver.h"
#include "clang/Driver/DriverDiagnostic.h"
#include "clang/Options/Options.h"
#include "llvm/Option/ArgList.h"
#include "llvm/Support/FileSystem.h"
#include "llvm/Support/Path.h"

using clang::driver::toolchains::HypeAI;
using namespace clang::driver;
using namespace clang::driver::tools;
using namespace clang;
using namespace llvm::opt;

HypeAI::HypeAI(const Driver &D, const llvm::Triple &Triple,
               const ArgList &Args)
    : Generic_ELF(D, Triple, Args) {
  if (!D.SysRoot.empty()) {
    SmallString<128> Dir(D.SysRoot);
    llvm::sys::path::append(Dir, "lib");
    getFilePaths().push_back(std::string(Dir));
  }
}

void HypeAI::AddClangSystemIncludeArgs(const ArgList &DriverArgs,
                                       ArgStringList &CC1Args) const {
  const Driver &D = getDriver();

  if (DriverArgs.hasArg(options::OPT_nostdinc))
    return;

  if (!DriverArgs.hasArg(options::OPT_nostdlibinc) &&
      !DriverArgs.hasArg(options::OPT_nostdincxx) &&
      !DriverArgs.hasArg(options::OPT_nobuiltininc)) {
    SmallString<128> Dir(D.ResourceDir);
    llvm::sys::path::append(Dir, "include");
    addSystemInclude(DriverArgs, CC1Args, Dir.str());
  }

  if (!D.SysRoot.empty()) {
    SmallString<128> Dir(D.SysRoot);
    llvm::sys::path::append(Dir, "include");
    addSystemInclude(DriverArgs, CC1Args, Dir.str());
  }
}

void HypeAI::addClangTargetOptions(const ArgList &DriverArgs,
                                   ArgStringList &CC1Args, BoundArch BA,
                                   Action::OffloadKind DeviceOffloadKind) const {
  // HypeAI userland is freestanding ring3 code using the proprietary
  // channel ABI (int 0xF0) instead of system calls: disable red zone
  // is not required (ring3), but exceptions/sjlj are off by default
  // since there is no unwinder.
  CC1Args.push_back("-fno-use-cxa-atexit");
}

SanitizerMask HypeAI::getSupportedSanitizers(
    BoundArch BA, Action::OffloadKind DeviceOffloadKind) const {
  SanitizerMask Res = ToolChain::getSupportedSanitizers(BA, DeviceOffloadKind);
  Res |= SanitizerKind::SafeStack;
  return Res;
}

std::string HypeAI::computeSysRoot() const {
  if (!getDriver().SysRoot.empty())
    return getDriver().SysRoot;
  return std::string();
}

Tool *HypeAI::buildAssembler() const {
  return new tools::gnutools::Assembler(*this);
}

Tool *HypeAI::buildLinker() const {
  return new tools::gnutools::Linker(*this);
}
