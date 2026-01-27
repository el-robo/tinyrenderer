#include "draw.hpp"
#include "tgaimage.h"
#include <algorithm>
#include <cmath>
#include <generator>
#include <print>

namespace draw
{
    constexpr auto depth_limit = -100.0;

    draw_stuff make_draw_stuff( int width, int height, draw_handler draw )
    {
        return {
            .size = { .width=width, .height=height },
            .depth = make_depth_buffer( width, height ),
            .draw = std::move( draw )
        };
    }

    auto make_depth_buffer( size_t width, size_t height ) -> depth_buffer
    {
        return depth_buffer( width * height, depth_limit );
    }

    inline auto should_draw_and_update_z( draw_stuff &data, const point &point ) -> bool
    {
        if( point.x < 0 || point.x >= data.size.width ||
            point.y < 0 || point.y >= data.size.height )
        {
            return false;
        }

        const auto pos = (point.y * data.size.width) + point.x;
        auto &current_depth = data.depth[ pos ];

        if( current_depth > point.depth )
        {
            return false;
        }

        current_depth = point.depth;
        return true;
    }

    inline auto round( double value ) -> int
    {
        constexpr auto approach_integer = 0.5;
        return static_cast< int >( std::floor( value + approach_integer ) );
    }

    void line( draw_stuff &data, const point &a, const point &b, color color )
    {
        const auto start_x = std::min( a.x, b.x );
        const auto end_x = std::max( a.x, b.x );
        const auto start_y = a.x < b.x ? a.y : b.y;
        const auto end_y = a.x < b.x ? b.y : a.y;
        const auto delta_x = static_cast< double >( end_x - start_x );
        const auto delta_y = static_cast< double >( end_y - start_y );
        const double step = 1.0 / std::max( std::abs(delta_x), std::abs(delta_y) );

        for( auto interpolated = 0.0; interpolated < 1.0; interpolated += step )
        {
            data.draw(
                {
                    .x = round( start_x + (delta_x * interpolated) ),
                    .y = round( start_y + (delta_y * interpolated) )
                },
                color
            );
        }

        data.draw( { .x=end_x, .y=end_y }, color );
    }

    void triangle( draw_stuff &data, const triangle_points &triangle, color color )
    {
        line( data, triangle.a, triangle.b, color );
        line( data, triangle.b, triangle.c, color );
        line( data, triangle.c, triangle.a, color );
    }

    auto signed_area( const point &a, const point &b, const point &c ) -> double
    {
        return 0.5 * static_cast< double >(
            (b.y - a.y) * (b.x + a.x) +
            (c.y - b.y) * (c.x + b.x) +
            (a.y - c.y) * (a.x + c.x)
        );
    }

    inline auto weight( const triangle_points &triangle, const point &point ) -> triangle_weight
    {
        const auto base = signed_area( triangle.a, triangle.b, triangle.c );

        return
        {
            .a=signed_area( point, triangle.b, triangle.c ) / base,
            .b=signed_area( point, triangle.c, triangle.a ) / base,
            .c=signed_area( point, triangle.a, triangle.b ) / base
        };
    }

    inline auto inside( const triangle_weight &point_weight ) -> bool
    {
        constexpr auto threshold = 0.0;
        return point_weight.a >= threshold && point_weight.b >= threshold && point_weight.c >= threshold;
    }

    inline auto inside( const triangle_points &triangle, const point &point ) -> bool
    {
        return inside( weight( triangle, point ) );
    }

    inline auto interpolate( auto vertex_a, auto vertex_b, auto vertex_c, const triangle_weight &weight )
    {
        return (weight.a * vertex_a) + (weight.b * vertex_b) + (weight.c * vertex_c);
    }

    auto weighted_points( triangle_points triangle ) -> std::generator< std::pair< point, triangle_weight > >
    {
        const point top_left {
            .x=std::min( { triangle.a.x, triangle.b.x, triangle.c.x } ),
            .y=std::min( { triangle.a.y, triangle.b.y, triangle.c.y } )
        };

        const point bottom_right {
            .x=std::max( { triangle.a.x, triangle.b.x, triangle.c.x } ),
            .y=std::max( { triangle.a.y, triangle.b.y, triangle.c.y } )
        };

        for( auto y = top_left.y; y <= bottom_right.y; ++y )
        {
            for( auto x = top_left.x; x <= bottom_right.x; ++x )
            {
                point point { .x=x, .y=y };
                triangle_weight point_weight = weight( triangle, point );

                if( inside( point_weight ) )
                {
                    point.depth = interpolate( triangle.a.depth, triangle.b.depth, triangle.c.depth, point_weight );
                    co_yield { point, point_weight };
                }
            }
        }
    }

    void fill( draw_stuff &data, const triangle_points &triangle, color color )
    {
        for( const auto &[point, weight] : weighted_points( triangle ) )
        {
            if( should_draw_and_update_z( data, point ) )
            {
                data.draw( point, color );
            }
        }
    }

    void fill(
        draw_stuff &data,
        const triangle_points &triangle,
        color color_a, color color_b, color color_c )
    {
        for( const auto &[point, weight] : weighted_points( triangle ) )
        {
            if( !should_draw_and_update_z( data, point ) )
            {
                continue;
            }

            color color {
                .bgra = {
                    static_cast< uint8_t >( interpolate( color_a[0], color_b[0], color_c[0], weight ) ),
                    static_cast< uint8_t >( interpolate( color_a[1], color_b[1], color_c[1], weight ) ),
                    static_cast< uint8_t >( interpolate( color_a[2], color_b[2], color_c[2], weight ) ),
                    static_cast< uint8_t >( interpolate( color_a[3], color_b[3], color_c[3], weight ) )
                }
            };

            data.draw( point, color );
        }
    }

    void render(
        draw_stuff &data,
        const triangle_points &triangle,
        const shader &shader )
    {
        for( const auto &[point, weight] : weighted_points( triangle ) )
        {
            if( !should_draw_and_update_z( data, point ) )
            {
                continue;
            }

            auto color = shader( triangle, point, weight );
            data.draw( point, shader( triangle, point, weight ) );
        }
    }
}
