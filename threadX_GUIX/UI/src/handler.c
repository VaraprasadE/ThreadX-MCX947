#include "handler.h"
#include "threadX_GUIX_specifications.h"

UINT main_window_event_handler(GX_WINDOW *window, GX_EVENT *event_ptr)
{
    HOMEWINDOW_CONTROL_BLOCK *main_window = (HOMEWINDOW_CONTROL_BLOCK *)window;

    switch (event_ptr->gx_event_type)
    {
        case GX_EVENT_SHOW:
            gx_prompt_text_set(&main_window->homeWindow_uartPrompt, "Ready");
            return gx_window_event_process(window, event_ptr);

        case GX_SIGNAL(ID_CLEAR_BTN, GX_EVENT_CLICKED):
            gx_prompt_text_set(&main_window->homeWindow_uartPrompt, "PRESSED");
            return GX_SUCCESS;

        default:
            /* Important: Call the default window event handler for all other events */
            return gx_window_event_process(window, event_ptr);
    }
}