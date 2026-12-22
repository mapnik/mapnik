# Usage with CMake
## Build
First clone mapnik from github and initialize submodules

```bash
git clone https://github.com/mapnik/mapnik.git
cd mapnik
git submodule update --init
```

Make sure that all dependencies are installed.

All available cmake options are listed at the top of [CMakeLists.txt](../CMakeLists.txt). 
Pass your options while configuring e.g.: `cmake -DBUILD_DEMO_VIEWER=OFF ..` to disable the build of the demo viewer application.

To quickstart open a console in the root mapnik dir and execute the following commands: (Pass all options and dependency dirs after `-DBUILD_TESTING=OFF`)
```
> cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
> cmake --build build --target install
```

## Usage

To use Mapnik in your project add the following lines to your CMakeLists.tzt.
```
find_package(mapnik CONFIG REQUIRED)
[...]
target_link_libraries(mytarget ... mapnik::mapnik)
```
All targets: 
* `mapnik::core`: All compile definitions and headers.
* `mapnik::mapnik`: libmapnik. Has a public dependency on mapnik::core
* `mapnik::json`: json support for libmapnik.
* `mapnik::wkt`: wkt support for libmapnik.

All mapnik executables and targets are exported within `mapnikTargets.cmake`. 
The font path is available in the variable `MAPNIK_FONTS_DIR`. 

The install location of the plugins might be configuration dependent. 
For each configuration there exists a variable `MAPNIK_PLUGINS_DIR_<CONFIGURATION>` where `<CONFIGURATION>` is one of `CMAKE_BUILD_TYPE` as upper case.
There is a function exported which you can use to query the plugin dir for known typical configurations:
```
mapnik_find_plugin_dir(MAPNIK_PLUGINS_DIR)
```
`MAPNIK_PLUGINS_DIR` will contain then the plugin dir. If a path could not be found, a warning is printed.

## Recommendations

If you target a specific platform, it is recommended to create a toolchain file and set all the options and library path that you would normally set via cmd line options.
You can use [CMake presets](https://cmake.org/cmake/help/latest/manual/cmake-presets.7.html) to save build settings. Mapnik requires CMake 3.30 or newer.


## CMakePreset example

To use a local vcpkg installation with the Windows presets, create a `CMakeUserPresets.json` file beside `CMakePresets.json`.
```json
{
    "version": 6,
    "configurePresets": [
        {
            "name": "vcpkg",
            "hidden": true,
            "cacheVariables": {
                "CMAKE_TOOLCHAIN_FILE": "<path-to-vcpkg>/scripts/buildsystems/vcpkg.cmake"
            }
        },
        {
            "name": "vcpkg-x64-win-debug",
            "inherits": ["vcpkg", "windows-debug"]
        },
        {
            "name": "vcpkg-x64-win-release",
            "inherits": ["vcpkg", "windows-release"]
        }
    ],
    "buildPresets": [
        {
            "name": "vcpkg-x64-win-debug",
            "configurePreset": "vcpkg-x64-win-debug"
        },
        {
            "name": "vcpkg-x64-win-release",
            "configurePreset": "vcpkg-x64-win-release"
        }
    ]
}
```


On Linux, you can use a `CMakeUserPresets.json` to point CMake at libraries outside the default search paths.

```json
{
    "version": 6,
    "configurePresets": [
        {
            "name": "linux-clang-debug-own",
            "inherits": "linux-clang-debug",
            "cacheVariables": {
                "WebP_DIR": "/home/myuser/webp/cmake",
                "USE_CAIRO": "OFF",
                "CMAKE_INSTALL_PREFIX": "${sourceDir}/install"
            }
        }
    ],
    "buildPresets": [
        {
            "name": "linux-clang-debug-own",
            "configurePreset": "linux-clang-debug-own"
        }
    ]
}
```

Run both commands with the name of your preset.
```
$ cmake --preset <preset-name>
$ cmake --build --preset <preset-name>
```
