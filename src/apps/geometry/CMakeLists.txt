
add_library(string_renderer string_renderer.cc)
target_link_libraries(string_renderer
    lib
    math

    font1
)

add_library(geometry_camera geo_camera.cc)
target_link_libraries(geometry_camera
    lib
    math
)

add_executable(main_geometry main_geometry.cc)

target_link_libraries(main_geometry
    lib
    math
    WL
    WL-egl
    ui4

    geometry_camera
    string_renderer
)