/* Copyright 2019 The TensorFlow Authors. All Rights Reserved.

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
==============================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#include "esp_log.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "main_functions.h"

#include "ros_task.h"
#include "app_task.h"
#include "uros_network_interfaces.h"

#define STACK_SIZE_TF (8 * 1024)
#define PRIORITA_TF 8

void tf_main(void) {
  setup();
  while (true) {
    loop();
  }
}

extern "C" void app_main() {
  /*xTaskCreate((TaskFunction_t)&tf_main, "tensorflow", 8 * 1024, NULL, 8, NULL);*/



  xTaskCreatePinnedToCore(
      (TaskFunction_t)&tf_main,   /* Nome della funzione del task */
      "tensorflow",   /* Nome del task */
      STACK_SIZE_TF,       /* Dimensione dello stack */
      NULL,                /* Parametri del task */
      PRIORITA_TF,         /* Priorità del task */
      NULL, /* Puntatore all'handle del task */
      1                    /* PIN TO CORE 1 */
  );

// Per il task MicroROS (Task 2)
xTaskCreatePinnedToCore(
      (TaskFunction_t)&RosTask,       /* Nome della funzione del task */
      ROS_TASK_NAME,      /* Nome del task */
      ROS_TASK_STACK_SIZE,      /* Dimensione dello stack */
      NULL,                /* Parametri del task */
      ROS_TASK_PRIORITY,        /* Priorità del task */
      NULL,    /* Puntatore all'handle del task */
      0                    /* PIN TO CORE 0 */
  );

  // Per il task MicroROS (Task 2)
xTaskCreatePinnedToCore(
      (TaskFunction_t)&AppTask,       /* Nome della funzione del task */
      APP_TASK_NAME,      /* Nome del task */
      APP_TASK_STACK_SIZE,      /* Dimensione dello stack */
      NULL,                /* Parametri del task */
      APP_TASK_PRIORITY,        /* Priorità del task */
      NULL,    /* Puntatore all'handle del task */
      0                    /* PIN TO CORE 0 */
  );

  vTaskDelete(NULL);
}
