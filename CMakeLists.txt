cmake_minimum_required( VERSION 4.1.2)
project( tinyrenderer )

find_package( Boost )

set( CMAKE_CXX_STANDARD 23 )
set( CMAKE_CXX_RELEASE_FLAGS -O3 )

add_library( obj STATIC obj.cpp )
target_link_libraries( obj PUBLIC Boost::boost )

add_library( draw STATIC
    draw.cpp
    tgaimage.cpp
)

add_executable( draw_triangle draw_triangle.cpp )
target_link_libraries( draw_triangle PUBLIC obj draw )

add_executable( tinyrenderer main.cpp )
target_link_libraries( tinyrenderer PUBLIC obj draw )
