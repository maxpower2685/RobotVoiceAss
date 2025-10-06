/*!
 * @file    ros_task.c
 * @brief   Brief description of this source file (what the ROS task does).
 *
 * @author  Massimo Conti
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
#include "esp_log.h"
#include "esp_system.h"
#include "sdkconfig.h"
#include "uros_network_interfaces.h"
#include "rcl/rcl.h"
#include "rcl/error_handling.h"
#include "std_msgs/msg/int32.h"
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

#define ROS2_WAIT_TO_RETRY 2000 /* ms, waiting time before to retry */
#define ROS2_RCL_WAIT_TIME 1000 /* ms, maximum wait time for ROS2 actions */
#define ROS2_TASK_N_DELAY 50 /* ms, normal delay */
#define ROS2_WAIT_QUEUE 40 /* ms, normal wait time for the queue */
#define ROS2_MIN_TIME_MESSAGE 10 /* ms, minimum wait time for the message */

/**
 * @brief Default stack size for the ROS task (example).
 */
#define ROS_TASK_STACK_SIZE    (15000U)

/**
 * @brief Default priority for the ROS task (example).
 */
#define ROS_TASK_PRIORITY      (3U)

/**
 * @brief Default name for the task (example).
 */
#define ROS_TASK_NAME          "ros_task"

/*==============================================================================
 3. Internal Typedefs
==============================================================================*/
/**
 * @brief Typedef use to define the status of ROS2 communication.
 */
typedef enum
{
	ROS2_INIT = 0,
	ROS2_WAITING_AGENT,
	ROS2_SETUP,
	ROS2_RUNNING,
	ROS2_AGENT_DISCONNECTED
}e_Ros2Sts_t;

/**
 * @brief Typedef use to define the return values of ROS2 functions.
 */
typedef enum
{
	ROS2_OK = 0,
	ROS2_NOK
}e_Ros2Err_t;

/*==============================================================================
 4. Global variables
==============================================================================*/
/**
 * @brief Global variables visible across the program.
 *
 * Prototypes for functions manipulating these globals should be in headers.
 */
// rcl_subscription_t subscriber;
// rcl_publisher_t publisher;
// std_msgs__msg__Int32 send_msg;
// std_msgs__msg__Int32 recv_msg;


/*==============================================================================
 5. Internal variables
==============================================================================*/
/**
 * @brief Static/internal variables (translation-unit scope).
 */
static rcl_allocator_t ros2Allocator;
static rclc_support_t ros2Support;
static rcl_node_t ros2Node;
static rclc_executor_t ros2Executor;
static rcl_publisher_t ros2Publisher;
static QueueHandle_t ros2Queue = NULL;


/*==============================================================================
 6. Internal function prototypes
==============================================================================*/
/**
 * @brief Declarations of static (internal) functions used in this file.
 */

/**
 * @brief Initialize the microros communication
 *
 * @return e_Ros2Err_t, ROS2_OK on success, ROS2_NOK on failure.
 */
static e_Ros2Err_t Ros2MgmInit(void);

/**
 * @brief Run the microros communication
 *
 * @return e_Ros2Err_t, ROS2_OK on success, ROS2_NOK on failure.
 */
static e_Ros2Err_t Ros2MgmRun(void);

/**
 * @brief Setup the microros communication
 *
 * @return e_Ros2Err_t, ROS2_OK on success, ROS2_NOK on failure.
 */
static e_Ros2Err_t Ros2MgmSetup(void);

/**
 * @brief IDestroy the microros communication
 *
 * @return e_Ros2Err_t, ROS2_OK on success, ROS2_NOK on failure.
 */
static e_Ros2Err_t Ros2MgmAgentDisconnected(void);

/**
 * @brief Wait for the microros agent to be available
 *
 * @return e_Ros2Err_t, ROS2_OK on success, ROS2_NOK on failure.
 */
static e_Ros2Err_t Ros2MgmWaitAgent(void);

/**
 * @brief Perform the state machine of micro-ROS.
 *
 * @return void
 */
static void Ros2Mgm(void);

/*==============================================================================
 7. Internal functions
==============================================================================*/
/**
 * @brief Perform the state machine of micro-ROS.
 *
 * Detailed description:
 * - 
 * - 
 *
 * @return 
 */
static void Ros2Mgm(void)
{
	static e_Ros2Sts_t ros2_sts = ROS2_INIT;

	switch(ros2_sts)
	{
		case ROS2_INIT:
			/* Initialize micro-ROS communication */
			if(Ros2MgmInit() == ROS2_OK)
			{
				ros2_sts = ROS2_WAITING_AGENT;				
				vTaskDelay(pdMS_TO_TICKS(ROS2_TASK_N_DELAY)); /* Normal delay */
			}
			else
			{
				ros2_sts = ROS2_INIT;
				vTaskDelay(pdMS_TO_TICKS(ROS2_WAIT_TO_RETRY)); /* Wait 2 seconds before retrying */
			}
			break;

		case ROS2_WAITING_AGENT:
			/* Check for agent availability */
			if(Ros2MgmWaitAgent() == ROS2_OK)
			{
				ros2_sts = ROS2_SETUP;
				vTaskDelay(pdMS_TO_TICKS(ROS2_TASK_N_DELAY)); /* Normal delay */
			}
			else
			{
				ros2_sts = ROS2_WAITING_AGENT;
				vTaskDelay(pdMS_TO_TICKS(ROS2_WAIT_TO_RETRY)); /* Wait 2 seconds before retrying */
			}
			break;

		case ROS2_SETUP:
			/* Agent is available, try to connect */
			if(Ros2MgmSetup() == ROS2_OK)
			{
				ros2_sts = ROS2_RUNNING;
				vTaskDelay(pdMS_TO_TICKS(ROS2_TASK_N_DELAY)); /* Normal delay */
			}
			else
			{
				ros2_sts = ROS2_WAITING_AGENT;
				vTaskDelay(pdMS_TO_TICKS(ROS2_WAIT_TO_RETRY)); /* Wait 2 seconds before retrying */
			}
			break;

		case ROS2_RUNNING:
			/* Normal operation */
			if(Ros2MgmRun() == ROS2_OK)
			{
				ros2_sts = ROS2_RUNNING;
				/* the delay of the task is managed inside Ros2MgmRun*/
			}
			else
			{
				ros2_sts = ROS2_AGENT_DISCONNECTED;
				vTaskDelay(pdMS_TO_TICKS(ROS2_TASK_N_DELAY)); /* Normal delay */
			}
			break;

		case ROS2_AGENT_DISCONNECTED:
			/* Handle disconnection */
			if(Ros2MgmAgentDisconnected() == ROS2_OK)
			{
				ros2_sts = ROS2_WAITING_AGENT;
				vTaskDelay(pdMS_TO_TICKS(ROS2_TASK_N_DELAY)); /* Normal delay */
			}
			else
			{
				ros2_sts = ROS2_INIT;
				vTaskDelay(pdMS_TO_TICKS(ROS2_WAIT_TO_RETRY)); /* Wait 2 seconds before retrying */
			}
			break;

		default:
			ros2_sts = ROS2_AGENT_DISCONNECTED;
			break;
	}
}

/**
 * @brief Initialize the microros communication
 * 
 * Detailed description:
 * - Initialize the micro-ROS communication stack.
 * - Handle network interface initialization.
 */
static e_Ros2Err_t Ros2MgmInit(void)
{
	e_Ros2Err_t locRet = ROS2_OK;

  #if defined(CONFIG_MICRO_ROS_ESP_NETIF_WLAN) || defined(CONFIG_MICRO_ROS_ESP_NETIF_ENET)
    /* 1. Inizializzazione Rete (non garantisce che l'IP sia assegnato, ma è il primo passo) */
    ESP_ERROR_CHECK(uros_network_interface_initialize());
	vTaskDelay(pdMS_TO_TICKS(500)); /* wait 500ms */
#endif  

	return locRet;
}

/**
 * @brief Run the microros communication
 *
 * @return e_Ros2Err_t, ROS2_OK on success, ROS2_NOK on failure.
 */
static e_Ros2Err_t Ros2MgmRun(void)
{
	e_Ros2Err_t locRet = ROS2_OK;
	static voice_ass_msg__msg__VoiceAssMsg voice_msg = {0, 0, 0, 0};

	/* Normal operation code here (e.g., publish/subscribe messages) */
	if (xQueueReceive(ros2Queue, &voice_msg, pdMS_TO_TICKS(ROS2_WAIT_QUEUE)) == pdPASS) 
	{
		/* Message received successfully */
	}

	/* Publish the message if received */
    if((rcl_publish(&ros2Publisher, &voice_msg, NULL) != RCL_RET_OK))
	{
		locRet = ROS2_NOK;
	}

	vTaskDelay(pdMS_TO_TICKS(ROS2_MIN_TIME_MESSAGE)); /* wait 10ms */

	return locRet;
}

/**
 * @brief Setup the microros communication
 *
 * @return e_Ros2Err_t, ROS2_OK on success, ROS2_NOK on failure.
 */
static e_Ros2Err_t Ros2MgmSetup(void)
{
	e_Ros2Err_t locRet = ROS2_OK;	
	rcl_ret_t temp_rc;

	/* Setup the micro-ROS communication (e.g., create nodes, publishers, subscribers) */
		/* Create node. */
	ros2Node = rcl_get_zero_initialized_node();
	temp_rc = rclc_node_init_default(&ros2Node, "voice_commands", "", &ros2Support);
	if((temp_rc != RCL_RET_OK))
	{
		printf("Failed status on line %d: %d. Aborting.\n",__LINE__,(int)temp_rc);
		locRet = ROS2_NOK;
	}

	/* Create publisher. */
	temp_rc = rclc_publisher_init_default(
		&ros2Publisher,
		&ros2Node,
		ROSIDL_GET_MSG_TYPE_SUPPORT(voice_ass_msg, msg, VoiceAssMsg),
		"voice_cmd_pub");
	if((temp_rc != RCL_RET_OK))
	{
		printf("Failed status on line %d: %d. Aborting.\n",__LINE__,(int)temp_rc);
		locRet = ROS2_NOK;
	}	


	/* Create executor. */
	ros2Executor = rclc_executor_get_zero_initialized_executor();
	temp_rc = rclc_executor_init(&ros2Executor, &ros2Support.context, 2, &ros2Allocator);
	if((temp_rc != RCL_RET_OK))
	{
		printf("Failed status on line %d: %d. Aborting.\n",__LINE__,(int)temp_rc);
		locRet = ROS2_NOK;
	}
	temp_rc = rclc_executor_set_timeout(&ros2Executor, RCL_MS_TO_NS(ROS2_RCL_WAIT_TIME));
	if((temp_rc != RCL_RET_OK))
	{
		printf("Failed status on line %d: %d. Aborting.\n",__LINE__,(int)temp_rc);
		locRet = ROS2_NOK;
	}

	return locRet;
}

/**
 * @brief IDestroy the microros communication
 *
 * @return e_Ros2Err_t, ROS2_OK on success, ROS2_NOK on failure.
 */
static e_Ros2Err_t Ros2MgmAgentDisconnected(void)
{
	e_Ros2Err_t locRet = ROS2_OK;

	/* Cleanup and reset any resources if needed */

	if (rcl_publisher_fini(&ros2Publisher, &ros2Node) != RCL_RET_OK) 
	{
        printf("Failed to fini publisher.\n");
		locRet = ROS2_NOK;
    }
    if (rclc_executor_fini(&ros2Executor) != RCL_RET_OK) 
	{
        printf("Failed to fini executor.\n");
		locRet = ROS2_NOK;
    }
    if (rcl_node_fini(&ros2Node) != RCL_RET_OK) 
	{
        printf("Failed to fini node.\n");
		locRet = ROS2_NOK;
    }
    if (rclc_support_fini(&ros2Support) != RCL_RET_OK) 
	{
        printf("Failed to fini support.\n");
		locRet = ROS2_NOK;
    }

	return locRet;
}

/**
 * @brief Wait for the microros agent to be available
 *
 * @return e_Ros2Err_t, ROS2_OK on success, ROS2_NOK on failure.
 */
static e_Ros2Err_t Ros2MgmWaitAgent(void)
{
	rcl_init_options_t init_options;
	rmw_init_options_t * rmw_options;
	e_Ros2Err_t locRet = ROS2_OK;
	int temp;

	ros2Allocator = rcl_get_default_allocator();

    /* 2. Create init_options. (Non usare RCCHECK qui, la connessione potrebbe fallire) */
    init_options = rcl_get_zero_initialized_init_options();
    if (rcl_init_options_init(&init_options, ros2Allocator) != RCL_RET_OK) 
	{
        printf("Failed to init options.\n");
		locRet = ROS2_NOK;
    }

#ifdef CONFIG_MICRO_ROS_ESP_XRCE_DDS_MIDDLEWARE
    rmw_options = rcl_init_options_get_rmw_init_options(&init_options);

    /* 3. Static Agent IP (IMPOSTATO QUI PRIMA DEL PING) */
    if (rmw_uros_options_set_udp_address(CONFIG_MICRO_ROS_AGENT_IP, CONFIG_MICRO_ROS_AGENT_PORT, rmw_options) != RCL_RET_OK) 
	{
        printf("Failed to set UDP address.\n");
		locRet = ROS2_NOK;
    }
#endif

    /* 4. Setup support structure. (Questo è il vero punto di rottura per la memoria)
     La macro RCCHECK qui terminerà il task in caso di fallimento dell'allocazione. */
	temp = (int)rclc_support_init_with_options(&ros2Support, 0, NULL, &init_options, &ros2Allocator);
	if((temp != RCL_RET_OK))
	{
		printf("Failed status on line %d: %d. Aborting.\n",__LINE__,(int)temp);
		locRet = ROS2_NOK;
	}

	/* Pulisci le opzioni dopo il tentativo, sia in caso di successo che di fallimento
    Non sono più necessarie dopo l'inizializzazione del supporto. */
    (void)rcl_init_options_fini(&init_options);

	return locRet;
}

/*==============================================================================
 8. External functions
==============================================================================*/

// void timer_callback(rcl_timer_t * timer, int64_t last_call_time)
// {
// 	(void) last_call_time;
// 	static int count = 0;
	
// 	uint8_t message[14] = {
// 		voice_ass_msg__msg__VoiceAssMsg__VOI_UNKNOWN,
// 		voice_ass_msg__msg__VoiceAssMsg__VOI_SILENCE,
// 		voice_ass_msg__msg__VoiceAssMsg__VOI_ACCENDI,
// 		voice_ass_msg__msg__VoiceAssMsg__VOI_AVANTI ,
// 		voice_ass_msg__msg__VoiceAssMsg__VOI_DESTRA,
// 		voice_ass_msg__msg__VoiceAssMsg__VOI_FERMA,
// 		voice_ass_msg__msg__VoiceAssMsg__VOI_INDIETRO,
// 		voice_ass_msg__msg__VoiceAssMsg__VOI_LENTO ,
// 		voice_ass_msg__msg__VoiceAssMsg__VOI_NORMALE,
// 		voice_ass_msg__msg__VoiceAssMsg__VOI_RUOTA,
// 		voice_ass_msg__msg__VoiceAssMsg__VOI_SINISTRA,
// 		voice_ass_msg__msg__VoiceAssMsg__VOI_SPEGNI,
// 		voice_ass_msg__msg__VoiceAssMsg__VOI_TRASLA,
// 		voice_ass_msg__msg__VoiceAssMsg__VOI_VELOCE
// 	};

// 	if (timer != NULL) 
// 	{
// 		voice_msg.voice_command = message[count];
// 		RCSOFTCHECK(rcl_publish(&publisher, &voice_msg, NULL));
// 		printf("Sent: %d\n",  (int) message[count]);
// 		count++;
// 		if(count >= 14)
// 		{
// 			count = 0;
// 		}
// 	}
// }

// void subscription_callback(const void * msgin)
// {
// 	const std_msgs__msg__Int32 * msg = (const std_msgs__msg__Int32 *)msgin;
// 	printf("Received: %d\n",  (int)  msg->data);
// }


/**
 * @brief ROS task init function.
 *
 * Initialize the ROS task.
 *
 * @note This function is implemented here; its prototype must be in the public header.
 */
void RosTaskInit(void)
{
	/* Per il task MicroROS (Task 2) */
	xTaskCreatePinnedToCore(
		(TaskFunction_t)&RosTask,       /* Nome della funzione del task */
		ROS_TASK_NAME,      /* Nome del task */
		ROS_TASK_STACK_SIZE,      /* Dimensione dello stack */
		NULL,                /* Parametri del task */
		ROS_TASK_PRIORITY,        /* Priorità del task */
		NULL,    /* Puntatore all'handle del task */
		0                    /* PIN TO CORE 0 */
	);

	/* Create the queue */
    ros2Queue = xQueueCreate(4, sizeof(voice_ass_msg__msg__VoiceAssMsg));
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
	while(1)
	{
		Ros2Mgm();
	}
// 	rcl_node_t node;
// 	rcl_timer_t timer;
// 	rclc_executor_t executor;

//   #if defined(CONFIG_MICRO_ROS_ESP_NETIF_WLAN) || defined(CONFIG_MICRO_ROS_ESP_NETIF_ENET)
//     /* 1. Inizializzazione Rete (non garantisce che l'IP sia assegnato, ma è il primo passo) */
//     ESP_ERROR_CHECK(uros_network_interface_initialize());
// 	vTaskDelay(pdMS_TO_TICKS(500)); /* wait 500ms */
// #endif

//     allocator = rcl_get_default_allocator();

//     /* 2. Create init_options. (Non usare RCCHECK qui, la connessione potrebbe fallire) */
//     init_options = rcl_get_zero_initialized_init_options();
//     if (rcl_init_options_init(&init_options, allocator) != RCL_RET_OK) 
// 	{
//         printf("Failed to init options.\n");
//         vTaskDelete(NULL);
//     }

// #ifdef CONFIG_MICRO_ROS_ESP_XRCE_DDS_MIDDLEWARE
//     rmw_options = rcl_init_options_get_rmw_init_options(&init_options);

//     /* 3. Static Agent IP (IMPOSTATO QUI PRIMA DEL PING) */
//     if (rmw_uros_options_set_udp_address(CONFIG_MICRO_ROS_AGENT_IP, CONFIG_MICRO_ROS_AGENT_PORT, rmw_options) != RCL_RET_OK) 
// 	{
//         printf("Failed to set UDP address.\n");
//         vTaskDelete(NULL);
//     }
// #endif

//     /* 4. LOOP DI ATTESA DELL'AGENTE (Questo è il blocco corretto)*/
//     printf("ROS Task: Waiting for MicroROS Agent to be available...\n");
//     do {
//         /* Attende 1 secondo */
//         vTaskDelay(pdMS_TO_TICKS(1000));

//         /* Il ping usa le 'init_options' che ora contengono l'indirizzo IP */
//     } while (rmw_uros_ping_agent(100, 1) != RMW_RET_OK);

//     printf("ROS Task: Agent is reachable. Proceeding with setup.\n"); 

//     /* 5. Setup support structure. (Questo è il vero punto di rottura per la memoria)
//      La macro RCCHECK qui terminerà il task in caso di fallimento dell'allocazione. */
//     RCCHECK(rclc_support_init_with_options(&support, 0, NULL, &init_options, &allocator));

// 	/* Create node. */
// 	node = rcl_get_zero_initialized_node();
// 	RCCHECK(rclc_node_init_default(&node, "voice_commands", "", &support));

// 	/* Create publisher. */
// 	RCCHECK(rclc_publisher_init_default(
// 		&publisher,
// 		&node,
// 		ROSIDL_GET_MSG_TYPE_SUPPORT(voice_ass_msg, msg, VoiceAssMsg),
// 		"voice_cmd_pub"));

// 	/* Create subscriber. */
// 	RCCHECK(rclc_subscription_init_default(
// 		&subscriber,
// 		&node,
// 		ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Int32),
// 		"int32_subscriber"));

// 	/* Create timer. */
// 	timer = rcl_get_zero_initialized_timer();
// 	const unsigned int timer_timeout = 1000;
// 	RCCHECK(rclc_timer_init_default2(
// 		&timer,
// 		&support,
// 		RCL_MS_TO_NS(timer_timeout),
// 		timer_callback,
// 		true));

// 	/* Create executor. */
// 	executor = rclc_executor_get_zero_initialized_executor();
// 	RCCHECK(rclc_executor_init(&executor, &support.context, 2, &allocator));
// 	unsigned int rcl_wait_timeout = 1000;   // in ms
// 	RCCHECK(rclc_executor_set_timeout(&executor, RCL_MS_TO_NS(rcl_wait_timeout)));

// 	/* Add timer and subscriber to executor. */
// 	RCCHECK(rclc_executor_add_timer(&executor, &timer));
// 	RCCHECK(rclc_executor_add_subscription(&executor, &subscriber, &recv_msg, &subscription_callback, ON_NEW_DATA));

// 	/* Spin forever. */
// 	send_msg.data = 0;
// 	while(1){
// 		rclc_executor_spin_some(&executor, RCL_MS_TO_NS(100));
// 		usleep(100000);
// 	}

// 	/* Free resources. */
// 	RCCHECK(rcl_subscription_fini(&subscriber, &node));
// 	RCCHECK(rcl_publisher_fini(&publisher, &node));
// 	RCCHECK(rcl_node_fini(&node));

//   	vTaskDelete(NULL);
}

/**
 * @brief Get the queue handle used to send messages to the ROS task.
 *
 * @return QueueHandle_t Handle to the message queue.
 */
QueueHandle_t RosGetQueue(void)
{
    return ros2Queue;
}

/*==============================================================================
 End of sections template
==============================================================================*/

// ...existing code...
/*! @} */ /* end of defgroup ros_task */
/*! @} */ /* end of addtogroup components */