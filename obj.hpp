#pragma once
#include <istream>
#include <string>
#include <expected>
#include <vector>
#include <filesystem>

namespace obj {

    struct face
    {
        std::vector< int > vertices;
    };

    struct vec3 {
        double x;
        double y;
        double z;
    };

    struct definition
    {
        std::vector< vec3 > vertices;
        std::vector< unsigned int > indices;
        std::vector< face > faces;
    };

    std::expected< definition, std::string > parse( std::istream &str );
    std::expected< definition, std::string > parse( const std::filesystem::path &path );
}
