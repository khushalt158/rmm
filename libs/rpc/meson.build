rpc_inc = include_directories('.')

rpc_lib = static_library(
    'rpc',
    ['rpc.c'],
    dependencies: common_dep,
)

rpc_dep = declare_dependency(
    include_directories: rpc_inc,
    link_with: rpc_lib,
    dependencies: common_dep,
)
