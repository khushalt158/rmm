log_inc = include_directories('.')

log_lib = static_library(
    'log',
    'log.c',
    include_directories: log_inc,
)

log_dep = declare_dependency(
    link_with: log_lib,
    include_directories: log_inc,
)
