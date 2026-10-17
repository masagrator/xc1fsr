#include "lib.hpp"
#include "fsr.hpp"
#include "menu.hpp"
#include "boot.hpp"
#include "nnlibc.hpp"
#include "nn/fs.hpp"
#include "game.hpp"

namespace nn::fs { void SetResultHandledByApplication(bool handled); }

extern "C" void exl_main(void* x0, void* x1) {
    exl::hook::Initialize();
    if (!game::BuildMatches()) return;   // Reference 25.5
    nnlibc::Init();   // Reference 25.1
    nn::fs::SetResultHandledByApplication(true);   // Reference 25.2
    boot::Install();   // Reference 25.3
    fsr::Init();
    menu::Init();
}

extern "C" NORETURN void exl_exception_entry() {
#ifdef XC1FSR_DEBUG
    EXL_ABORT("Default exception handler called!");
#else
    exl::diag::AbortSilent();   // Reference 25.4
#endif
}
