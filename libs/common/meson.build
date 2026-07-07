common_inc = include_directories('.')

common_lib = static_library(
    'common',
    ['logging.c']
)

common_dep = declare_dependency(
    include_directories: common_inc,
    link_with: common_lib,
)
