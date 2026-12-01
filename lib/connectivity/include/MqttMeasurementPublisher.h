#pragma once

#include "Types.h"

#include <BatteryTypes.h>
#include <MqttClientService.h>

/**
 * @file MqttMeasurementPublisher.h
 * @brief Defines the MQTT publisher for RoomClimateNode measurements.
 */

/**
 * @brief Publishes room climate measurements via MQTT.
 *
 * Maps application-specific temperature, humidity, and battery level
 * measurements to their corresponding MQTT topics and payloads.
 *
 * The actual MQTT communication is delegated to MqttClientService.
 */
class MqttMeasurementPublisher
{
    private:
        MqttClientService& mqttClientService;

    public:

        /**
         * @brief Constructs an MQTT measurement publisher.
         *
         * @param mqttClientService MQTT service responsible for message transmission.
         */
        MqttMeasurementPublisher(MqttClientService& mqttClientService) : mqttClientService(mqttClientService) {}

        /**
         * @brief Publishes the temperature measurement via MQTT.
         *
         * @param temperature Temperature in degrees Celsius.
         * @return true if the MQTT publish operation succeeds, otherwise false.
         */
        bool publishTemperature(Temperature temperature) const;

        /**
         * @brief Publishes the relative humidity measurement via MQTT.
         *
         * @param humidity Relative humidity in percent.
         * @return true if the MQTT publish operation succeeds, otherwise false.
         */
        bool publishHumidity(Humidity humidity) const;

        /**
         * @brief Publishes the battery level measurement via MQTT.
         *
         * @param batteryLevel Battery level in percent.
         * @return true if the MQTT publish operation succeeds, otherwise false.
         */
        bool publishBatteryLevel(BatteryLevel batteryLevel) const;
};