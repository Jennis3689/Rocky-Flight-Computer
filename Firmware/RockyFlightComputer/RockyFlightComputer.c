#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "pico/binary_info.h"
#include <string.h>


// SPI Defines
// We are going to use SPI 0, and allocate it to the following GPIO pins
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
// #define SPI_PORT spi0
// #define PIN_MISO 16
// #define PIN_CS   17
// #define PIN_SCK  18
// #define PIN_MOSI 19



// int main()
// {
//     stdio_init_all();

//     // SPI initialisation. This example will use SPI at 1MHz.
//     spi_init(SPI_PORT, 1000*1000);
//     gpio_set_function(PIN_MISO, GPIO_FUNC_SPI);
//     gpio_set_function(PIN_CS,   GPIO_FUNC_SIO);
//     gpio_set_function(PIN_SCK,  GPIO_FUNC_SPI);
//     gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);
    
//     // Chip select is active-low, so we'll initialise it to a driven-high state
//     gpio_set_dir(PIN_CS, GPIO_OUT);
//     gpio_put(PIN_CS, 1);
//     // For more examples of SPI use see https://github.com/raspberrypi/pico-examples/tree/master/spi

//     while (true) {
//         printf("Hello, world!\n");
//         sleep_ms(1000);
//     }
// }

#define SPI_PORT spi0
#define PIN_MISO 0
#define PIN_SCK  2
#define PIN_MOSI 3
#define PIN_CSBARO 17
#define PIN_CSGYRO 1

// #define PIN_PYRO1 
// #define PIN_PYRO2
// #define PIN_SERVO1
// #define PIN_SERVO2
// #define PIN_SERVO3


// Barometer Variables:
#define READ_BIT 0x80

int main() {
    stdio_init_all();

   

    // SPI initialisation. This example will use SPI at 1MHz.
    spi_init(SPI_PORT, 1000*1000);
    gpio_set_function(PIN_MISO, GPIO_FUNC_SPI);
    gpio_set_function(PIN_SCK,  GPIO_FUNC_SPI);
    gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);
    
    // Chip select is active-low, so we'll initialise it to a driven-high state
    gpio_set_function(PIN_CSBARO, GPIO_FUNC_SIO);
    gpio_set_dir(PIN_CSBARO, GPIO_OUT);


    gpio_set_function(PIN_CSGYRO, GPIO_FUNC_SIO);
    gpio_set_dir(PIN_CSGYRO, GPIO_OUT);


    
   

}


// low level helper functions
void chipSelect(int pin){
    gpio_put(pin, 0);
}

void chipDeselect(int pin){
    gpio_put(pin,1);
}

static void readRegister(int target, uint8_t reg, uint8_t *data, int length) {
    reg = reg / READ_BIT;
    chipSelect(target);
    spi_write_blocking(SPI_PORT, &reg, 1);
    spi_read_blocking(SPI_PORT, 0, data, length);
    chipDeselect(target);

}

static void writeRegister(int target, uint8_t reg, uint8_t data) {
    
    
    chipSelect(target);
    spi_write_blocking(SPI_PORT, &reg, 1);
    chipDeselect(target);
    sleep_ms(10);
}

//high level functions for output control and input control
int firePyro(int pyroPin) {
    gpio_put(pyroPin, 1);
    sleep_ms(2000);
    gpio_put(pyroPin, 0);
    return 1;
}

// read out the CHIP_ID register and check that it is not all 0
//  read out the STATUS register and check that status_nvm_rdy==1, status_nvm_err == 0
//  read out the INT_STATUS.por register field and check that it is set to 1; that means INT_STATUS==0x10
static void initBarometer() {
    uint8_t chip_id;
    uint8_t status;
    uint8_t int_status;
    
    readRegister(PIN_CSBARO, 0x01, &chip_id, 1);
    readRegister(PIN_CSBARO, 0x28, &status, 1);
    readRegister(PIN_CSBARO, 0x27, &int_status, 1);

    if (status == 1 && int_status == 1){
        //continue init

        // The BMP581 can either measure temperature only, or both temperature and pressure. Pressure-only measurement is
        // not supported, as temperature data is needed for the temperature compensation of the pressure data.4
        // Pressure and temperature will be measured if any of these conditions is true:
        //  OSR_CONFIG.press_en ==1, or
        //  FIFO_SEL.fifo_frame_sel == 0b10, or
        //  FIFO_SEL.fifo_frame_sel == 0b11
        // If none of these settings is made, the sensor will measure temperature only
        writeRegister(PIN_CSBARO, 0x18, 0b10); // Write FIFO_SEL.fifo_frame_sel to 0b10. (still not idea what that means)
        



    } else {
        printf("BMP581 is not ready.. reinitializing...");
        sleep_ms(10);
        initBarometer();
    }


}




