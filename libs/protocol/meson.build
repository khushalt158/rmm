protocol_inc = include_directories('.')

protocol_lib = static_library(
    'protocol',
    ['protocol.c'],
    dependencies: common_dep,
)

protocol_dep = declare_dependency(
    include_directories: protocol_inc,
    link_with: protocol_lib,
    dependencies: common_dep,
)
