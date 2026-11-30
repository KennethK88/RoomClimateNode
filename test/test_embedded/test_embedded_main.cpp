#include <Arduino.h> 
#include <unity.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

void setUp()
{

}

void tearDown()
{

}

// SHT31Driver
void test_sht31_driver_should_measure_room_temperature_range();
void test_sht31_driver_should_measure_room_humidity_range();

void setup()
{  
    vTaskDelay(pdMS_TO_TICKS(5000));
    UNITY_BEGIN();

    // SHT31Driver
    RUN_TEST(test_sht31_driver_should_measure_room_temperature_range);
    RUN_TEST(test_sht31_driver_should_measure_room_humidity_range);

    UNITY_END();
}

void loop()
{

}