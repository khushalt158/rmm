#include "ui.h"
#include "nuklear.h"
#include "logger.h"

void ui_draw(struct nk_context *ctx)
{
    if (nk_begin(ctx, "Server", nk_rect(20,20,400,300),
        NK_WINDOW_BORDER |
        NK_WINDOW_MOVABLE |
        NK_WINDOW_TITLE))
    {
        nk_layout_row_dynamic(ctx, 30, 1);

        nk_label(ctx, "Remote Monitoring Manager", NK_TEXT_LEFT);

        if (nk_button_label(ctx, "Clients")) {
            log_info("Clients button clicked");
        }

        if (nk_button_label(ctx, "Logs")) {
            log_info("Logs button clicked");
        }
    }

    nk_end(ctx);
}
