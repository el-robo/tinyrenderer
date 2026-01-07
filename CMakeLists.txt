cmake_minimum_required( VERSION 4.1.2)
project( tinyrenderer )

set( CMAKE_CXX_STANDARD 23 )
set( CMAKE_CXX_RELEASE_FLAGS -O3 )

add_executable( tinyrenderer
    main.cpp
    tgaimage.cpp
)
