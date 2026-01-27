cmake_minimum_required( VERSION 4.1.2)
project( tinyrenderer )

find_package( Boost )

set( CMAKE_CXX_STANDARD 23 )
set( CMAKE_CXX_RELEASE_FLAGS -O3 )

add_subdirectory( matrix-math )

add_library( draw STATIC
    draw.cpp
    tgaimage.cpp
    util.cpp
)
target_link_libraries( draw PUBLIC 3dmath )

add_executable( draw_triangle draw_triangle.cpp )
target_link_libraries( draw_triangle PUBLIC draw 3dmath )

add_executable( tinyrenderer main.cpp )
target_link_libraries( tinyrenderer PUBLIC objparse draw 3dmath )

option( QTVIS True )

if( QTVIS )
    find_package( Qt6 COMPONENTS Core Gui Widgets REQUIRED )

    add_executable( qtinyrenderer
        qtinyrenderer.cpp
    )

    target_link_libraries( qtinyrenderer
        PRIVATE
            Qt6::Core
            Qt6::Gui
            Qt6::Widgets
            draw
            objparse
    )
endif()
