#include "recomp/null_renderer.hpp"

namespace recomp {

std::string_view NullRenderer::name() const noexcept {
    return "null";
}

void NullRenderer::render_frame(FrameInfo) {
    // Intentionally no-op: no graphics backend is implemented.
}

} // namespace recomp
