/*****************************************************************************
 *
 * This file is part of Mapnik (c++ mapping toolkit)
 *
 * Copyright (C) 2026 Artem Pavlenko
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 *
 *****************************************************************************/

#include "catch.hpp"

#include "../../../src/foreign.hpp"

#include <mapnik/image_reader.hpp>

#include <memory>

TEST_CASE("foreign")
{
    SECTION("load once and render many times")
    {
        mapnik_map* map = mapnik_map_from_string("<Map background-color=\"red\"/>", nullptr);
        CHECK(mapnik_map_get_error(map) == nullptr);
        for (double scale_factor : {1.0, 2.0})
        {
            mapnik_result* result = mapnik_map_render(map, 16, 16, "png", "epsg:3857", "0,0,1000,1000", scale_factor);
            CHECK(mapnik_result_get_error(result) == nullptr);
            std::unique_ptr<mapnik::image_reader> reader(
              mapnik::get_image_reader(mapnik_result_get_data(result), mapnik_result_get_length(result)));
            REQUIRE(reader);
            CHECK(reader->width() == 16);
            CHECK(reader->height() == 16);
            mapnik_result_destroy(result);
        }
        mapnik_result* result = mapnik_map_render(map, 16, 16, "png", nullptr, "0,0,1000", 1.0);
        CHECK(mapnik_result_get_error(result) != nullptr);
        CHECK(mapnik_result_get_length(result) == 0);
        mapnik_result_destroy(result);
        mapnik_map_destroy(map);
    }

    SECTION("load from file")
    {
        mapnik_map* map = mapnik_map_load("test/data/good_maps/background-image.xml");
        CHECK(mapnik_map_get_error(map) == nullptr);
        mapnik_map_destroy(map);

        map = mapnik_map_load("missing.xml");
        CHECK(mapnik_map_get_error(map) != nullptr);
        mapnik_map_destroy(map);
    }

    SECTION("report load errors")
    {
        mapnik_map* map = mapnik_map_from_string("<Map", nullptr);
        CHECK(mapnik_map_get_error(map) != nullptr);

        mapnik_result* result = mapnik_map_render(map, 16, 16, "png", nullptr, nullptr, 1.0);
        CHECK(mapnik_result_get_error(result) != nullptr);
        mapnik_result_destroy(result);
        mapnik_map_destroy(map);
    }
}
