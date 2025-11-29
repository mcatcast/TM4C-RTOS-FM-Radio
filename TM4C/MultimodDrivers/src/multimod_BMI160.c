// multimod_BMI160.c
// Date Created: 2023-07-25
// Date Updated: 2023-07-27
// Defines for BMI160 functions

/************************************Includes***************************************/

#include "../multimod_BMI160.h"

#include <stdint.h>
#include "../multimod_i2c.h"

/************************************Includes***************************************/

void BMM150_SetupMode(){
    BMI160_WriteRegister(BMI160_MAGIF_MODE, BMI160_MAGIF_SETUP_MODE);
    SysCtlDelay(delay_100_us);
}

void BMM150_DataMode(){
    BMI160_WriteRegister(BMI160_MAGIF_MODE, BMI160_MAGIF_DATA_MODE);
    SysCtlDelay(delay_100_us);
}

void BMM150_WriteRegister(uint8_t addr, uint8_t data){
    BMI160_WriteRegister(BMI160_MAGIF_WR_ADDR, addr);
    BMI160_WriteRegister(BMI160_MAGIF_WR_DATA, data);
    BMI160_WriteRegister(BMI160_MAGIF_WR_ADDR, addr);
    return;
}

uint8_t BMM150_ReadRegister(uint8_t addr){
    BMI160_WriteRegister(BMI160_MAGIF_RD_ADDR, addr);
    while((BMI160_GetDataStatus() & BMI160_STATUS_MAG_OP)){

    }
    return BMI160_ReadRegister(BMI160_DATA_O+MAGX_O);
}

/********************************Private Functions***********************************/


/********************************Private Functions***********************************/



/********************************Public Functions***********************************/

// BMI160_Init
// Initializes the BMI160. Currently enables the accelerometer
// in full-power mode.
// Return: void
void BMI160_Init() {

    I2C_Init(I2C_A_BASE);

        // soft reset
        BMI160_WriteRegister(BMI160_CMD_ADDR, BMI160_CMD_SOFTRST);
        SysCtlDelay(BMI160_DELAY_SOFTRSST);


        //=========================Accel Setup=========================
        BMI160_WriteRegister(BMI160_CMD_ADDR, BMI160_CMD_PMU_ACCL_NRML);
        SysCtlDelay(BMI160_DELAY_ACCL);

        BMI160_WriteRegister(BMI160_ACCCONF_ADDR, BMI160_ACCL_CONF_100);

        BMI160_WriteRegister(BMI160_ACCRANGE_ADDR, BMI160_ACCL_RANGE_2g);
        //=========================Accel Setup=========================


        //=========================Gyro Setup=========================
        BMI160_WriteRegister(BMI160_CMD_ADDR, BMI160_CMD_PMU_GYRO_NRML);
        SysCtlDelay(BMI160_DELAY_GYRO);

        BMI160_WriteRegister(BMI160_GYRCONFG_ADDR, BMI160_GYRO_CONF_100);

        BMI160_WriteRegister(BMI160_GYRRANGE_ADDR, BMI160_GYRO_RANGE_1000s);
        //=========================Gyro Setup=========================

        //=========================Mag Setup=========================
        BMI160_WriteRegister(BMI160_CMD_ADDR, BMI160_CMD_PMU_MAG_NRML);
        SysCtlDelay(BMI160_DELAY_MAG);



        // put bmi160 into setup mode for bmm150
        BMM150_SetupMode();

        // set i2c address of BMM150
        BMI160_WriteRegister(BMI160_MAGIF_O, BMI160_BMM150_ADDR);


        SysCtlDelay(BMI160_DELAY_MAG);


        BMM150_WriteRegister(BMI160_BMM150_PWR_CTR_ADDR, 0x00);



//        BMI160_WriteRegister(BMI160_MAGIF_WR_DATA, 0b10000111);
//        SysCtlDelay(BMI160_DELAY_MAG);


//        BMI160_WriteRegister(BMI160_MAGIF_WR_ADDR, 0x4E);
//        SysCtlDelay(BMI160_DELAY_MAG);



//        BMI160_WriteRegister(BMI160_MAGIF_WR_DATA, 0x00);
//        SysCtlDelay(BMI160_DELAY_MAG);
//
//        BMI160_WriteRegister(BMI160_MAGIF_WR_ADDR, 0x4B);
//        SysCtlDelay(BMI160_DELAY_MAG);


//        BMM150_DataMode();
//        BMI160_WriteRegister(BMI160_MAGIF_MODE, BMI160_MAGIF_DATA_MODE);
//        SysCtlDelay(BMI160_DELAY_MAG);

//        BMI160_WriteRegister(BMI160_MAGCONF_ADDR, BMI160_MAG_CONF_RATE);
//        SysCtlDelay(BMI160_DELAY_MAG);


        //=========================Mag Setup=========================

    return;
}

// BMI160_Init
// Writes to a register address in the BMI160.
// Param uint8_t "addr": Register address
// Param uint8_t "data": data to write
// Return: void
void BMI160_WriteRegister(uint8_t addr, uint8_t data) {

//    I2C_WriteSingle(I2C_A_BASE, BMI160_ADDR, addr);
//    I2C_WriteSingle(I2C_A_BASE, BMI160_ADDR, data);

    uint8_t reg_data[] = {addr, data};

    I2C_WriteMultiple(I2C_A_BASE, BMI160_ADDR, reg_data, 2);

}

// BMI160_ReadRegister
// Reads from a register address in the BMI160.
// Param uint8_t "addr": Register address
// Return: void
uint8_t BMI160_ReadRegister(uint8_t addr) {

    I2C_WriteSingle(I2C_A_BASE, BMI160_ADDR, addr);
    uint8_t data = I2C_ReadSingle(I2C_A_BASE, BMI160_ADDR);

    return  data;
}

// BMI160_MultiReadRegister
// Uses the BMI160 auto-increment function to read from multiple registers.
// Param uint8_t "addr": beginning register address
// Param uint8_t* "data": pointer to an array to store data in
// Param uint8_t "num_bytes": number of bytes to read
// Return: void
void BMI160_MultiReadRegister(uint8_t addr, uint8_t* data, uint8_t num_bytes) {

    I2C_WriteSingle(I2C_A_BASE, BMI160_ADDR, addr);
    I2C_ReadMultiple(I2C_A_BASE, BMI160_ADDR, data, num_bytes);

    return;
}

// BMI160_AccelXGetResult
// Gets the 16-bit x-axis acceleration result.
// Return: uint16_t
int16_t BMI160_AccelXGetResult() {

    uint8_t xdata[2];

    while(!(BMI160_GetDataStatus() & BMI160_STATUS_DRDY_ACC)){

    }

    BMI160_MultiReadRegister(BMI160_DATA_O+ACCELX_O, xdata, 2);

    return ((int16_t)xdata[1] << 8) | xdata[0];
}

// BMI160_AccelYGetResult
// Gets the 16-bit y-axis acceleration result.
// Return: uint16_t
int16_t BMI160_AccelYGetResult() {
    uint8_t ydata[2];

    while(!(BMI160_GetDataStatus() & BMI160_STATUS_DRDY_ACC)){

    }

    BMI160_MultiReadRegister(BMI160_DATA_O+ACCELY_O, ydata, 2);

    return ((int16_t)ydata[1] << 8) | ydata[0];
}

// BMI160_AccelZGetResult
// Gets the 16-bit z-axis acceleration result.
// Return: uint16_t
int16_t BMI160_AccelZGetResult() {
    uint8_t zdata[2];

    while(!(BMI160_GetDataStatus() & BMI160_STATUS_DRDY_ACC)){

    }

    BMI160_MultiReadRegister(BMI160_DATA_O+ACCELZ_O, zdata, 2);

    return ((int16_t)zdata[1] << 8) | zdata[0];
}

// BMI160_GyroXGetResult
// Gets the 16-bit x-axis gyroscope result.
// Return: uint16_t
int16_t BMI160_GyroXGetResult() {
    uint8_t xdata[2];

    while(!(BMI160_GetDataStatus() & BMI160_STATUS_DRDY_GYR)){

    }

    BMI160_MultiReadRegister(BMI160_DATA_O+GYROX_O, xdata, 2);

    return ((int16_t)xdata[1] << 8) | xdata[0];
}

// BMI160_GyroYGetResult
// Gets the 16-bit y-axis gyroscope result.
// Return: uint16_t
int16_t BMI160_GyroYGetResult() {
    uint8_t ydata[2];

    while(!(BMI160_GetDataStatus() & BMI160_STATUS_DRDY_GYR)){

    }

    BMI160_MultiReadRegister(BMI160_DATA_O+GYROY_O, ydata, 2);

    return ((int16_t)ydata[1] << 8) | ydata[0];
}

// BMI160_GyroZGetResult
// Gets the 16-bit z-axis gyroscope result.
// Return: uint16_t
int16_t BMI160_GyroZGetResult() {
    uint8_t zdata[2];

    while(!(BMI160_GetDataStatus() & BMI160_STATUS_DRDY_GYR)){

    }

    BMI160_MultiReadRegister(BMI160_DATA_O+GYROZ_O, zdata, 2);

    return ((int16_t)zdata[1] << 8) | zdata[0];
}


// BMI160_MagXGetResult
// Gets the 16-bit x-axis magnetometer result.
// Return: uint16_t
int16_t BMI160_MagXGetResult() {
    uint8_t xdata[2];

    while(!(BMI160_GetDataStatus() & BMI160_STATUS_DRDY_MAG)){

    }

    BMI160_MultiReadRegister(BMI160_DATA_O+MAGX_O, xdata, 2);

    return ((int16_t)xdata[1] << 8) | xdata[0];
}

// BMI160_MagYGetResult
// Gets the 16-bit y-axis magnetometer result.
// Return: uint16_t
int16_t BMI160_MagYGetResult() {
    uint8_t ydata[2];

    while(!(BMI160_GetDataStatus() & BMI160_STATUS_DRDY_MAG)){

    }

    BMI160_MultiReadRegister(BMI160_DATA_O+MAGY_O, ydata, 2);

    return ((int16_t)ydata[1] << 8) | ydata[0];
}

// BMI160_MagZGetResult
// Gets the 16-bit z-axis magnetometer result.
// Return: uint16_t
int16_t BMI160_MagZGetResult() {

//    BMI160_WriteRegister(BMI160_MAGIF_WR_DATA, 0x46);
//    SysCtlDelay(BMI160_DELAY_MAG);

    // put address of bmm150 power control into bmi160
//    BMI160_WriteRegister(BMI160_MAGIF_RD_ADDR, 0x46);
//    SysCtlDelay(BMI160_DELAY_MAG);
//
//    BMI160_ReadRegister(BMI160_DATA_O+MAGZ_O)
    return (0x00) & BMM150_ReadRegister(0x46);


//        uint8_t zdata[2];
//
//    while(!(BMI160_GetDataStatus() & BMI160_STATUS_DRDY_MAG)){
//
//    }
//
//    BMI160_MultiReadRegister(BMI160_DATA_O+MAGZ_O, zdata, 2);
//
//    return ((int16_t)zdata[1] << 8) | zdata[0];
}



// BMI160_AccelXYZGetResult
// Stores the 16-bit XYZ accelerometer results in an array.
// Param uint16_t* "data": pointer to an array of 16-bit data.
// Return: void
void BMI160_AccelXYZGetResult(int16_t* data) {

    uint8_t raw_accel_data[6];

    while(!(BMI160_GetDataStatus() & BMI160_STATUS_DRDY_ACC)){

    }

    BMI160_MultiReadRegister(BMI160_DATA_O+ACCELX_O, raw_accel_data, 6);

    data[0] = (int16_t)((raw_accel_data[1] << 8) | raw_accel_data[0]);
    data[1] = (int16_t)((raw_accel_data[3] << 8) | raw_accel_data[2]);
    data[2] = (int16_t)((raw_accel_data[5] << 8) | raw_accel_data[4]);

    return;
}

// BMI160_GyroXYZGetResult
// Stores the 16-bit XYZ gyroscope results in an array.
// Param uint16_t* "data": pointer to an array of 16-bit data.
// Return: void
void BMI160_GyroXYZGetResult(int16_t* data) {
    uint8_t raw_gyro_data[6];

    while(!(BMI160_GetDataStatus() & BMI160_STATUS_DRDY_GYR)){

    }

    BMI160_MultiReadRegister(BMI160_DATA_O+GYROX_O, raw_gyro_data, 6);

    data[0] = (int16_t)((raw_gyro_data[1] << 8) | raw_gyro_data[0]);
    data[1] = (int16_t)((raw_gyro_data[3] << 8) | raw_gyro_data[2]);
    data[2] = (int16_t)((raw_gyro_data[5] << 8) | raw_gyro_data[4]);

    return;
}

// BMI160_MagXYZGetResult
// Stores the 16-bit XYZ magnetometer results in an array.
// Param uint16_t* "data": pointer to an array of 16-bit data.
// Return: void
void BMI160_MagXYZGetResult(int16_t* data) {
    uint8_t raw_mag_data[6];

    while(!(BMI160_GetDataStatus() & BMI160_STATUS_DRDY_MAG)){

    }

    BMI160_MultiReadRegister(BMI160_DATA_O+MAGX_O, raw_mag_data, 6);

    data[0] = (int16_t)((raw_mag_data[1] << 8) | raw_mag_data[0]);
    data[1] = (int16_t)((raw_mag_data[3] << 8) | raw_mag_data[2]);
    data[2] = (int16_t)((raw_mag_data[5] << 8) | raw_mag_data[4]);

    return;

}

// BMI160_GetDataStatus
// Gets the status register to determine if data is ready to read.
// Return: uint8_t
uint8_t BMI160_GetDataStatus() {
    return BMI160_ReadRegister(BMI160_STATUS_ADDR);
}

/********************************Public Functions***********************************/
