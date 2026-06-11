#include <stdio.h>
#include "tx_api.h"
#include "gx_api.h"

/* Include your generated resource and specification headers */
#include "threadX_GUIX_resources.h"
#include "threadX_GUIX_specifications.h"
#include "handler.h"


/* Define the thread control block and stack */
TX_THREAD   demo_thread;
UCHAR       demo_thread_stack[4096];
GX_WINDOW_ROOT *root_window;

/* Prototype for the Win32 display driver you located earlier */
extern UINT win32_graphics_driver_setup_565rgb(GX_DISPLAY *display);

/* This is the entry point for your GUIX Thread */
VOID demo_thread_entry(ULONG thread_input)
{
    (void)thread_input;
    /* 1. Initialize the GUIX library */
    gx_system_initialize();

    /* 2. Configure the main display using the Win32 driver */
    gx_studio_display_configure(HOME,                          /* Display index from generated resources */
                                win32_graphics_driver_setup_565rgb, /* Win32 Driver */
                                LANGUAGE_ENGLISH,           /* Language to install */
                                HOME_THEME_CLASSIC,         /* Theme to install */
                                &root_window);              /* Root window pointer */

    /* 3. Create your designed screen and attach it to the root window */
    GX_WIDGET *home_window = GX_NULL;
    gx_studio_named_widget_create("homeWindow", (GX_WIDGET *) root_window, &home_window);
    gx_widget_event_process_set(home_window,
                                (UINT (*)(GX_WIDGET *, GX_EVENT *))main_window_event_handler);

    /* 4. Show the root window to make it visible */
    gx_widget_show(root_window);

    /* 5. Start the GUIX event processing loop */
    gx_system_start();
}

/* This function is called by ThreadX to define application threads */
VOID tx_application_define(void *first_unused_memory)
{
    (void)first_unused_memory;
    tx_thread_create(&demo_thread,
                     "GUIX Demo Thread",
                     demo_thread_entry, 0,
                     demo_thread_stack, sizeof(demo_thread_stack),
                     1, 1, TX_NO_TIME_SLICE, TX_AUTO_START);
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    /* Enter the ThreadX kernel (this starts the RTOS and calls tx_application_define) */
    tx_kernel_enter();
    return(0);
}