#pragma once

#include <cstdint>

#include "recomp/renderer.hpp"

namespace recomp {

class Runtime {
public:
    explicit Runtime(Renderer& renderer) noexcept;

    void run_frame();

    [[nodiscard]] std::uint64_t next_frame_index() const noexcept;

private:
    Renderer& renderer_;
    std::uint64_t next_frame_index_ = 0;
};

} // namespace recomp
