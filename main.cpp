#include "3dmath/face.hpp"
#include "3dmath/matrix.hpp"
#include "3dmath/vector.hpp"
#include "draw.hpp"
#include "parse/obj.hpp"
#include "tgaimage.h"
#include "util.hpp"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <numbers>
#include <print>

constexpr draw::color white { 255, 255, 255, 255 }; // attention, BGRA order
constexpr draw::color green { 0, 255, 0, 255 };
constexpr draw::color red { 0, 0, 255, 255 };
constexpr draw::color blue { 255, 128, 64, 255 };
constexpr draw::color yellow { 0, 200, 255, 255 };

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

    const auto random_color = []() -> draw::color {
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
        .specular = 0.9,
        .shine = 8
    };

    auto data = draw::make_draw_stuff(
        width, height,
        [ & ]( const draw::point &point, const draw::color &color ) -> void
        {
            image.set( point.x, point.y, color );
        }
    );

	for( const auto &[face, draw_face] : faces( model, half_w, half_h ) )
	{
	    const auto face_normal = normalized( calculate_normal( std::get< 0 >( face ), std::get< 1 >( face ), std::get< 2 >( face ) ) );
		const auto intensity = phong_shader( face_normal, normalized( light_source ), phong );
	    const auto value = static_cast< uint8_t >( std::numeric_limits< uint8_t >::max() * intensity );
        const auto color = TGAColor { .bgra { value, value, value, std::numeric_limits< uint8_t >::max() } };

	    auto shader = [ & ]( const draw::triangle_points &, const draw::point&, const draw::triangle_weight& ) -> draw::color
		{
		    return color;
		};

	    draw::render( data, draw_face, shader );
	}

	image.write_tga_file("output.tga");

	TGAImage depth_image( width, height, TGAImage::RGB );
	auto d = data.depth.begin();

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
