/*
 * Copyright (c) 2013 - 2015, Freescale Semiconductor, Inc.
 * Copyright 2016-2017, 2024 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_device_registers.h"
#include "fsl_debug_console.h"
#include "board.h"
#include "app.h"
#include "tx_api.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

#define THREAD_STACK_SIZE 1024U

/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/

static TX_THREAD thread_one;
static TX_THREAD thread_two;
static TX_MUTEX counter_mutex;

static ULONG thread_one_stack[THREAD_STACK_SIZE / sizeof(ULONG)];
static ULONG thread_two_stack[THREAD_STACK_SIZE / sizeof(ULONG)];

static ULONG shared_counter = 0U;

/*******************************************************************************
 * Prototypes
 ******************************************************************************/

static void thread_entry(ULONG thread_input);

VOID tx_application_define(VOID *first_unused_memory);

/*******************************************************************************
 * Code
 ******************************************************************************/

static void thread_entry(ULONG thread_input)
{
    for (;;)
    {
        tx_mutex_get(&counter_mutex, TX_WAIT_FOREVER);
        shared_counter++;
        PRINTF("Thread %u: shared_counter = %u\r\n", (unsigned int)thread_input, (unsigned int)shared_counter);
        tx_mutex_put(&counter_mutex);

        tx_thread_sleep(TX_TIMER_TICKS_PER_SECOND / 2U);
    }
}

VOID tx_application_define(VOID *first_unused_memory)
{
    TX_PARAMETER_NOT_USED(first_unused_memory);

    tx_mutex_create(&counter_mutex, "counter_mutex", TX_INHERIT);

    tx_thread_create(&thread_one,
                     "thread_one",
                     thread_entry,
                     1,
                     thread_one_stack,
                     sizeof(thread_one_stack),
                     4,
                     4,
                     TX_NO_TIME_SLICE,
                     TX_AUTO_START);

    tx_thread_create(&thread_two,
                     "thread_two",
                     thread_entry,
                     2,
                     thread_two_stack,
                     sizeof(thread_two_stack),
                     5,
                     5,
                     TX_NO_TIME_SLICE,
                     TX_AUTO_START);
}

/*!
 * @brief Main function
 */
int main(void)
{
    /* Init board hardware. */
    BOARD_InitHardware();

    PRINTF("Starting ThreadX demo\r\n");

    tx_kernel_enter();

    return 0;
}
