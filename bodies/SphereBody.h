#pragma once
#include "./body.h"
#include "../vendor/glm/gtc/constants.hpp"

#include <algorithm>
#include <cmath>
#include <vector>


class SphereBody : public Body {
  private:
    float radius;
    uint sectors; // slices around the y axis
    uint stacks;  // layers from top pole to bottom pole

  public:
    SphereBody(BodyTransform transform, glm::vec4 color, float radius, uint sectors = 32, uint stacks = 16)
      : Body(transform, color), radius(radius), sectors(std::max(sectors, 3u)), stacks(std::max(stacks, 2u)){
      init();
    }

  protected:
    // layout: top pole, then (stacks - 1) rings of `sectors` vertices, then bottom pole
    virtual void generateBaseVertices() override {
      const float pi = glm::pi<float>();

      this->vertices.clear();
      this->vertices.reserve(((stacks - 1) * sectors + 2) * 3);

      this->vertices.insert(this->vertices.end(), {0.0f, radius, 0.0f});

      for (uint stack = 1; stack < stacks; stack++){
        const float phi = pi * stack / stacks; // angle from the top pole
        const float y = radius * std::cos(phi);
        const float ringRadius = radius * std::sin(phi);

        for (uint sector = 0; sector < sectors; sector++){
          const float theta = 2.0f * pi * sector / sectors;
          this->vertices.insert(this->vertices.end(), {
            ringRadius * std::sin(theta), y, ringRadius * std::cos(theta)
          });
        }
      }

      this->vertices.insert(this->vertices.end(), {0.0f, -radius, 0.0f});
    };

    virtual void generateBaseIndices() override {
      // counter-clockwise when viewed from outside the sphere
      const uint topPole = 0;
      const uint bottomPole = (stacks - 1) * sectors + 1;
      const uint lastRing = bottomPole - sectors;

      this->indices.clear();
      this->indices.reserve((stacks - 1) * sectors * 6);

      for (uint sector = 0; sector < sectors; sector++){
        const uint next = (sector + 1) % sectors; // wraps back to the first vertex of the ring

        // top cap
        this->indices.insert(this->indices.end(), {topPole, 1 + sector, 1 + next});

        // quads between neighbouring rings
        for (uint ring = 0; ring + 2 < stacks; ring++){
          const uint upper = 1 + ring * sectors;
          const uint lower = upper + sectors;
          this->indices.insert(this->indices.end(), {
            upper + sector, lower + sector, lower + next,
            upper + sector, lower + next, upper + next
          });
        }

        // bottom cap
        this->indices.insert(this->indices.end(), {bottomPole, lastRing + next, lastRing + sector});
      }
    };
};
