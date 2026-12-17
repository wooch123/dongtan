#pragma once
#include "draw.hpp"

namespace village {
struct TickSample {
    FrameClock::time_point update,audio;
    FrameMarks render;
};
struct PlayMode {
    bool paused,map,fullscreen,show,traffic,sound;
};

// One local file per session. All D3D access stays on the render thread.
class PerformanceLog {
    struct Impl;
    std::unique_ptr<Impl> log;
public:
    PerformanceLog();
    ~PerformanceLog();
    bool open(const char* mode) noexcept;
    void device(Renderer&);
    double recentGpuMs()const;
    void event(const char* message);
    void bookmark(const Player&);
    void beginCase(const char* name);
    void minimized();
    void showFolder(HWND);
    TickSample* begin(PlayMode,const Player&);
    void end(const Player&);
    void finish(bool failed=false,HWND reveal=nullptr);
};
}
