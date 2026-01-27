#include "3dmath/face.hpp"
#include "draw.hpp"
#include "matrix-math/parse/obj.hpp"
#include "util.hpp"
#include <QApplication>
#include <QPainter>
#include <QWidget>
#include <QDebug>
#include <qcolor.h>
#include <qlogging.h>

class Thing : public QWidget
{
    public:
        Thing( obj::definition model ) :
            QWidget(),
            model( std::move( model ) )
        {
            setAutoFillBackground( true );
        }

    protected:
        void paintEvent( QPaintEvent *e ) override
        {
            const math::vec3d light_source { 1, 1, 1 };
            // const auto transformed_light = model_view( light_source );

            static const phong_settings phong
            {
                .ambient = 0.3,
                .diffuse = 0.4,
                .specular = 0.9,
                .shine = 8
            };

            QPainter painter( this );

            draw::draw_stuff data {
                .size={
                    .width = width(),
                    .height = height()
                },
                .depth=draw::make_depth_buffer( width(), height() ),
                .draw=[ & ]( draw::point point, draw::color color )
                {
                    painter.setPen( QColor { color.bgra[0], color.bgra[1], color.bgra[2] } );
                    painter.drawPoint( point.x, height() - point.y );
                }
            };

           	for( const auto &[face, draw_face] : faces( model, width() / 2, height() / 2 ) )
           	{
           	    const auto face_normal = normalized( calculate_normal( std::get< 0 >( face ), std::get< 1 >( face ), std::get< 2 >( face ) ) );
          		const auto intensity = phong_shader( face_normal, normalized( light_source ), phong );
           	    const auto value = static_cast< uint8_t >( std::numeric_limits< uint8_t >::max() * intensity );
                const auto color = draw::color { .bgra { value, value, value, std::numeric_limits< uint8_t >::max() } };

           	    auto shader = [ & ]( const draw::triangle_points &, const draw::point&, const draw::triangle_weight& ) -> draw::color
          		{
          		    return color;
          		};

           	    draw::render( data, draw_face, shader );
           	}
        }

    private:
        obj::definition model;
        draw::depth_buffer depth;

};

std::expected< obj::definition, std::string > load_model( int argc, char **argv )
{
    if( argc <= 1 )
    {
        return std::unexpected( "need .obj file to parse" );
    }

    return obj::parse( argv[ 1 ] );
}

int main( int argc, char **argv )
{
    QApplication app( argc, argv );

    auto model = load_model( argc, argv );

    if( !model.has_value() )
    {
        qWarning() << model.error() << "\n";
        return -1;
    }

    Thing widget { model.value() };
    widget.show();

    bool running = true;
    QObject::connect( &app, &QCoreApplication::aboutToQuit, [ & ] { running = false; } );

    while( !widget.isHidden() )
    {
        app.processEvents();
    }
}
