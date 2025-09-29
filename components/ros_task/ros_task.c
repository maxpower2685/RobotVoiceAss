/*!
 * @file    ros_task.c
 * @brief   Brief description of this source file (what the ROS task does).
 *
 * @author  Your Name
 * @date    2025-09-28
 * @version 1.0
 *
 * @copyright
 * SPDX-License-Identifier: MIT
 * (c) 2025 Your Organization
 *
 * @details
 * Detailed description of the module:
 * - responsibilities
 * - how it interacts with other components (e.g. ROS node handle, publishers, subscribers)
 * - threading/FreeRTOS behavior, priorities, stack requirements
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
 * @defgroup ros_task ROS task
 * @brief ROS task handling and communication
 * @{
 */

/*==============================================================================
 1. Includes
==============================================================================*/
/**
 * @brief Include section - list all headers required by this source file.
 *
 * Example:
 * - public API header(s) (ros_task.h) contain external prototypes and types
 * - platform headers (FreeRTOS, ESP-IDF)
 */
#include "ros_task.h"        /* Public header: external prototypes are declared here */
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_system.h"
#include "sdkconfig.h"
#include "uros_network_interfaces.h"
#include "rcl/rcl.h"
#include "rcl/error_handling.h"
#include "std_msgs/msg/int32.h"
#include "voice_ass_msg/msg/voice_ass_msg.h"
#include "rclc/rclc.h"
#include "rclc/executor.h"
#ifdef CONFIG_MICRO_ROS_ESP_XRCE_DDS_MIDDLEWARE
#include <rmw_microros/rmw_microros.h>
#endif
/*==============================================================================
 2. Internal defines
==============================================================================*/
/**
 * @brief Internal defines and convenience macros.
 *
 * These macros are local to this translation unit.
 */
#define RCCHECK(fn) { rcl_ret_t temp_rc = fn; if((temp_rc != RCL_RET_OK)){printf("Failed status on line %d: %d. Aborting.\n",__LINE__,(int)temp_rc);vTaskDelete(NULL);}}
#define RCSOFTCHECK(fn) { rcl_ret_t temp_rc = fn; if((temp_rc != RCL_RET_OK)){printf("Failed status on line %d: %d. Continuing.\n",__LINE__,(int)temp_rc);}}

/*==============================================================================
 3. Internal Typedefs
==============================================================================*/
/**
 * @brief Internal typedefs used only in this .c file.
 *
 * Example: internal state structure for the ROS task.
 */
typedef struct
{
    int initialized;   /**< Non-zero when initialized */
    uint32_t counter;  /**< Internal counter */
} ros_task_internal_t;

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
int g_system_state = 0;

rcl_publisher_t publisher;
rcl_subscription_t subscriber;
std_msgs__msg__Int32 send_msg;
std_msgs__msg__Int32 recv_msg;
voice_ass_msg__msg__VoiceAssMsg voice_msg;

/*==============================================================================
 5. Internal variables
==============================================================================*/
/**
 * @brief Static/internal variables (translation-unit scope).
 */
static ros_task_internal_t s_ros_task_ctx = {
    .initialized = 0,
    .counter = 0
};

/*==============================================================================
 6. Internal function prototypes
==============================================================================*/
/**
 * @brief Declarations of static (internal) functions used in this file.
 */

/**
 * @brief Perform low-level initialization for the ROS task.
 *
 * @return 0 on success, negative error code on failure.
 */
static int prv_ros_init(void);

/**
 * @brief Internal processing function executed by the task loop.
 *
 * @param[in] ctx Pointer to the internal context.
 */
static void prv_ros_process(ros_task_internal_t *ctx);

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
static int prv_ros_init(void)
{
    /* ...implementation (placeholder) ... */
    s_ros_task_ctx.initialized = 1;
    s_ros_task_ctx.counter = 0;
    return 0;
}

/**
 * @brief Internal processing function executed by the task loop.
 *
 * @param[in] ctx Pointer to the internal context.
 */
static void prv_ros_process(ros_task_internal_t *ctx)
{
    /* ...implementation (placeholder) ... */
    ctx->counter++;
    /* Example: poll buffers, publish/subscribe handling, etc. */
}

/*==============================================================================
 8. External functions
==============================================================================*/

void timer_callback(rcl_timer_t * timer, int64_t last_call_time)
{
	(void) last_call_time;
	static int count = 0;
	
	uint8_t message[14] = {
		voice_ass_msg__msg__VoiceAssMsg__VOI_UNKNOWN,
		voice_ass_msg__msg__VoiceAssMsg__VOI_SILENCE,
		voice_ass_msg__msg__VoiceAssMsg__VOI_ACCENDI,
		voice_ass_msg__msg__VoiceAssMsg__VOI_AVANTI ,
		voice_ass_msg__msg__VoiceAssMsg__VOI_DESTRA,
		voice_ass_msg__msg__VoiceAssMsg__VOI_FERMA,
		voice_ass_msg__msg__VoiceAssMsg__VOI_INDIETRO,
		voice_ass_msg__msg__VoiceAssMsg__VOI_LENTO ,
		voice_ass_msg__msg__VoiceAssMsg__VOI_NORMALE,
		voice_ass_msg__msg__VoiceAssMsg__VOI_RUOTA,
		voice_ass_msg__msg__VoiceAssMsg__VOI_SINISTRA,
		voice_ass_msg__msg__VoiceAssMsg__VOI_SPEGNI,
		voice_ass_msg__msg__VoiceAssMsg__VOI_TRASLA,
		voice_ass_msg__msg__VoiceAssMsg__VOI_VELOCE
	};

	if (timer != NULL) 
	{
		voice_msg.voice_command = message[count];
		RCSOFTCHECK(rcl_publish(&publisher, &voice_msg, NULL));
		printf("Sent: %d\n",  (int) message[count]);
		count++;
		if(count >= 14)
		{
			count = 0;
		}
	}
}

void subscription_callback(const void * msgin)
{
	const std_msgs__msg__Int32 * msg = (const std_msgs__msg__Int32 *)msgin;
	printf("Received: %d\n",  (int)  msg->data);
}



/**
 * @brief ROS task entry function.
 *
 * This is the global function that should be referenced from other modules
 * (prototype lives in ros_task.h). It will create/init the ROS task and run
 * the processing loop.
 *
 * @note This function is implemented here; its prototype must be in the public header.
 */
void RosTask(void *arg)
{
	rcl_allocator_t allocator;
    rclc_support_t support;
	rcl_init_options_t init_options;
	rmw_init_options_t * rmw_options;
	rcl_node_t node;
	rcl_timer_t timer;
	rclc_executor_t executor;

  #if defined(CONFIG_MICRO_ROS_ESP_NETIF_WLAN) || defined(CONFIG_MICRO_ROS_ESP_NETIF_ENET)
    // 1. Inizializzazione Rete (non garantisce che l'IP sia assegnato, ma è il primo passo)
    ESP_ERROR_CHECK(uros_network_interface_initialize());
	vTaskDelay(pdMS_TO_TICKS(500)); /* wait 500ms */
#endif

    allocator = rcl_get_default_allocator();

    /* 2. Create init_options. (Non usare RCCHECK qui, la connessione potrebbe fallire) */
    init_options = rcl_get_zero_initialized_init_options();
    if (rcl_init_options_init(&init_options, allocator) != RCL_RET_OK) {
        printf("Failed to init options.\n");
        vTaskDelete(NULL);
    }

#ifdef CONFIG_MICRO_ROS_ESP_XRCE_DDS_MIDDLEWARE
    rmw_options = rcl_init_options_get_rmw_init_options(&init_options);

    /* 3. Static Agent IP (IMPOSTATO QUI PRIMA DEL PING) */
    if (rmw_uros_options_set_udp_address(CONFIG_MICRO_ROS_AGENT_IP, CONFIG_MICRO_ROS_AGENT_PORT, rmw_options) != RCL_RET_OK) {
        printf("Failed to set UDP address.\n");
        vTaskDelete(NULL);
    }
#endif

    // 4. LOOP DI ATTESA DELL'AGENTE (Questo è il blocco corretto)
   // printf("ROS Task: Waiting for MicroROS Agent to be available...\n");
   // do {
        // Attende 1 secondo
   //     vTaskDelay(pdMS_TO_TICKS(1000));

        // Il ping usa le 'init_options' che ora contengono l'indirizzo IP
   // } while (rmw_uros_ping_agent(100, 1) != RMW_RET_OK);

    //printf("ROS Task: Agent is reachable. Proceeding with setup.\n");

    /* 5. Setup support structure. (Questo è il vero punto di rottura per la memoria)
     La macro RCCHECK qui terminerà il task in caso di fallimento dell'allocazione. */
    RCCHECK(rclc_support_init_with_options(&support, 0, NULL, &init_options, &allocator));

	/* Create node. */
	node = rcl_get_zero_initialized_node();
	RCCHECK(rclc_node_init_default(&node, "voice_commands", "", &support));

	/* Create publisher. */
	RCCHECK(rclc_publisher_init_default(
		&publisher,
		&node,
		ROSIDL_GET_MSG_TYPE_SUPPORT(voice_ass_msg, msg, VoiceAssMsg),
		"voice_cmd_pub"));

	/* Create subscriber. */
	RCCHECK(rclc_subscription_init_default(
		&subscriber,
		&node,
		ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Int32),
		"int32_subscriber"));

	/* Create timer. */
	timer = rcl_get_zero_initialized_timer();
	const unsigned int timer_timeout = 1000;
	RCCHECK(rclc_timer_init_default2(
		&timer,
		&support,
		RCL_MS_TO_NS(timer_timeout),
		timer_callback,
		true));

	/* Create executor. */
	executor = rclc_executor_get_zero_initialized_executor();
	RCCHECK(rclc_executor_init(&executor, &support.context, 2, &allocator));
	unsigned int rcl_wait_timeout = 1000;   // in ms
	RCCHECK(rclc_executor_set_timeout(&executor, RCL_MS_TO_NS(rcl_wait_timeout)));

	/* Add timer and subscriber to executor. */
	RCCHECK(rclc_executor_add_timer(&executor, &timer));
	RCCHECK(rclc_executor_add_subscription(&executor, &subscriber, &recv_msg, &subscription_callback, ON_NEW_DATA));

	/* Spin forever. */
	send_msg.data = 0;
	while(1){
		rclc_executor_spin_some(&executor, RCL_MS_TO_NS(100));
		usleep(100000);
	}

	/* Free resources. */
	RCCHECK(rcl_subscription_fini(&subscriber, &node));
	RCCHECK(rcl_publisher_fini(&publisher, &node));
	RCCHECK(rcl_node_fini(&node));

  	vTaskDelete(NULL);
}

/*==============================================================================
 End of sections template
==============================================================================*/

// ...existing code...
/*! @} */ /* end of defgroup ros_task */
/*! @} */ /* end of addtogroup components */