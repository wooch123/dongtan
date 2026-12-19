#pragma once

namespace village {
struct V;
struct World;
namespace mobility::levels {
// Ownership is per walker. A map position alone cannot distinguish a crossing
// on the arch from the carriageway below, or the square from its basement.
enum class Layer : unsigned char { street, bridge, garage };
V step(const World&, Layer&, V p, V delta);
float floor(const World&, Layer, V p);
V observer(Layer, V p);
bool covered(Layer, V);
V approach(bool bridge);
V direction(bool bridge);
void buildGarage(World&);
}
}
