#pragma once

#include "3dmath/matrix.hpp"
#include "3dmath/vector.hpp"
#include "draw.hpp"
#include "matrix-math/parse/obj.hpp"
#include <generator>

auto perspective( const double focal_length ) -> math::matrix3d;

auto lookat(
    const math::vec3d &eye,
    const math::vec3d &center,
    const math::vec3d &up
) -> math::matrix3d;

auto scaled(
    const obj::vec3 &point,
    unsigned int half_width, unsigned int half_height
) -> draw::point;

auto scaled_vertex(
    const obj::definition &model, unsigned int index,
    const unsigned int half_width, const unsigned int half_height
) -> draw::point;

using face = std::tuple< math::vec3d, math::vec3d, math::vec3d >;

std::generator< std::pair< face, draw::triangle_points > > faces(
    const obj::definition &model,
    const unsigned int half_width,
    const unsigned int half_height
);

static constexpr auto radians = std::numbers::pi / 180.0;

struct phong_settings
{
    double ambient;
    double diffuse;
    double specular;
    int shine;
};

auto phong_shader(
    const math::vec3d &normal,
    const math::vec3d &light,
    const phong_settings &settings
) -> double;
