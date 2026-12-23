#include <cstdint>
#include <iostream>
#include <string_view>
#include <vector>

#include "recomp/null_renderer.hpp"
#include "recomp/runtime.hpp"

namespace {

class RecordingRenderer final : public recomp::Renderer {
public:
    [[nodiscard]] std::string_view name() const noexcept override {
        return "recording";
    }

    void render_frame(recomp::FrameInfo frame) override {
        frames.push_back(frame.index);
    }

    std::vector<std::uint64_t> frames;
};

bool expect(bool condition, std::string_view message) {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        return false;
    }
    return true;
}

} // namespace

int main() {
    bool passed = true;

    recomp::NullRenderer null_renderer;
    recomp::Runtime null_runtime{null_renderer};
    passed &= expect(null_renderer.name() == "null", "null renderer name");
    passed &= expect(null_runtime.next_frame_index() == 0, "initial frame index");
    null_runtime.run_frame();
    passed &= expect(null_runtime.next_frame_index() == 1, "frame index after one frame");

    RecordingRenderer recording_renderer;
    recomp::Runtime recording_runtime{recording_renderer};
    recording_runtime.run_frame();
    recording_runtime.run_frame();
    passed &= expect(recording_renderer.frames == std::vector<std::uint64_t>{0, 1},
                     "renderer receives sequential frame indices");

    if (!passed) {
        return 1;
    }

    std::cout << "All smoke tests passed\n";
    return 0;
}
