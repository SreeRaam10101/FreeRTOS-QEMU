#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "uart.h"
#include "queue_demo.h"

#define PRODUCER_TASK_PRIORITY    ( tskIDLE_PRIORITY + 2 )
#define CONSUMER_TASK_PRIORITY    ( tskIDLE_PRIORITY + 3 )
#define QUEUE_LENGTH              4
#define PRODUCER_PERIOD_MS        100

static QueueHandle_t xDemoQueue = NULL;

static void producer_entry( void *pvParameters )
{
    ( void ) pvParameters;
    TickType_t last_wake = xTaskGetTickCount();
    uint32_t next_value = 1;

    for ( ;; )
    {
        vTaskDelayUntil( &last_wake, pdMS_TO_TICKS( PRODUCER_PERIOD_MS ) );
        xQueueSend( xDemoQueue, &next_value, 0 );
        next_value++;
    }
}

static void consumer_entry( void *pvParameters )
{
    ( void ) pvParameters;
    uint32_t received_value;

    for ( ;; )
    {
        xQueueReceive( xDemoQueue, &received_value, portMAX_DELAY );
        uart_puts( "consumer: received=" );
        uart_put_uint32( received_value );
        uart_puts( "\n" );
    }
}

void queue_demo_start( void )
{
    xDemoQueue = xQueueCreate( QUEUE_LENGTH, sizeof( uint32_t ) );
    xTaskCreate( producer_entry, "Producer", configMINIMAL_STACK_SIZE, NULL, PRODUCER_TASK_PRIORITY, NULL );
    xTaskCreate( consumer_entry, "Consumer", configMINIMAL_STACK_SIZE, NULL, CONSUMER_TASK_PRIORITY, NULL );
}
