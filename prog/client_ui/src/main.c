#include "nk_backend.h"
#include "ui.h"
#include "logger.h"

int main(void)
{   
    logger_config_t cfg = {
        .log_file_path = "clientui.log", /* set NULL to disable file logging */
        .console_level = LOG_INFO,  /* stderr shows INFO and above */
        .file_level = LOG_TRACE,    /* app.log gets everything */
        .quiet = false,
    };

    if (!logger_init(&cfg)) {
        return 1;
    }

    if (!nk_backend_init("RMM Client", 1280, 720))
        return 1;
    log_info("nk_backend_init() succeeded");

    while (nk_backend_poll())
    {
        nk_backend_begin();

        ui_draw(nk_backend_context());

        nk_backend_end();
    }


    nk_backend_shutdown();

    logger_shutdown();

    return 0;
}
