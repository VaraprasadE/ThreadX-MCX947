/*
 * Copyright 2016-2026 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file    threadX_GUIXUI.c
 * @brief   Application entry point.
 */
#include <stdio.h>
#include <stdbool.h>

#include "fsl_device_registers.h"
#include "fsl_debug_console.h"
#include "app.h"
#include "board.h"
#include "tx_api.h"
#include "gx_api.h"
#include "threadX_GUIX_resources.h"
#include "threadX_GUIX_specifications.h"
#include "handler.h"
#include "ra8889_spi_driver.h"

/* Define the thread control block and stack */
TX_THREAD   demo_thread;
ULONG       demo_thread_stack[6144U / sizeof(ULONG)];
GX_WINDOW_ROOT *root_window;

/* Replace this with your board-specific display driver setup function. */
extern UINT board_graphics_driver_setup_565rgb(GX_DISPLAY *display);

/* This is the entry point for your GUIX Thread */
VOID demo_thread_entry(ULONG thread_input)
{
    (void)thread_input;

    gx_system_initialize();

    gx_studio_display_configure(HOME,
                                board_graphics_driver_setup_565rgb,
                                LANGUAGE_ENGLISH,
                                HOME_THEME_CLASSIC,
                                &root_window);

    GX_WIDGET *home_window = GX_NULL;
    gx_studio_named_widget_create("homeWindow", (GX_WIDGET *)root_window, &home_window);
    gx_widget_event_process_set(home_window,
                                (UINT (*)(GX_WIDGET *, GX_EVENT *))main_window_event_handler);

    gx_widget_show(root_window);
    gx_system_start();
}

/* This function is called by ThreadX to define application threads */
VOID tx_application_define(void *first_unused_memory)
{
    UINT status;

    (void)first_unused_memory;

    status = tx_thread_create(&demo_thread,
                     "GUIX Demo Thread",
                     demo_thread_entry, 0,
                     demo_thread_stack, sizeof(demo_thread_stack),
                     1, 1, TX_NO_TIME_SLICE, TX_AUTO_START);
    if (status != TX_SUCCESS)
    {
        PRINTF("Failed to create GUIX demo thread: %u\r\n", (unsigned int)status);
    }
}

int main(void)
{
    /* Init board hardware. */
    BOARD_InitHardware();

    PRINTF("Hello World\r\n");

    /* Enter the ThreadX kernel (this starts the RTOS and calls tx_application_define) */
    tx_kernel_enter();

    return 0;
}
