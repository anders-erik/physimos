

add_library(ui4
    ui.cc
    ui_node.cc
    ui_components.cc
)

target_link_libraries(ui4
    lib
    bmp2
    math
    font1
)


