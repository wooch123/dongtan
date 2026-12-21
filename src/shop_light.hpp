#pragma once

namespace village {
// Shop material only. The low seven bits are the panorama index.
// Keep this in sync with the room decoder in assets/scene.hlsl.
inline constexpr unsigned shopDaylightShade=0x80u;
}
