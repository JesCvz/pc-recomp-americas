#pragma once

#include "recomp/renderer.hpp"

namespace recomp {

class NullRenderer final : public Renderer {
public:
    [[nodiscard]] std::string_view name() const noexcept override;
    void render_frame(FrameInfo frame) override;
};

} // namespace recomp
