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

#ifndef MAPNIK_FOREIGN_HPP
#define MAPNIK_FOREIGN_HPP

// mapnik
#include <mapnik/config.hpp>

// stl
#include <cstddef>

// Needed as plain C so other languages can access it (Python, Java JNA, ...)
extern "C" {

// Holds the loaded map (or an error)
struct mapnik_map;

// Holds the data (image or an error), the image is in the requested format
struct mapnik_result;

// For registering plugins and fonts
MAPNIK_DECL int mapnik_register_datasources(char const* path);
MAPNIK_DECL int mapnik_register_fonts(char const* path);

// Load map from file
MAPNIK_DECL mapnik_map* mapnik_map_load(char const* path);

// Load map from string
MAPNIK_DECL mapnik_map* mapnik_map_from_string(char const* xml, char const* base_path);

// Null if no error
MAPNIK_DECL char const* mapnik_map_get_error(mapnik_map const* map);

// Release memory after using the map
MAPNIK_DECL void mapnik_map_destroy(mapnik_map* map);

// Render map to image, srs and bbox (minx,miny,maxx,maxy) can be null
MAPNIK_DECL mapnik_result* mapnik_map_render(mapnik_map const* map,
                                             int width,
                                             int height,
                                             char const* format,
                                             char const* srs,  // can be null
                                             char const* bbox, // can be null
                                             double scale_factor);

// Null if no error
MAPNIK_DECL char const* mapnik_result_get_error(mapnik_result const* result);

// The length is needed to read the actual buffer data
MAPNIK_DECL char const* mapnik_result_get_data(mapnik_result const* result);
MAPNIK_DECL std::size_t mapnik_result_get_length(mapnik_result const* result);

// For freeing the C++ memory from other languages
MAPNIK_DECL void mapnik_result_destroy(mapnik_result* result);

} // extern "C"

#endif // MAPNIK_FOREIGN_HPP
