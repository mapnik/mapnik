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

#include "foreign.hpp"

// mapnik
#include <mapnik/agg_renderer.hpp>
#include <mapnik/datasource_cache.hpp>
#include <mapnik/font_engine_freetype.hpp>
#include <mapnik/geometry/box2d.hpp>
#include <mapnik/image.hpp>
#include <mapnik/image_util.hpp>
#include <mapnik/load_map.hpp>
#include <mapnik/map.hpp>

// stl
#include <cmath>
#include <exception>
#include <memory>
#include <stdexcept>
#include <string>

struct mapnik_map
{
    mapnik::Map map;
    std::string error;
};

struct mapnik_result
{
    std::string data;
    std::string error;
};

int mapnik_register_datasources(char const* path)
{
    try
    {
        return path && mapnik::datasource_cache::instance().register_datasources(path);
    }
    catch (...)
    {
        return 0;
    }
}

int mapnik_register_fonts(char const* path)
{
    try
    {
        return path && mapnik::freetype_engine::register_fonts(path, true);
    }
    catch (...)
    {
        return 0;
    }
}

template<typename Loader>
static mapnik_map* create_map(Loader load)
{
    auto map = std::make_unique<mapnik_map>();
    try
    {
        load(map->map);
    }
    catch (std::exception const& ex)
    {
        map->error = ex.what();
    }
    catch (...) // Aggressively catch errors, to avoid killing the parent process
    {
        map->error = "unknown error";
    }
    return map.release();
}

mapnik_map* mapnik_map_load(char const* path)
{
    return create_map([=](mapnik::Map& map) {
        if (!path)
        {
            throw std::runtime_error("path is required");
        }
        mapnik::load_map(map, path);
    });
}

mapnik_map* mapnik_map_from_string(char const* xml, char const* base_path)
{
    return create_map([=](mapnik::Map& map) {
        if (!xml)
        {
            throw std::runtime_error("xml is required");
        }
        mapnik::load_map_string(map, xml, false, base_path ? base_path : "");
    });
}

char const* mapnik_map_get_error(mapnik_map const* map)
{
    if (!map)
    {
        return "map is null";
    }
    return map->error.empty() ? nullptr : map->error.c_str();
}

void mapnik_map_destroy(mapnik_map* map)
{
    std::unique_ptr<mapnik_map>{map};
}

mapnik_result* mapnik_map_render(mapnik_map const* map,
                                 int width,
                                 int height,
                                 char const* format,
                                 char const* srs,
                                 char const* bbox,
                                 double scale_factor)
{
    auto result = std::make_unique<mapnik_result>();
    try
    {
        if (char const* error = mapnik_map_get_error(map))
        {
            throw std::runtime_error(error);
        }

        if (!format)
        {
            throw std::runtime_error("format is required");
        }

        if (std::isnan(scale_factor) || scale_factor <= 0)
        {
            throw std::runtime_error("scale_factor must be greater than 0");
        }

        if (width <= 0 || height <= 0)
        {
            throw std::runtime_error("width and height must be greater than 0");
        }
        
        mapnik::image_rgba8 image(width, height);
        mapnik::Map view(map->map);
        view.resize(width, height);
        if (view.width() != image.width() || view.height() != image.height())
        {
            throw std::runtime_error("width or height out of range");
        }

        if (srs)
        {
            view.set_srs(srs);
        }

        if (bbox)
        {
            mapnik::box2d<double> extent;
            if (!extent.from_string(bbox))
            {
                throw std::runtime_error("bbox must be minx,miny,maxx,maxy");
            }
            view.zoom_to_box(extent);
        }
        else
        {
            view.zoom_all(); // This is assumed as the default approach
        }
        
        mapnik::agg_renderer<mapnik::image_rgba8> renderer(view, image, scale_factor);
        renderer.apply();
        result->data = mapnik::save_to_string(image, format);
    }
    catch (std::exception const& ex)
    {
        result->error = ex.what();
    }
    catch (...) // Aggressively catch errors, to avoid killing the parent process
    {
        result->error = "unknown error";
    }
    return result.release();
}

char const* mapnik_result_get_error(mapnik_result const* result)
{
    if (!result)
    {
        return "result is null";
    }
    return result->error.empty() ? nullptr : result->error.c_str();
}

char const* mapnik_result_get_data(mapnik_result const* result)
{
    return result ? result->data.data() : nullptr;
}

std::size_t mapnik_result_get_length(mapnik_result const* result)
{
    return result ? result->data.size() : 0;
}

void mapnik_result_destroy(mapnik_result* result)
{
    std::unique_ptr<mapnik_result>{result};
}
