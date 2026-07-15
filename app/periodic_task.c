#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"
#include "uart.h"
#include "periodic_task.h"

#define PERIODIC_TASK_PRIORITY    ( tskIDLE_PRIORITY + 1 )
#define PERIODIC_PERIOD_MS        200

static void periodic_task_entry( void *pvParameters )
{
    ( void ) pvParameters;
    TickType_t last_wake = xTaskGetTickCount();

    for ( ;; )
    {
        vTaskDelayUntil( &last_wake, pdMS_TO_TICKS( PERIODIC_PERIOD_MS ) );
        uart_puts( "periodic: tick=" );
        uart_put_uint32( xTaskGetTickCount() );
        uart_puts( "\n" );
    }
}

void periodic_task_start( void )
{
    xTaskCreate( periodic_task_entry, "Periodic", configMINIMAL_STACK_SIZE, NULL, PERIODIC_TASK_PRIORITY, NULL );
}
