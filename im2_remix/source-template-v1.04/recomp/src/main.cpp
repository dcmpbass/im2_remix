// v1.01 — Title entry point with bounded shutdown.
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 dcmpbass
#include <rex/app/title_app.h>

#include "generated/default/im2_init.h"
#include "shutdown_guard.h"

namespace {

class IronManApp final : public rex::app::TitleApp {
 public:
  IronManApp() : TitleApp("im2", kPPCImageConfig) {}
  ~IronManApp() override { remix::DisarmShutdownGuard(); }

 protected:
  rex::Result<void> OnInit() override {
    REX_TRY_VOID(TitleApp::OnInit());
    remix::InstallShutdownGuard();
    if (rex::app::IsShutdownRequested()) {
      remix::ArmShutdownDeadline();
    }
    return {};
  }

  void OnStop() override {
    remix::ArmShutdownDeadline();
    TitleApp::OnStop();
  }
};

}  // namespace

REX_TITLE_APP(IronManApp)
