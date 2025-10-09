/*!
 * @file    app_task.c
 * @brief   Brief description of this source file (what the ROS task does).
 *
 * @author  Massimo Conti
 * @date    2025-10-01
 * @version 1.0
 *
 * @copyright
 * SPDX-License-Identifier: MIT
 * (c) 2025 Your Organization
 *
 * @details
 * Detailed description of the module:
 * - manage the application logic
 * - receive the commands from microphone (via TensorFlow Lite Micro)
 * - manages the received commands and sends appropriate messages via ros_task
 *
 * @note
 * Platform: ESP32 (ESP-IDF), FreeRTOS
 *
 * @remarks
 * Any additional remarks such as configuration options, expected runtime behavior,
 * known limitations, or required initialization sequence.
 *
 * @todo
 * - TODO item 1
 * - TODO item 2
 *
 * @addtogroup components
 * @{
 * @defgroup app_task APPLICATION task
 * @brief APPLICATION task handling 
 * @{
 */

/*==============================================================================
 1. Includes
==============================================================================*/
/**
 * @brief Include section - list all headers required by this source file.
 *
 * Example:
 * - public API header(s) (app_task.h) contain external prototypes and types
 * - platform headers (FreeRTOS, ESP-IDF)
 */
#include "app_task.h"        /* Public header: external prototypes are declared here */
#include "ros_task.h"
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include "esp_log.h"
#include "esp_system.h"
#include "sdkconfig.h"

/*==============================================================================
 2. Internal defines
==============================================================================*/
/**
 * @brief Internal defines and convenience macros.
 *
 * These macros are local to this translation unit.
 */

 /**
 * @brief Default stack size for the APPLICATION task (example).
 */
#define APP_TASK_STACK_SIZE    (2048)

/**
 * @brief Default priority for the APPLICATION task (example).
 */
#define APP_TASK_PRIORITY      (5U)

/**
 * @brief Default name for the task (example).
 */
#define APP_TASK_NAME          "app_task"

#define APP_WAIT_QUEUE 50 /* ms, normal wait time for the queue */

/*==============================================================================
 3. Internal Typedefs
==============================================================================*/
/**
 * @brief Internal typedefs used only in this .c file.
 *
 * Example: internal state structure for the ROS task.
 */

/*==============================================================================
 4. Global variables
==============================================================================*/
/**
 * @brief Global variables visible across the program.
 *
 * Prototypes for functions manipulating these globals should be in headers.
 */
/**
 * @brief Example global state variable (externally visible).
 *
 * Note: keep globals to a minimum.
 */

/*==============================================================================
 5. Internal variables
==============================================================================*/
static QueueHandle_t appVoiceQueue = NULL;

/*==============================================================================
 6. Internal function prototypes
==============================================================================*/
/**
 * @brief Declarations of static (internal) functions used in this file.
 */


/**
 * @brief Internal processing function executed by the task loop.
 *
 * @param[in] ctx Pointer to the internal context.
 */


/*==============================================================================
 7. Internal functions
==============================================================================*/
/**
 * @brief Perform low-level initialization for the ROS task.
 *
 * Detailed description:
 * - configure hardware or middleware resources
 * - allocate internal buffers if needed
 *
 * @return 0 on success, negative on error
 */


/**
 * @brief Internal processing function executed by the task loop.
 *
 * @param[in] ctx Pointer to the internal context.
 */

/*==============================================================================
 8. External functions
==============================================================================*/

/**
 * @brief APPLICATION task init.
 *
 * Initialization of task and data used by the task.
 *
 * @note This function is implemented here; its prototype must be in the public header.
 */
void AppTaskInit(void)
{
	/* Queue holds up to 2 messages of type queue_msg_t */
	appVoiceQueue = xQueueCreate(1, 1);

	/* Per il task MicroROS (Task 2) */
	xTaskCreatePinnedToCore(
		(TaskFunction_t)&AppTask,       /* Nome della funzione del task */
		APP_TASK_NAME,      /* Nome del task */
		APP_TASK_STACK_SIZE,      /* Dimensione dello stack */
		NULL,                /* Parametri del task */
		APP_TASK_PRIORITY,        /* Priorità del task */
		NULL,    /* Puntatore all'handle del task */
		0                    /* PIN TO CORE 0 */
	);
}


/**
 * @brief APPLICATION task entry function.
 *
 * This is the global function that should be referenced from other modules
 * (prototype lives in app_task.h). It will create/init the APPLICATION task and run
 * the processing loop.
 *
 * @note This function is implemented here; its prototype must be in the public header.
 */
void AppTask(void *arg)
{
	uint8_t recv;
	voice_ass_msg__msg__VoiceAssMsg msg;
	QueueHandle_t locToSend;

	locToSend = RosGetQueue();

	while(1)
	{
		if (xQueueReceive(appVoiceQueue, &recv, pdMS_TO_TICKS(APP_WAIT_QUEUE)) == pdPASS)
		{
			msg.voice_cmd = recv;
			xQueueSend(locToSend, &msg, pdMS_TO_TICKS(APP_WAIT_QUEUE));
		}
	}
}

/**
 * @brief Get the queue handle used to send messages to the application task.
 *
 * @return QueueHandle_t Handle to the message queue.
 */
QueueHandle_t AppGetQueue(void)
{
    return appVoiceQueue;
}

/*==============================================================================
 End of sections template
==============================================================================*/

// ...existing code...
/*! @} */ /* end of defgroup app_task */
/*! @} */ /* end of addtogroup components */