// G8RTOS_Threads.c
// Date Created: 2023-07-25
// Date Updated: 2025-07-09
// Defines for thread functions.

/************************************Includes***************************************/

#include "./threads.h"
#include "MiscFunctions/Signals/inc/goertzel.h"
#include "G8RTOS/G8RTOS_Scheduler.h"
#include "G8RTOS/G8RTOS_IPC.h"
#include "graphics/GFX_Library.h"
#include <string.h>
#include <math.h>

#include "driverlib/timer.h"
#include "driverlib/udma.h"
/************************************Includes***************************************/

/*************************************Defines***************************************/
#define JOY_SCALE_FACTOR    1.0f
#define JOY_DEADZONE        0.1f

#define FM_MIN 880
#define FM_MAX 1080

#define AM_MIN 11800
#define AM_MAX 13700

#define NUM_SPOKES 14
#define SPOKE_HEIGHT 25
#define SPOKE_Y      100

#define EPSILON 1e-6f

#define N 200
#define SAMPLE_RATE_HZ 226000.0f
#define FIFO_MIC 0
#define FREQ_1 200.0f
#define FREQ_2 500.0f
#define FREQ_3 1000.0f
#define FREQ_4 1500.0f
#define FREQ_5 2000.0f

#define FIFO_MAGS_1 1
#define FIFO_MAGS_2 2
#define FIFO_MAGS_3 3

#define FIFO_PACKET 3

#define NUM_BARS 4
#define LEDS_PER_BAR 4

const uint8_t bar_leds[NUM_BARS][LEDS_PER_BAR] = {
    {LEDOUT0+5, LEDOUT0+4, LEDOUT0+3, LEDOUT0+2},
    {LEDOUT0+9, LEDOUT0+8, LEDOUT0+7, LEDOUT0+6},
    {LEDOUT0+13, LEDOUT0+12, LEDOUT0+11, LEDOUT0+10},
    {LEDOUT0+17, LEDOUT0+16, LEDOUT0+15, LEDOUT0+14}
};

enum direction_t {
    VERTICAL_UP,
    VERTICAL_DOWN,
    HORIZONTAL_LEFT,
    HORIZONTAL_RIGHT
};

typedef struct {
    int16_t x_start;
    int16_t y_start;
    int16_t bar_width;
    uint16_t max_magnitude;
    uint16_t step_size;
    uint16_t *magnitudes;
    uint16_t *prev_mags;
    uint8_t num_bars;
    enum direction_t direction;
    uint16_t color;
} spectrum_t;

typedef enum {
    FM,
    AM,
    AVIA,
    SSB,
    MOD_MAX
}modulation_t ;


typedef struct{
    uint32_t frequency;
    uint32_t spacing;
    uint32_t MAX;
    uint32_t MIN;
    uint16_t volume;
    modulation_t modulation;
    bool updated;
} channel_t;
/*************************************Defines***************************************/

/********************************Public Functions***********************************/


static channel_t ch_local_fm = {
                               89100,
                               200,
                               108000,
                               87000,
                               0xFFFF,
                               FM,
                               true
};
//
//static channel_t ch_local_am = {
//                               530,
//                               10,
//                               1750,
//                               530,
//                               0xFFFF,
//                               AM,
//                               true
//};

static channel_t ch_local_av = {
                                121750,
                                25,
                                137000,
                                118000,
                                0xFFFF,
                                AVIA,
                                true
};

static channel_t ch_local_weather = {
                               162475,
                               25,
                               162550,
                               162400,
                               0xFFFF,
                               FM,
                               true
};

//static channel_t ch_nums = {
//                               5975,
//                               5,
//                               999999,
//                               0,
//                               0xFFFF,
//                               SSB,
//                               true
//};


#define AVAILABLE_CHANNELS  3
static uint8_t channel_index = 0;
static channel_t *channels[AVAILABLE_CHANNELS] = {
                                &ch_local_fm,
//                                &ch_local_am,
                                &ch_local_av,
                                &ch_local_weather,
//                                &ch_nums
};

static channel_t *selected_channel = &ch_local_fm;


static bool change_channel = false;
static float channel_velocity = 0.0f;
static bool channel_change = false;
static modulation_t radio = FM;

static int16_t volume = 1;
static bool volume_adjust = false;
static bool speaker_on = false;


static bool sw1_pressed = false;
static bool sw2_pressed = false;
static bool sw3_pressed = false;
static bool sw4_pressed = false;



void DrawVolumeBar(uint16_t bar_x, uint16_t bar_y, uint16_t bar_width, uint16_t value, uint16_t prev_value) {
    uint16_t MAX_BAR_HEIGHT = 120;

    uint16_t bar_height = (value * MAX_BAR_HEIGHT) / 4095;
    uint16_t prev_bar_height = (prev_value * MAX_BAR_HEIGHT) / 4095;

    if(bar_height == prev_bar_height){
        return;
    }

    if(bar_height > prev_bar_height){
        uint16_t delta = bar_height - prev_bar_height;
        ST7789_DrawRectangle(bar_x, bar_y - bar_height, bar_width, delta, ST7789_GREEN);
    } else {
        uint16_t delta = prev_bar_height - bar_height;
        ST7789_DrawRectangle(bar_x, bar_y - prev_bar_height, bar_width, delta, ST7789_BLACK);
    }
}

void draw_led_spectrum(spectrum_t *spectrum, uint8_t IREF) {
    uint8_t num_bars = spectrum->num_bars;
    if(spectrum->num_bars > 4){
        num_bars = 4;
    }
    for (uint8_t bar = 0; bar < num_bars; bar++) {
        uint8_t mag = spectrum->magnitudes[bar];
//        mag = (mag *(LEDS_PER_BAR - 1))/(Y_MAX/3);
        mag = (uint8_t)((((float)mag)/65535.0f) * 4.0f)+1;
        UARTprintf("volume%d\n", mag);
        for (uint8_t led = 0; led < LEDS_PER_BAR; led++){
            if (led < mag) {
                PCA9556b_SetLED(bar_leds[bar][led], 255, IREF);
            } else {
                PCA9556b_SetLED(bar_leds[bar][led], 0, IREF);
            }
        }
    }
}

void modulation_to_string(modulation_t mod, char *out) {
    switch(mod) {
        case FM:  memcpy(out, "FM ", 3); break;
        case AM:  memcpy(out, "AM ", 3); break;
        case AVIA: memcpy(out, "AV ", 3); break;
        case SSB: memcpy(out, "SS ", 3); break;
        default:  memcpy(out, "?? ", 3); break;
    }
}


//===============================Background Threads=================================
void idle(void){
    uint8_t x = 0;

    while(1){
        x++;
    }
}


void display_thread(void) {
    int16_t prev_volume = volume+1;

    bool prev_state = !speaker_on;
    modulation_t prev_radio = AM;

    Console channel_con;
    TFT_Console_Init(&channel_con, X_MAX/2-60, SPOKE_Y-30, ST7789_GREEN, ST7789_BLACK);


    int spoke_x[NUM_SPOKES];
    int wheel_index = 0;

    for (int i = 0; i < NUM_SPOKES; i++) {
        spoke_x[i] = (X_MAX * i) / NUM_SPOKES + (X_MAX / (2 * NUM_SPOKES));
    }


    wheel_index = (wheel_index + 1 + NUM_SPOKES) % NUM_SPOKES;

    for(int i = 0; i < NUM_SPOKES; i++){
        int16_t draw_index = (i + wheel_index) % NUM_SPOKES;
        int16_t height;

        switch (draw_index % 3) {
            case 0: height = SPOKE_HEIGHT; break;
            case 1:
            case 2: height = SPOKE_HEIGHT / 2; break;
        }

        ST7789_DrawVLine(spoke_x[i], SPOKE_Y, height, ST7789_GREEN);
    }



    spectrum_t led_volume;
    led_volume.num_bars = 1;
    led_volume.magnitudes = &selected_channel->volume;

    while (1) {


        if(speaker_on != prev_state){
            prev_state = speaker_on;
            if(speaker_on){
                ST7789_DrawRectangle(15, 15, 20, 10, ST7789_GREEN);
            }else{
                ST7789_DrawRectangle(15, 15, 20, 10, ST7789_RED);
            }
        }

        if(channel_change || prev_radio != radio){
            prev_radio = radio;

                char mod_s[3];
                modulation_to_string(selected_channel->modulation, &mod_s[0]);

                TFT_Console_Clear(&channel_con);
                TFTprintf(&channel_con, "%d.%03d MHz", (selected_channel->frequency)/1000, (selected_channel->frequency)%1000);
                TFTprintf(&channel_con, "\n\n\nMod: \%s", mod_s);
                TFT_Flush_Buffer(&channel_con);
                channel_change = false;



        }

        if(prev_volume != volume){
            DrawVolumeBar(10, Y_MAX, 30, volume, prev_volume);
            prev_volume = volume;
            selected_channel->updated = true;

//            led_volume.magnitudes = &selected_channel->volume;
//            draw_led_spectrum(&led_volume, IREF0);

        }

        if(channel_velocity > 0.09f || channel_velocity < -0.09f) {
            int8_t direction = 1;
            if(channel_velocity > 0){
                direction = -1;
            }else{
                direction = 1;
            }

            for (int i = 0; i < NUM_SPOKES; i++) {
                ST7789_DrawVLine(spoke_x[i], SPOKE_Y, SPOKE_HEIGHT, ST7789_BLACK);
            }

            wheel_index = (wheel_index + direction + NUM_SPOKES) % NUM_SPOKES;

            for(int i = 0; i < NUM_SPOKES; i++){
                int16_t draw_index = (i + wheel_index) % NUM_SPOKES;
                int16_t height;

                switch (draw_index % 3) {
                    case 0: height = SPOKE_HEIGHT; break;
                    case 1:
                    case 2: height = SPOKE_HEIGHT / 2; break;
                }

                ST7789_DrawVLine(spoke_x[i], SPOKE_Y, height, ST7789_GREEN);
            }



            sleep(300);

        }
    }
}





void signaladjuster_thread(void){


    float channel_accumulator = 0.0f;
    uint32_t lastTime = getSystemTime();
    float prev_angle = 0.0f;


    while(1){

        uint32_t packet = G8RTOS_ReadFIFO(0);

        int16_t xdata = (int16_t)(packet >> 16);
        int16_t ydata = (int16_t)(packet & 0xFFFF);

        float norm_x = (float)xdata / (2048.0f * JOY_SCALE_FACTOR);
        float norm_y = 1.0f * (float)ydata / (2048.0f * JOY_SCALE_FACTOR);

        uint32_t now = getSystemTime();
        float dt = (now - lastTime) / 1000.0f;
        lastTime = now;

        float angle = atan2f(norm_y, norm_x);
        float delta_angle = angle - prev_angle;
        prev_angle = angle;

        if(delta_angle > M_PI){
            delta_angle -= 2*M_PI;
        }
        if(delta_angle < -M_PI){
            delta_angle += 2*M_PI;
        }

        float rotation_sensitivity = 100.0f;
        if(volume_adjust){
            volume -= delta_angle * rotation_sensitivity;
            selected_channel->volume -= delta_angle * rotation_sensitivity;
            if(volume < 0){
                volume = 0;
                selected_channel->volume = 0;
            }
            if(volume > 4095){
                volume = 4095;
                selected_channel->volume = 4095;
            }
        }else if(change_channel){
            channel_velocity = delta_angle * rotation_sensitivity;
            channel_accumulator -= channel_velocity * dt;

            while(channel_accumulator >= 2.0f){
                selected_channel->frequency += selected_channel->spacing;

                channel_accumulator -= 2.0f;
                channel_change = true;
                selected_channel->updated = true;
            }
            while(channel_accumulator <= -2.0f){
                selected_channel->frequency -= selected_channel->spacing;

                channel_accumulator += 2.0f;
                channel_change = true;
                selected_channel->updated = true;
            }

            if(selected_channel->frequency >  selected_channel->MAX){
                selected_channel->frequency = selected_channel->MIN;
            }else if(selected_channel->frequency <  selected_channel->MIN){
                selected_channel->frequency = selected_channel->MAX;
            }
        }else{
            channel_velocity = 0;
        }
    }

}


void send_channel(channel_t *ch, char frame_start) {
    char packet[9];
    int idx = 0;

    packet[idx++] = frame_start;

    packet[idx++] = (ch->frequency >> 0) & 0xFF;
    packet[idx++] = (ch->frequency >> 8) & 0xFF;
    packet[idx++] = (ch->frequency >> 16) & 0xFF;
    packet[idx++] = (ch->frequency >> 24) & 0xFF;

    packet[idx++] = (ch->volume >> 0) & 0xFF;
    packet[idx++] = (ch->volume >> 8) & 0xFF;

    modulation_to_string(ch->modulation, &packet[idx]);
    idx += 3;

    for(int i = 0; i < idx; i++) {
        UARTCharPutNonBlocking(UART4_BASE, packet[i]);
        while(!UARTBusy(UART4_BASE)) {

        }
    }
}



void configShare_thread(void){
    modulation_t prev_radio = AM;

    while(1){

        if(selected_channel->updated){
            selected_channel->updated = false;

            UARTprintf("Channel update: freq=\%d vol=\%d mod=\%d\n",
                   selected_channel->frequency,
                   selected_channel->volume,
                   selected_channel->modulation);

        send_channel(selected_channel, 'c');
        }
        SysCtlDelay(delay_0_1_s);
    }
}

void Read_Buttons(void){

    G8RTOS_WaitSemaphore(&sem_I2C);
    uint8_t multi_switches = ~PCA9555_GetInput_Old();
    G8RTOS_SignalSemaphore(&sem_I2C);

    bool sw4_state = (multi_switches & 0x10);
    bool sw3_state = (multi_switches & 0x08);
    bool sw2_state = (multi_switches & 0x04);
    bool sw1_state = (multi_switches & 0x02);

    if(sw1_state){
        change_channel = true;
    }else{
        change_channel = false;
    }

    if(sw2_state){
        volume_adjust = true;
    }else{
        volume_adjust = false;
    }

    if(sw1_state && !sw1_pressed){
        sw1_pressed = true;
        // here
    }else if(!sw1_state && sw1_pressed){
        sw1_pressed = false;
    }

    if(sw2_state && !sw2_pressed){
        sw2_pressed = true;
        // here

    }else if(!sw2_state && sw2_pressed){
        sw2_pressed = false;
    }

    if(sw3_state && !sw3_pressed){
        sw3_pressed = true;
        // here
        speaker_on = !speaker_on;
        if(speaker_on){
            GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_3, 0xFF);
        }else{
            GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_3, 0x00);
        }


    }else if(!sw3_state && sw3_pressed){
        sw3_pressed = false;
    }

    if(sw4_state && !sw4_pressed){
        sw4_pressed = true;
        // here


        channel_index++;

        if(channel_index > AVAILABLE_CHANNELS-1){
            channel_index = 0;
        }
        selected_channel = channels[channel_index];
        selected_channel->updated = true;
        channel_change = true;

//        selected_channel->modulation =
//            (modulation_t)((selected_channel->modulation + 1) % MOD_MAX);
//        channel_change = true;


    }else if(!sw4_state && sw4_pressed){
        sw4_pressed = false;
    }

    G8RTOS_KillSelf();
}



//===============================Background Threads=================================

//===============================Periodic Threads=================================
void Poll_Joystick(void){
    int16_t joyData[2];
    uint32_t packet = 0;

    G8RTOS_WaitSemaphore(&sem_I2C);
    JOYSTICK_GetXY(joyData);
    G8RTOS_SignalSemaphore(&sem_I2C);
    packet = ((uint32_t)joyData[0] << 16) | ((uint32_t)joyData[1] & 0xFFFF);
    G8RTOS_WriteFIFO(0, packet);
    return;
}

//===============================Periodic Threads=================================

//===============================Aperiodic Threads================================
void Mic_Handler() {
    ADCIntClear(ADC0_BASE, 1);

}

uint8_t count = 2;

void UART_DMA_Handler(void){
    uint32_t uartStatus = UARTIntStatus(UART4_BASE, true);
    UARTIntClear(UART4_BASE, uartStatus);

    if(uDMAErrorStatusGet()) {
        uDMAErrorStatusClear();
        return;
    }
//
//    bool UARTchannelEnabled = uDMAChannelIsEnabled(UDMA_CH18_UART4RX);
//
//    uint32_t UARTpriMode = uDMAChannelModeGet(UDMA_CH18_UART4RX | UDMA_PRI_SELECT);
////    uint32_t UARTaltMode = uDMAChannelModeGet(UDMA_CH18_UART4RX | UDMA_ALT_SELECT);
//
//    uint32_t UARTpriSize = uDMAChannelSizeGet(UDMA_CH18_UART4RX | UDMA_PRI_SELECT);
////    uint32_t UARTaltSize = uDMAChannelSizeGet(UDMA_CH18_UART4RX | UDMA_ALT_SELECT);
//
//    if(UARTpriMode == UDMA_MODE_STOP){
//        UARTprintf("UART DONE:  \%x    \%x   \%x     \%x  \n", audioBufferA[0], audioBufferA[1], audioBufferA[2], audioBufferA[3]);
//        // buffer A is full and ready for ssi
//        bufferReady[0] = true;
//        currentDMABuffer = 1;
//
//        csAsserted = true;
//
//        uDMAChannelTransferSet(UDMA_CH18_UART4RX | UDMA_PRI_SELECT,
//                               UDMA_MODE_BASIC,
//                               (void *)(UART4_BASE + 0x000),
//                               (void *)audioBufferA,
//                               2);
////
////        if(!UARTchannelEnabled) {
////            uDMAChannelEnable(UDMA_CH18_UART4RX);
////        }
//
//        if(count != 0){
//            GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, 0x00); // turn on CS
//            uDMAChannelEnable(UDMA_CH13_SSI2TX);
////            uDMAChannelRequest(UDMA_CH30_SW);
//            count--;
//        }
//    }

}




void SSI2_DMA_Handler(void) {
    uint32_t ssiStatus = SSIIntStatus(SSI2_BASE, true);
    SSIIntClear(SSI2_BASE, ssiStatus);
//    GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, 0xFF);
//    ssiDMAActive = false;
//    SSIDMADisable(SSI2_BASE, SSI_DMA_TX);
//    uint32_t ssiStatus = SSIIntStatus(SSI2_BASE, true);
//    SSIIntClear(SSI2_BASE, ssiStatus);
//
//    uint32_t int_stat = uDMAIntStatus();
//    uDMAIntClear(int_stat);
//
//    uint32_t ssiStatus = SSIIntStatus(SSI2_BASE, true);
//    SSIIntClear(SSI2_BASE, ssiStatus);
//
//    uint32_t ssiMode = uDMAChannelModeGet(UDMA_CH30_SW | UDMA_PRI_SELECT);
//    if (ssiMode == UDMA_MODE_STOP) {
//
//        UARTprintf("SSI DONE \n");
//
//
//        GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, 0xFF);
//        uDMAChannelTransferSet(UDMA_CH13_SSI2TX | UDMA_PRI_SELECT,
//                               UDMA_MODE_BASIC,
//                                   (void *)audioBufferA,
//                                   (void *)(SSI2_BASE + 0x008),
//                                   (AUDIO_BUFFER_SIZE/2));
//        csAsserted = false;
//        ssiDMAActive = false;
//        uDMAChannelEnable(UDMA_CH18_UART4RX);
//        uDMAChannelDisable(UDMA_CH13_SSI2TX);

//        SSIIntDisable(SSI2_BASE, SSI_TXEOT  |
//                                 SSI_TXFF   |
//                                 SSI_RXFF   |
//                                 SSI_DMATX  |
//                                 SSI_DMARX  |
//                                 SSI_RXTO   |
//                                 SSI_RXOR
//                                    );

//    }
}

void uDMA_Channel_SSI_Handler(void){
    SSI2_DMA_Handler();
}


void DAC_Timer_Handler(void){
    uint32_t status = TimerIntStatus(TIMER1_BASE, true);
    TimerIntClear(TIMER1_BASE, status);

}


void GPIOE_Handler(void){
    GPIOIntClear(GPIO_PORTE_BASE, GPIO_INT_PIN_4);
    G8RTOS_AddThread(Read_Buttons, 3, "Read buttons");

}

void GPIOD_Handler(void){
    GPIOIntClear(GPIO_PORTD_BASE, GPIO_INT_PIN_2);

}

void UART_Beagle_Handler(void){
    return;
}

void UART_BLE_Handler(void){
    uint32_t status = UARTIntStatus(UART3_BASE, true);
    UARTIntClear(UART3_BASE, status);

}

//===============================Aperiodic Threads================================

/********************************Public Functions***********************************/
