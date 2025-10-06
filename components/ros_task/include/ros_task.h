/*!
 * @file    ros_task.h
 * @brief   Public API for the ROS task.
 *
 * @author  Your Name
 * @date    2025-09-28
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
 * @defgroup ros_task ROS task
 * @brief ROS task public interface
 * @{
 */

#ifndef ROS_TASK_H
#define ROS_TASK_H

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
#include <stdint.h>
#include <stddef.h>
#include "freertos/FreeRTOS.h"   /**< Optional: only if API uses RTOS types */
#include "freertos/task.h"       /**< Optional: for task function prototype */
#include "freertos/queue.h"  /**< Optional: for queue types */
#include "voice_ass_msg/msg/voice_ass_msg.h"
/*==============================================================================
 2. External defines
==============================================================================*/
/**
 * @brief Public defines and convenience macros.
 *
 * These macros are part of the public API and can be used by callers.
 */



/*==============================================================================
 3. External Typedefs
==============================================================================*/
/**
 * @brief Public typedefs used by callers of the ROS task module.
 */

/**
 * @brief Configuration structure for starting the ROS task.
 */
//typedef struct
//{
//    uint32_t stack_size;   /**< Task stack size in bytes; use ROS_TASK_STACK_SIZE by default */
//    uint32_t priority;     /**< Task priority; use ROS_TASK_PRIORITY by default */
//    const char *name;      /**< Task name; use ROS_TASK_NAME by default */
//} ros_task_config_t;

/**
 * @brief Opaque handle type for the ROS task (if needed).
 *
 * Example: users can store this handle to control the task lifecycle.
 */
/*typedef void * ros_task_handle_t;*/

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
/*extern int g_system_state;*/

/*==============================================================================
 5. Global function prototypes
==============================================================================*/
/**
 * @brief Public function prototypes for controlling/using the ROS task.
 */

/**
 * @brief Entry function for the ROS task.
 *
 * This is the task entry point; it is also callable directly if needed.
 *
 * @param[in] arg User-specified argument (can be NULL).
 */
void RosTask(void *arg);

/**
 * @brief ROS task init function.
 *
 * Initialize the ROS task.
 *
 * @note This function is implemented here; its prototype must be in the public header.
 */
void RosTaskInit(void);

/**
 * @brief Get the queue handle used to send messages to the ROS task.
 *
 * @return QueueHandle_t Handle to the message queue.
 */
QueueHandle_t RosGetQueue(void);


#ifdef __cplusplus
}
#endif

#endif /* ROS_TASK_H */

/*! @} */ /* end of defgroup ros_task */
/*! @} */ /* end of addtogroup components */