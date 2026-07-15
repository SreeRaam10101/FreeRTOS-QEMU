#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"
#include "uart.h"

static void hello_task( void *pvParameters )
{
    ( void ) pvParameters;
    for ( ;; )
    {
        uart_puts( "FreeRTOS: hello_task alive\n" );
        vTaskDelay( pdMS_TO_TICKS( 500 ) );
    }
}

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

    xTaskCreate( hello_task, "Hello", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1, NULL );

    vTaskStartScheduler();

    for ( ;; );
    return 0;
}
