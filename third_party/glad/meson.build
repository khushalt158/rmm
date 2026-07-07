glad_inc = include_directories('include')

glad_lib = static_library(
    'glad',
    'src/gl.c',
    include_directories: glad_inc,
)

glad_dep = declare_dependency(
    include_directories: glad_inc,
    link_with: glad_lib,
)
