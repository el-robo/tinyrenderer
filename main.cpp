#include "3dmath/face.hpp"
#include "3dmath/matrix.hpp"
#include "3dmath/point.hpp"
#include "draw.hpp"
#include "parse/obj.hpp"
#include "tgaimage.h"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <generator>
#include <limits>
#include <numbers>
#include <print>
#include <ranges>

constexpr TGAColor white { 255, 255, 255, 255 }; // attention, BGRA order
constexpr TGAColor green { 0, 255, 0, 255 };
constexpr TGAColor red { 0, 0, 255, 255 };
constexpr TGAColor blue { 255, 128, 64, 255 };
constexpr TGAColor yellow { 0, 200, 255, 255 };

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

using face = std::tuple< math::vec3d, math::vec3d, math::vec3d >;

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

auto perspective( const double focal_length ) -> math::matrix3d
{
    return {
        1.0, 0.0, 0.0, 0.0,
        0.0, 1.0, 0.0, 0.0,
        0.0, 0.0, 1.0, 0.0,
        0.0, 0.0, -1.0 / focal_length, 1.0
    };
}

auto lookat( const math::vec3d &eye, const math::vec3d &center, const math::vec3d &up ) -> math::matrix3d
{
    math::vec3d n = normalized( eye - center );
    math::vec3d l = normalized( cross( up, n ) );
    math::vec3d m = normalized( cross( n, l ) );

    return math::matrix3d
    {
        l[0], l[1], l[2], 0,
        m[0], m[1], m[2], 0,
        n[0], n[1], n[2], 0,
        0, 0, 0, 1
    } * math::matrix3d
    {
        1, 0, 0, -center[0],
        0, 1, 0, -center[1],
        0, 0, 1, -center[2],
        0, 0, 0, 1
    };
}

struct phong_settings
{
    double ambient;
    double diffuse;
    double specular;
};

static constexpr auto radians = std::numbers::pi / 180.0;

auto phong_shader( const math::vec3d &normal, const math::vec3d &light, const phong_settings &settings ) -> double
{
    const auto acos_angle = std::max( 0.0, dot( normal, light ) );
    const auto diffuse = acos_angle * settings.diffuse;
    // const auto reflected = normalized(dot(normal, dot(normal, light) * 2 - light));
    // const auto specular = std::pow(std::max(reflected[2], 0.), 35) * settings.specular;
    const auto specular = 0.0;
    return std::clamp( settings.ambient + diffuse + specular, 0.0, 1.0 );
}

auto main( int argc, char** argv ) -> int
{
    if( argc <= 1 )
    {
        std::print( "need .obj file to parse\n" );
        return -1;
    }

    obj::definition model;

    if( auto parsed = obj::parse( argv[ 1 ] ) )
    {
        model = parsed.value();
    }
    else
    {
        std::print( "could not load model: {}\n", parsed.error() );
        return -1;
    }

	const auto width = 1080;
	const auto height = 1920;
	const auto half_w = width / 2;
	const auto half_h = height / 2;

	TGAImage image( width, height, TGAImage::RGB );
	auto depth_buffer = draw::make_depth_buffer( width, height );

	constexpr auto to_radians = std::numbers::pi / 180.0;
	const auto angle = 10.0;

	auto model_view = lookat(
	    { -1, 0, 2 }, // camera / eye
		{ 0, 0, 0 }, // center
		{ 0, 1, 0 } // up direction
	);

	const auto perspective = ::perspective( 3.0 );

	std::transform(
	    model.vertices.begin(), model.vertices.end(), model.vertices.begin(),
	    [&]( const auto &point ){ return perspective( model_view( point ) ); }
	);

	const auto get_x = []( const obj::vec3 &point ) -> double { return point[0]; };
	const auto get_y = []( const obj::vec3 &point ) -> double { return point[1]; };
	const auto min_x = -1.0;//std::ranges::fold_left( model.vertices | std::views::transform( get_x ), 1.0, []( auto a, auto b ){ return std::min( a, b ); } );
	const auto min_y = -1.0;//std::ranges::fold_left( model.vertices | std::views::transform( get_y ), 1.0, []( auto a, auto b ){ return std::min( a, b ); } );
	const auto max_x = 1.0;//std::ranges::fold_left( model.vertices | std::views::transform( get_x ), 0.0, []( auto a, auto b ){ return std::max( a, b ); } );
	const auto max_y = 1.0;//std::ranges::fold_left( model.vertices | std::views::transform( get_y ), 0.0, []( auto a, auto b ){ return std::max( a, b ); } );

    const auto random_color = []() -> TGAColor {
        return {
            .bgra =
            {
          		static_cast< uint8_t >( std::rand() % 255 ),
          		static_cast< uint8_t >( std::rand() % 255 ),
          		static_cast< uint8_t >( std::rand() % 255 ),
          		static_cast< uint8_t >( 255 )
            }
        };
    };

    const math::vec3d light_source { 1, 1, 1 };
    const auto transformed_light = model_view( light_source );

    const phong_settings phong
    {
        .ambient = 0.3,
        .diffuse = 0.4,
        .specular = 0.9
    };

	for( const auto &[face, draw_face] : faces( model, half_w, half_h ) )
	{
	    const auto face_normal = normalized( calculate_normal( std::get< 0 >( face ), std::get< 1 >( face ), std::get< 2 >( face ) ) );
		const auto intensity = phong_shader( face_normal, normalized( light_source ), phong );
	    const auto value = static_cast< uint8_t >( std::numeric_limits< uint8_t >::max() * intensity );
        const auto color = TGAColor { .bgra { value, value, value, std::numeric_limits< uint8_t >::max() } };

	    auto shader = [ & ]( const draw::triangle_points &, const draw::point&, const draw::triangle_weight& ) -> TGAColor
		{
		    return color;
		};

	    draw::render( draw_face, shader, image, depth_buffer );
	}

	image.write_tga_file("output.tga");

	TGAImage depth_image( width, height, TGAImage::RGB );
	auto d = depth_buffer.begin();

	for( auto y = 0; y < height; ++y )
	{
	    for( auto x = 0; x < width; ++x, ++d )
		{
		    if( *d > -100.0 )
			{
    		    const auto value = static_cast< uint8_t >( std::clamp< double >( 128 + ((*d) * 128), 0, 255 ) );
    		    depth_image.set( x, y, TGAColor { .bgra { value, value, value, 255 } } );
			}
		}
	}

	depth_image.write_tga_file("depth.tga");

	return 0;
}
