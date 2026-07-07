network_inc = include_directories('.')

network_lib = static_library(
    'network',
    ['network.c'],
    dependencies: common_dep,
)

network_dep = declare_dependency(
    include_directories: network_inc,
    link_with: network_lib,
    dependencies: common_dep,
)
