#pragma once

#include <stdbool.h>

struct nk_context;

bool nk_backend_init(const char *title, int width, int height);

bool nk_backend_poll(void);

void nk_backend_begin(void);
void nk_backend_end(void);

struct nk_context *nk_backend_context(void);

void nk_backend_shutdown(void);
