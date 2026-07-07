ui_backend_inc = include_directories('.')

ui_backend_lib = static_library(
    'ui_backend',
    ['nk_backend.c'],
    dependencies: [
        common_dep,
        nuklear_dep,
        sdl_dep,
        glad_dep,
    ],
    override_options: ['warning-level=0'],
)

ui_backend_dep = declare_dependency(
    include_directories: ui_backend_inc,
    link_with: ui_backend_lib,
    dependencies: [
        common_dep,
        nuklear_dep,
        sdl_dep,
        glad_dep,
    ],
)
