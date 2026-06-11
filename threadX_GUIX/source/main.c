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
TX_THREAD   debug_thread;
ULONG       debug_thread_stack[2048U / sizeof(ULONG)];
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

static const char *thread_state_name(UINT state)
{
    switch (state)
    {
        case TX_READY: return "READY";
        case TX_COMPLETED: return "COMPLETED";
        case TX_TERMINATED: return "TERMINATED";
        case TX_SUSPENDED: return "SUSPENDED";
        case TX_SLEEP: return "SLEEP";
        case TX_QUEUE_SUSP: return "QUEUE_SUSP";
        case TX_SEMAPHORE_SUSP: return "SEMAPHORE_SUSP";
        case TX_MUTEX_SUSP: return "MUTEX_SUSP";
        default: return "UNKNOWN";
    }
}

VOID debug_thread_entry(ULONG thread_input)
{
    (void)thread_input;

    while (1)
    {
        CHAR *thread_name = GX_NULL;
        UINT thread_state = 0;
        ULONG run_count = 0;
        TX_THREAD *next_thread = GX_NULL;

        if (tx_thread_info_get(&demo_thread,
                               &thread_name,
                               &thread_state,
                               &run_count,
                               GX_NULL,
                               GX_NULL,
                               GX_NULL,
                               &next_thread,
                               GX_NULL) == TX_SUCCESS)
        {
            PRINTF("GUIX thread '%s' state=%s run_count=%lu next=%p\r\n",
                   thread_name,
                   thread_state_name(thread_state),
                   run_count,
                   (void *)next_thread);
        }
        else
        {
            PRINTF("Failed to query GUIX thread info\r\n");
        }

        tx_thread_sleep(TX_TIMER_TICKS_PER_SECOND * 2u);
    }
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

    status = tx_thread_create(&debug_thread,
                     "Debug Thread",
                     debug_thread_entry, 0,
                     debug_thread_stack, sizeof(debug_thread_stack),
                     5, 5, TX_NO_TIME_SLICE, TX_AUTO_START);
    if (status != TX_SUCCESS)
    {
        PRINTF("Failed to create debug thread: %u\r\n", (unsigned int)status);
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
