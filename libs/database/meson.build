database_inc = include_directories('.')

database_lib = static_library(
    'database',
    ['database.c'],
    dependencies: common_dep,
)

database_dep = declare_dependency(
    include_directories: database_inc,
    link_with: database_lib,
    dependencies: common_dep,
)
