nuklear_inc = include_directories('.')

nuklear_lib = static_library(
    'nuklear',
    'nuklear.c',
)

nuklear_dep = declare_dependency(
    include_directories: nuklear_inc,
    link_with: nuklear_lib,
)
