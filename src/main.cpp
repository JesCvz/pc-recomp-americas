#include <iostream>

#include "recomp/null_renderer.hpp"
#include "recomp/runtime.hpp"

int main() {
    recomp::NullRenderer renderer;
    recomp::Runtime runtime{renderer};

    std::cout << "pc-recomp scaffold\n"
              << "renderer: " << renderer.name() << " (no graphics output)\n"
              << "recompiled module: not integrated\n";

    runtime.run_frame();
    return 0;
}
