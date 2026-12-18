# Foreign function interface

`libmapnik` exports a small C API, so it can be used from other languages using their foreign function interface (FFI)
(Python ctypes, Java JNA, ...) without compiling bindings. It is declared in `src/foreign.hpp`.

Small example: Load the map once and render it:

```python
from ctypes import *

lib = CDLL("libmapnik.so", RTLD_GLOBAL)
lib.mapnik_map_load.restype = lib.mapnik_map_render.restype = lib.mapnik_result_get_data.restype = c_void_p
lib.mapnik_result_get_error.restype = c_char_p

lib.mapnik_register_datasources(b"/usr/local/lib/mapnik/input")
lib.mapnik_register_fonts(b"/usr/local/lib/mapnik/fonts")

# Or from a string: lib.mapnik_map_from_string(b"<Map>...</Map>", None), with the same return type
map = c_void_p(lib.mapnik_map_load(b"style.xml"))
result = c_void_p(lib.mapnik_map_render(map, 256, 256, b"png", None, None, c_double(1)))
print(lib.mapnik_result_get_error(result))  # None is success
with open("map.png", "wb") as f:
    f.write(string_at(lib.mapnik_result_get_data(result), lib.mapnik_result_get_length(result)))
lib.mapnik_result_destroy(result) # Important: free memory
lib.mapnik_map_destroy(map) # Important: free memory
```

- The library is `libmapnik.dylib` on macOS and `libmapnik.dll` on Windows. The plugins and fonts directories depend on the
  system and on how Mapnik was installed. `pkg-config` can be used to locate them:

  ```bash
  pkg-config --variable=plugins_dir libmapnik
  pkg-config --variable=fonts_dir libmapnik
  ```

- `mapnik_map_load` loads the map from an XML file.
- `mapnik_map_from_string` loads the map from an XML string. `base_path` can be null.
- `mapnik_map_render` renders the map to an image:
  - `srs` can be null, by default the one in the XML.
  - `bbox` is `minx,miny,maxx,maxy` in the srs of the map.
  - `scale_factor` is usually 1. For high resolution tiles, use 2 and double the width and height.
- `mapnik_map_get_error` returns the loading error, if any. Rendering that map returns the same error.
- `mapnik_result_get_error` returns the rendering error, if any.
- `mapnik_result_get_data` and `mapnik_result_get_length` return the image and its size in bytes.
- `mapnik_result_destroy` releases the result and its image. Always call it, even on error, to avoid memory leaks.
- `mapnik_map_destroy` releases the map. Always call it, even on error, to avoid memory leaks.
- `RTLD_GLOBAL` is needed so the datasource plugins can use the symbols of `libmapnik`. JNA uses it by default.
