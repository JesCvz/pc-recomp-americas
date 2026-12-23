#pragma once

#include <cstdint>
#include <string_view>

namespace recomp {

struct FrameInfo {
    std::uint64_t index = 0;
};

class Renderer {
public:
    virtual ~Renderer() = default;

    [[nodiscard]] virtual std::string_view name() const noexcept = 0;
    virtual void render_frame(FrameInfo frame) = 0;
};

} // namespace recomp
