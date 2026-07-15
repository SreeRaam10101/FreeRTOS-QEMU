#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"
#include "uart.h"
#include "periodic_task.h"
#include "queue_demo.h"

void vApplicationMallocFailedHook( void )
{
    uart_puts( "FreeRTOS: malloc failed\n" );
    for ( ;; );
}

void vApplicationStackOverflowHook( TaskHandle_t xTask, char *pcTaskName )
{
    ( void ) xTask;
    uart_puts( "FreeRTOS: stack overflow in " );
    uart_puts( pcTaskName );
    uart_puts( "\n" );
    for ( ;; );
}

void vAssertCalled( const char *pcFileName, uint32_t ulLine )
{
    ( void ) pcFileName;
    ( void ) ulLine;
    uart_puts( "FreeRTOS: assertion failed\n" );
    for ( ;; );
}

int main( void )
{
    uart_init();
    uart_puts( "FreeRTOS: boot OK\n" );

    periodic_task_start();
    queue_demo_start();

    vTaskStartScheduler();

    for ( ;; );
    return 0;
}
