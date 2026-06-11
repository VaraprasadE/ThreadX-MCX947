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
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
#include "tx_api.h"
#include "gx_api.h"
#include "threadX_GUIX_resources.h"
#include "threadX_GUIX_specifications.h"
#include "handler.h"
#include "ra8889_spi_driver.h"

/* Define the thread control block and stack */
TX_THREAD   demo_thread;
UCHAR       demo_thread_stack[6144];
TX_THREAD   debug_thread;
UCHAR       debug_thread_stack[2048];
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

VOID uart_debug_thread_entry(ULONG thread_input)
{
    (void)thread_input;

    PRINTF("UART debug thread started\r\n");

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

        if (board_graphics_driver_is_spi_initialized())
        {
            uint8_t spi_status = ra8889_spi_read_status();
            PRINTF("RA8889 SPI status read: 0x%02X\r\n", spi_status);
        }
        else
        {
            PRINTF("RA8889 SPI not initialized yet\r\n");
        }

        tx_thread_sleep(100u);
    }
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

    tx_thread_create(&debug_thread,
                     "UART Debug Thread",
                     uart_debug_thread_entry, 0,
                     debug_thread_stack, sizeof(debug_thread_stack),
                     2, 2, TX_NO_TIME_SLICE, TX_AUTO_START);
}

int main(void)
{
    /* Init board hardware. */
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();
#ifndef BOARD_INIT_DEBUG_CONSOLE_PERIPHERAL
    /* Init FSL debug console. */
    BOARD_InitDebugConsole();
#endif

    PRINTF("Hello World\r\n");

    /* Enter the ThreadX kernel (this starts the RTOS and calls tx_application_define) */
    tx_kernel_enter();

    return 0;
}
