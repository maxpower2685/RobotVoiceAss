/*!
 * @file    app_task.h
 * @brief   Public API for the APPLICATION task.
 *
 * @author  Massimo Conti
 * @date    2025-10-01
 * @version 1.0
 *
 * @copyright
 * SPDX-License-Identifier: MIT
 * (c) 2025 Your Organization
 *
 * @note
 * Platform: ESP32 (ESP-IDF), FreeRTOS
 *
 * @addtogroup components
 * @{
 * @defgroup app_task APPLICATION task
 * @brief APPLICATION task public interface
 * @{
 */

#ifndef APP_TASK_H
#define APP_TASK_H

#ifdef __cplusplus
extern "C" {
#endif

/*==============================================================================
 1. Includes
==============================================================================*/
/**
 * @brief Public include section for types and dependencies used in the API.
 *
 * Include only what callers of the API need.
 */
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"

/*==============================================================================
 2. External defines
==============================================================================*/
/**
 * @brief Public defines and convenience macros.
 *
 * These macros are part of the public API and can be used by callers.
 */

/**
 * @brief Default stack size for the APPLICATION task (example).
 */
#define APP_TASK_STACK_SIZE    (100U)

/**
 * @brief Default priority for the APPLICATION task (example).
 */
#define APP_TASK_PRIORITY      (5U)

/**
 * @brief Default name for the task (example).
 */
#define APP_TASK_NAME          "app_task"

/*==============================================================================
 3. External Typedefs
==============================================================================*/
/**
 * @brief Public typedefs used by callers of the ROS task module.
 */

/**
 * @brief Configuration structure for starting the ROS task.
 */


/**
 * @brief Opaque handle type for the ROS task (if needed).
 *
 * Example: users can store this handle to control the task lifecycle.
 */


/*==============================================================================
 4. Global variables
==============================================================================*/
/**
 * @brief Global variables visible to other modules (declare as extern here).
 *
 * Keep global variables to a minimum; prefer accessors when possible.
 */

/**
 * @brief Example global state variable (defined in ros_task.c).
 */

/*==============================================================================
 5. Global function prototypes
==============================================================================*/
/**
 * @brief Public function prototypes for controlling/using the ROS task.
 */

/**
 * @brief Entry function for the APPLICATION task.
 *
 * This is the task entry point; it is also callable directly if needed.
 *
 * @param[in] arg User-specified argument (can be NULL).
 */
void AppTask(void *arg);

/**
 * @brief APPLICATION task init.
 *
 * Initialization of task and data used by the task.
 *
 * @note This function is implemented here; its prototype must be in the public header.
 */
void AppTaskInit(void);


#ifdef __cplusplus
}
#endif

#endif /* APP_TASK_H */

/*! @} */ /* end of defgroup ros_task */
/*! @} */ /* end of addtogroup components */