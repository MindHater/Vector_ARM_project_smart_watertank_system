#include <LPC21xx.h>
#include "header.h"

#define RBS (C1GSR & 1)
#define TCS ((C1GSR >> 3) & 1)

volatile u8 flag = 0;
CAN1 r1;

void CAN1_Rx_Handler(void) __irq
{
    r1.id = C1RID;
    r1.dlc = (C1RFS >> 16) & 0x0F;
    r1.rtr = (C1RFS >> 30) & 1;
    r1.ff = (C1RFS >> 31) & 1;

    if(r1.rtr == 0)
    {
        r1.byteA = C1RDA;
        r1.byteB = C1RDB;
    }

    C1CMR = (1<<2);
    flag = 1;
    VICVectAddr = 0;
}

void config_vic_for_can1(void)
{
    VICVectCntl5 = 26 | (1<<5);
    VICVectAddr5 = (u32)CAN1_Rx_Handler;
    VICIntEnable = (1<<26);
    C1IER = 1;
}

void can1_init(void)
{
    VPBDIV = 1;
    PINSEL1 |= 0x00040000;
    C1MOD = 1;
    C1BTR = 0x001C001D;
    AFMR = 2;
    C1MOD = 0;
}

void can1_rx(CAN1 *ptr)
{
    while(RBS == 0);
    ptr->id = C1RID;
    ptr->dlc = (C1RFS >> 16) & 0x0F;
    ptr->rtr = (C1RFS >> 30) & 1;
    ptr->ff = (C1RFS >> 31) & 1;

    if(ptr->rtr == 0)
    {
        ptr->byteA = C1RDA;
        ptr->byteB = C1RDB;
    }

    C1CMR = (1<<2);
}

void can1_tx(CAN1 v)
{
    C1TID1 = v.id;
    C1TFI1 = (v.dlc << 16);
    if(v.rtr == 0)
    {
        C1TDA1 = v.byteA;
        C1TDB1 = v.byteB;
    }
    else
    {
        C1TFI1 |= (1<<30);
    }

    C1CMR = 1 | (1<<5);
    while(TCS == 0);
}
