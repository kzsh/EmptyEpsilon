#pragma once

#include "systems/rendering.h"
#include "systems/radar.h"


class PlanetRenderSystem : public sp::ecs::System, public Render3DInterface<PlanetRender, false>, public RenderRadarInterface<PlanetRender, 11, RadarRenderSystem::FlagNone>
{
public:
    void update(float delta) override;
    void render3D(sp::ecs::Entity e, sp::Transform& transform, PlanetRender& pr) override;
    void renderOnRadar(sp::RenderTarget& renderer, sp::ecs::Entity e, glm::vec2 screen_position, float scale, float rotation, PlanetRender& component) override;
};
class PlanetTransparentRenderSystem : public sp::ecs::System, public Render3DInterface<PlanetRender, true>
{
public:
    void update(float delta) override;
    void render3D(sp::ecs::Entity e, sp::Transform& transform, PlanetRender& pr) override;
};

// Shared planet drawing code, used by the render systems above and by
// GuiRotatingModelView so the GM preview shows the same sphere the game does.
// The camera-dependent parts (LOD selection, lighting, atmosphere fade) take
// an explicit camera position; everything else reads only the component and
// transform.

// Unit-sphere mesh at the given subdivision level, generated on first use.
// Shared cache with the render systems, so both levels of detail stay in sync.
Mesh* getPlanetMesh(int level_of_detail);

// Surface sphere: base texture, lit by a light at camera + light offset.
// Skips drawing when the component has no texture or zero size.
void drawPlanetSphere(sp::Transform& transform, PlanetRender& pr, const glm::vec3& camera_position);

// Cloud layer and atmosphere billboard. No texture or zero size on either
// skips that layer. The cloud layer rotates with elapsed time.
void drawPlanetCloudsAndAtmosphere(sp::Transform& transform, PlanetRender& pr, const glm::vec3& camera_position);
