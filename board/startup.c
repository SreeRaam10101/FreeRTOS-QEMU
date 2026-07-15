#include <stdint.h>

extern void vPortSVCHandler( void );
extern void xPortPendSVHandler( void );
extern void xPortSysTickHandler( void );

extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

extern int main( void );

void Reset_Handler( void ) __attribute__( ( naked ) );
static void Default_Handler( void );

const uint32_t *isr_vector[] __attribute__( ( section( ".isr_vector" ), used ) ) =
{
    ( uint32_t * ) &_estack,             /* initial MSP           */
    ( uint32_t * ) &Reset_Handler,       /* Reset                 */
    ( uint32_t * ) &Default_Handler,     /* NMI                   */
    ( uint32_t * ) &Default_Handler,     /* HardFault              */
    ( uint32_t * ) &Default_Handler,     /* MemManage              */
    ( uint32_t * ) &Default_Handler,     /* BusFault               */
    ( uint32_t * ) &Default_Handler,     /* UsageFault             */
    0, 0, 0, 0,                          /* reserved               */
    ( uint32_t * ) &vPortSVCHandler,      /* SVCall                 */
    ( uint32_t * ) &Default_Handler,      /* DebugMonitor           */
    0,                                   /* reserved               */
    ( uint32_t * ) &xPortPendSVHandler,   /* PendSV                 */
    ( uint32_t * ) &xPortSysTickHandler,  /* SysTick                */
};

void Reset_Handler( void )
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while ( dst < &_edata )
    {
        *dst++ = *src++;
    }

    dst = &_sbss;
    while ( dst < &_ebss )
    {
        *dst++ = 0;
    }

    main();

    for ( ;; );
}

static void Default_Handler( void )
{
    for ( ;; );
}
