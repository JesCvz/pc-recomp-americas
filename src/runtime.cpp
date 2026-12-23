#include "recomp/runtime.hpp"

namespace recomp {

Runtime::Runtime(Renderer& renderer) noexcept
    : renderer_{renderer} {
}

void Runtime::run_frame() {
    renderer_.render_frame(FrameInfo{next_frame_index_});
    ++next_frame_index_;
}

std::uint64_t Runtime::next_frame_index() const noexcept {
    return next_frame_index_;
}

} // namespace recomp
