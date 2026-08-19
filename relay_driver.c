#include <LPC21xx.h>
#include "header.h"

/*---------------------------------
      Relay Initialization
---------------------------------*/

void relay_init(void)
{
	/* P0.22 -> Relay */

	IODIR0 |= (1<<22);

	IOCLR0 = (1<<22);
}

/*---------------------------------
         Relay ON
---------------------------------*/

void relay_on(void)
{
	IOSET0 = (1<<22);
}

/*---------------------------------
         Relay OFF
---------------------------------*/

void relay_off(void)
{
	IOCLR0 = (1<<22);
}
