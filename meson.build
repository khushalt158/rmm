project(
    'rmm',
    'c',
    version: '0.1.0',
    meson_version: '>=1.10.0',
)

subdir('deps')
subdir('third_party')
subdir('libs/common')
subdir('libs/database')
subdir('libs/network')
subdir('libs/protocol')
subdir('libs/rpc')
subdir('libs/ui_backend')

if get_option('client')
    subdir('prog/client_core')
endif

if get_option('server')
    subdir('prog/server_core')
endif

if get_option('client_ui')
    subdir('prog/client_ui')
endif

if get_option('server_ui')
    subdir('prog/server_ui')
endif
