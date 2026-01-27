#include "util.hpp"
#include "matrix-math/parse/obj.hpp"

auto perspective(const double focal_length) -> math::matrix3d {
  return {
      1.0, 0.0, 0.0, 0.0,
      0.0, 1.0, 0.0, 0.0,
      0.0, 0.0, 1.0, 0.0,
      0.0, 0.0, -1.0 / focal_length, 1.0
  };
}
auto lookat(
    const math::vec3d &eye,
    const math::vec3d &center,
    const math::vec3d &up
) -> math::matrix3d {
  math::vec3d n = normalized(eye - center);
  math::vec3d l = normalized(cross(up, n));
  math::vec3d m = normalized(cross(n, l));

  return math::matrix3d{
      l[0], l[1], l[2], 0,
      m[0], m[1], m[2], 0,
      n[0], n[1], n[2], 0,
      0,    0,    0,    1
  } * math::matrix3d{
      1, 0, 0, -center[0],
      0, 1, 0, -center[1],
      0, 0, 1, -center[2],
      0, 0, 0, 1
  };
}


auto scaled( const obj::vec3 &point, unsigned int half_width, unsigned int half_height ) -> draw::point
{
   	return
    {
        .x = static_cast< int >( (point[0] * half_width) + half_width ),
        .y = static_cast< int >( (point[1] * half_height) + half_height ),
        .depth = point[2]
    };
}

auto scaled_vertex(
    const obj::definition &model, unsigned int index,
    const unsigned int half_width, const unsigned int half_height ) -> draw::point
{
    return scaled( model.vertices[ index ], half_width, half_height );
}

std::generator< std::pair< face, draw::triangle_points > > faces(
    const obj::definition &model,
    const unsigned int half_width,
    const unsigned int half_height )
{
    for( const auto &face : model.indices | std::views::chunk( 3 ) )
	{
	    co_yield std::make_pair(
			std::make_tuple(
                model.vertices[ face[ 0 ] ],
                model.vertices[ face[ 1 ] ],
                model.vertices[ face[ 2 ] ]
			),
			draw::triangle_points
    		{
    			.a = scaled_vertex( model, face[ 0 ], half_width, half_height ),
    			.b = scaled_vertex( model, face[ 1 ], half_width, half_height ),
    			.c = scaled_vertex( model, face[ 2 ], half_width, half_height )
    		}
		);
	}
}

auto phong_shader( const math::vec3d &normal, const math::vec3d &light, const phong_settings &settings ) -> double
{
    const auto acos_angle = std::max( 0.0, dot( normal, light ) );
    const auto diffuse = acos_angle * settings.diffuse;
    const auto reflected = normalized( reflect( normal, light ) );
    const auto specular = std::pow(std::max(reflected[2], 0.), settings.shine) * settings.specular;
    return std::clamp( settings.ambient + diffuse + specular, 0.0, 1.0 );
}
