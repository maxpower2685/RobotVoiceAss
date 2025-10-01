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
	if (appVoiceQueue == NULL) {
		ESP_LOGE(TAG, "Failed to create queue");
		return false;
	}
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

}

/*==============================================================================
 End of sections template
==============================================================================*/

// ...existing code...
/*! @} */ /* end of defgroup app_task */
/*! @} */ /* end of addtogroup components */