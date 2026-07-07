#include "nk_backend.h"
#include "ui.h"


int main(void)
{
    if (!nk_backend_init("RMM Client", 1280, 720))
        return 1;


    while (nk_backend_poll())
    {
        nk_backend_begin();

        ui_draw(nk_backend_context());

        nk_backend_end();
    }


    nk_backend_shutdown();

    return 0;
}
