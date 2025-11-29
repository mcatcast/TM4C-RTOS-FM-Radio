// multimod_i2c.c
// Date Created: 2023-07-25
// Date Updated: 2023-07-27
// Defines for I2C functions

/************************************Includes***************************************/

#include "../multimod_i2c.h"

#include <driverlib/gpio.h>
#include <driverlib/sysctl.h>
#include <driverlib/pin_map.h>

#include <inc/tm4c123gh6pm.h>
#include <inc/hw_i2c.h>

/************************************Includes***************************************/

/********************************Public Functions***********************************/

// I2C_Init
// Initializes specified I2C module
// Param uint32_t "mod": base address of module
// Return: void
void I2C_Init(uint32_t mod) {

    // init each module once
    static bool ran_flag_A = false;
    static bool ran_flag_B = false;
    static bool ran_flag_C = false;


    // which I2C module?
    if((mod == I2C_A_BASE) && (!ran_flag_A)){
        ran_flag_A = true;
        SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);

        while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA)){
            // wait until enabled
        }

        SysCtlPeripheralEnable(SYSCTL_PERIPH_I2C1);

        while(!SysCtlPeripheralReady(SYSCTL_PERIPH_I2C1)){
            // wait until enabled
        }

        GPIOPinConfigure(GPIO_PA6_I2C1SCL);
        GPIOPinConfigure(GPIO_PA7_I2C1SDA);

        GPIOPinTypeI2C(GPIO_PORTA_BASE, I2C_A_PIN_SDA);
        GPIOPinTypeI2CSCL(GPIO_PORTA_BASE, I2C_A_PIN_SCL);

        I2CMasterInitExpClk(I2C1_BASE, SysCtlClockGet(), false);


    }else if((mod == I2C_B_BASE) && (!ran_flag_B)){
        ran_flag_B = true;
        SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);

        while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)){
            // wait until enabled
        }

        SysCtlPeripheralEnable(SYSCTL_PERIPH_I2C0);

        while(!SysCtlPeripheralReady(SYSCTL_PERIPH_I2C0)){
            // wait until enabled
        }

        GPIOPinConfigure(GPIO_PB2_I2C0SCL);
        GPIOPinConfigure(GPIO_PB3_I2C0SDA);

        GPIOPinTypeI2C(GPIO_PORTB_BASE, I2C_B_PIN_SDA);
        GPIOPinTypeI2CSCL(GPIO_PORTB_BASE, I2C_B_PIN_SCL);

        I2CMasterInitExpClk(I2C0_BASE, SysCtlClockGet(), false);


    }else if((mod == I2C_C_BASE) && (!ran_flag_C)){
        ran_flag_C = true;
        SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);

        while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)){
            // wait until enabled
        }

        SysCtlPeripheralEnable(SYSCTL_PERIPH_I2C0);

        while(!SysCtlPeripheralReady(SYSCTL_PERIPH_I2C0)){
            // wait until enabled
        }

        GPIOPinConfigure(GPIO_PB2_I2C0SCL);
        GPIOPinConfigure(GPIO_PB3_I2C0SDA);

        GPIOPinTypeI2C(GPIO_PORTB_BASE, I2C_B_PIN_SDA);
        GPIOPinTypeI2CSCL(GPIO_PORTB_BASE, I2C_B_PIN_SCL);

        I2CMasterInitExpClk(I2C0_BASE, SysCtlClockGet(), false);
    }

}

// I2C_WriteSingle
// Writes a single byte to an address.
// Param uint32_t "mod": base address of module
// Param uint8_t "addr": address to device
// Param uint8_t "byte": byte to send
// Return: void
void I2C_WriteSingle(uint32_t mod, uint8_t addr, uint8_t byte) {
    // which module and where to?

   I2CMasterSlaveAddrSet(mod, addr, false);

   I2CMasterDataPut(mod, byte);

   I2CMasterControl(mod, I2C_MASTER_CMD_SINGLE_SEND);

   while(I2CMasterBusy(mod)){

   }

    return;
}

// I2C_ReadSingle
// Reads a single byte from address.
// Param uint32_t "mod": base address of module
// Param uint8_t "addr": address to device
// Return: uint8_t
uint8_t I2C_ReadSingle(uint32_t mod, uint8_t addr) {

    I2CMasterSlaveAddrSet(mod, addr, true);

    I2CMasterControl(mod, I2C_MASTER_CMD_SINGLE_RECEIVE);


    while(I2CMasterBusy(mod)){

    }

    return (I2CMasterDataGet(mod) & 0xFF);
}

// I2C_WriteMultiple
// Write multiple bytes to a device.
// Param uint32_t "mod": base address of module
// Param uint8_t "addr": address to device
// Param uint8_t* "data": pointer to an array of bytes
// Param uint8_t "num_bytes": number of bytes to transmit
// Return: void
void I2C_WriteMultiple(uint32_t mod, uint8_t addr, uint8_t* data, uint8_t num_bytes) {

    I2CMasterSlaveAddrSet(mod, addr, false);

    uint8_t n = 0;
    I2CMasterDataPut(mod, data[n++]);
    I2CMasterControl(mod, I2C_MASTER_CMD_BURST_SEND_START);
    while(I2CMasterBusy(mod)){

    }

    while(n < num_bytes-1){
        I2CMasterDataPut(mod, data[n++]);
        I2CMasterControl(mod, I2C_MASTER_CMD_BURST_SEND_CONT);


        while(I2CMasterBusy(mod)){

        }
    }

    I2CMasterDataPut(mod, data[n]);
    I2CMasterControl(mod, I2C_MASTER_CMD_BURST_SEND_FINISH);

    while(I2CMasterBusy(mod)){

    }

     return;

}

// I2C_ReadMultiple
// Read multiple bytes from a device.
// Param uint32_t "mod": base address of module
// Param uint8_t "addr": address to device
// Param uint8_t* "data": pointer to an array of bytes
// Param uint8_t "num_bytes": number of bytes to read
// Return: void
void I2C_ReadMultiple(uint32_t mod, uint8_t addr, uint8_t* data, uint8_t num_bytes) {

    I2CMasterSlaveAddrSet(mod, addr, true);


    uint8_t n = 0;

    I2CMasterControl(mod, I2C_MASTER_CMD_BURST_RECEIVE_START);
    while(I2CMasterBusy(mod)){

    }
    data[n++] = (I2CMasterDataGet(mod) & 0xFF);

    while(n < num_bytes-1){

        I2CMasterControl(mod, I2C_MASTER_CMD_BURST_RECEIVE_CONT);
        while(I2CMasterBusy(mod)){

        }
        data[n++] = (I2CMasterDataGet(mod) & 0xFF);

    }

    I2CMasterControl(mod, I2C_MASTER_CMD_BURST_RECEIVE_FINISH);
    while(I2CMasterBusy(mod)){

    }
    data[n++] = (I2CMasterDataGet(mod) & 0xFF);

    return;
}

/********************************Public Functions***********************************/

