#include "catch.hpp"

#include <mapnik/agg_renderer.hpp>
#include <mapnik/feature_factory.hpp>
#include <mapnik/image.hpp>
#include <mapnik/layer.hpp>
#include <mapnik/load_map.hpp>
#include <mapnik/map.hpp>
#include <mapnik/memory_datasource.hpp>

#include <memory>
#include <string>

namespace {

struct extent
{
    int first = -1;
    int last = -1;
    int width() const { return first < 0 ? 0 : last - first + 1; }
};

// Draws a label along a horizontal line from x=50 to x=350 at y=50 of a 400x100 image.
mapnik::image_rgba8 render_label(std::string const& text)
{
    mapnik::Map map(400, 100, "epsg:3857");
    // register the font with the map rather than globally, which would leak into other tests
    REQUIRE(map.register_fonts("fonts/dejavu-fonts-ttf-2.37/ttf"));
    mapnik::load_map_string(map,
                            R"(<Map background-color="white"><Style name="text"><Rule>)"
                            R"(<TextSymbolizer face-name="DejaVu Sans Book" size="30" line-spacing="20")"
                            R"( placement="line" horizontal-alignment="adjust">)" +
                              text + "</TextSymbolizer></Rule></Style></Map>",
                            true);

    mapnik::parameters params;
    params["type"] = "memory";
    auto datasource = std::make_shared<mapnik::memory_datasource>(params);
    auto feature = mapnik::feature_factory::create(std::make_shared<mapnik::context_type>(), 1);
    feature->set_geometry(mapnik::geometry::line_string<double>{{50, 50}, {350, 50}});
    datasource->push(feature);

    mapnik::layer layer("text", "epsg:3857");
    layer.set_datasource(datasource);
    layer.add_style("text");
    map.add_layer(layer);
    map.zoom_to_box({0, 0, 400, 100});

    mapnik::image_rgba8 image(map.width(), map.height());
    mapnik::agg_renderer<mapnik::image_rgba8> renderer(map, image);
    renderer.apply();
    return image;
}

// Columns with ink in the rows [top, bottom).
extent ink(mapnik::image_rgba8 const& image, std::size_t top, std::size_t bottom)
{
    extent e;
    for (std::size_t x = 0; x < image.width(); ++x)
    {
        for (std::size_t y = top; y < bottom; ++y)
        {
            if (image(x, y) != 0xffffffff)
            {
                if (e.first < 0)
                    e.first = static_cast<int>(x);
                e.last = static_cast<int>(x);
                break;
            }
        }
    }
    return e;
}

} // namespace

TEST_CASE("text with horizontal-alignment adjust")
{
    SECTION("a narrower line with more glyphs than the widest one")
    {
        auto const image = render_label(R"("Cesko\n"<Format size="20">Czechia</Format>)");
        extent const upper = ink(image, 0, 50);
        extent const lower = ink(image, 50, 100);
        CAPTURE(upper.first, upper.last, lower.first, lower.last);
        // the line with the most gaps fills the path, the other one is centered above it
        REQUIRE(lower.width() > 280);
        REQUIRE(lower.width() <= 302);
        REQUIRE(upper.width() > 150);
        REQUIRE(upper.width() < lower.width());
    }

    SECTION("a single glyph")
    {
        REQUIRE(ink(render_label(R"("X")"), 0, 100).width() > 0);
    }
}
