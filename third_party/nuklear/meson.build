nuklear_inc = include_directories('.')

nuklear_lib = static_library(
    'nuklear',
    [
        'nuklear.c',
        'nk_sdl_gl3.c',
    ],
    include_directories: nuklear_inc,
    dependencies: [
        sdl_dep,
        opengl_dep,
        glad_dep,
    ],
    override_options: ['warning-level=0'],
)

nuklear_dep = declare_dependency(
    link_with: nuklear_lib,
    include_directories: nuklear_inc,
    dependencies: [
        sdl_dep,
        opengl_dep,
    ],
)
