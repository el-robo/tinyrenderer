#include "obj.hpp"
#include <expected>
#include <generator>
#include <string>
#include <fstream>
#include <boost/parser/parser.hpp>

namespace bp = boost::parser;

namespace obj {

    std::generator< std::string > lines( std::istream &stream )
    {
        std::string line;
        while( stream )
        {
            std::getline(stream, line);
            co_yield line;
        }
    }

    std::expected< definition, std::string > parse( const std::filesystem::path &path )
    {
         if( std::ifstream stream { path.string() } )
         {
            return parse( stream );
         }

         return std::unexpected { "could not open path" };
    }

    std::expected< definition, std::string > parse( std::istream &str )
    {
        definition result;

        for( auto line : lines( str ) )
        {
            const auto extract_point = [ &result ]( auto &ctx )
            {
                auto &values = bp::_attr(ctx);
                const double scale = std::get< 3 >( values ).value_or( 1.0 );

                result.vertices.push_back( {
                    std::get< 0 >( values ) / scale,
                    std::get< 1 >( values ) / scale,
                    std::get< 2 >( values ) / scale
                } );
            };

            const auto vertex = bp::lit("v ") >> (
                bp::double_ >> " " >> bp::double_ >> " " >> bp::double_ >> -("" >> bp::double_)
            )[ extract_point ];

            const auto extract_face = [ &result ]( auto &ctx )
            {
                auto &values = bp::_attr(ctx);

                // extract differently
                // trianglify if > 3
                face extracted;
                extracted.vertices.reserve( values.size() );

                for( auto tuple : values )
                {
                    extracted.vertices.push_back( std::get< 0 >( tuple ) - 1 );
                }

                result.faces.push_back( std::move( extracted ) );
            };

            const auto index = bp::int_ >> -bp::lit("/") >> -bp::int_ >> -bp::lit("/") >> -bp::int_;
            const auto face = bp::lit("f ") >> (index % " ")[ extract_face ];

            bp::parse( line, vertex | face );
        }

        for( auto &face : result.faces )
        {
            const auto triangles = face.vertices | std::views::slide( 3 );

            std::ranges::for_each( triangles, [ & ]( std::ranges::viewable_range auto&& triangle )
            {
                result.indices.append_range( triangle );
            });
        }

        return result;
    }
}
