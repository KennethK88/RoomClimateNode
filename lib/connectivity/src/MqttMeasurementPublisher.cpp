#include "MqttMeasurementPublisher.h"

#include <cstddef>
#include <cmath>
#include <cstdio>

namespace
{
    constexpr size_t SIZE_PAYLOAD = 10;
    const char* temperatureTopic = MQTT_BASE_TOPIC "/temperature";
    const char* humidityTopic = MQTT_BASE_TOPIC "/humidity";
    const char* batteryLevelTopic = MQTT_BASE_TOPIC "/battery_level";
}

bool MqttMeasurementPublisher::publishTemperature(Temperature temperature) const
{
    char temperaturePayload[SIZE_PAYLOAD];
    std::snprintf(temperaturePayload, SIZE_PAYLOAD, "%.1f", temperature);
    return mqttClientService.publish(temperatureTopic, temperaturePayload, true);
}

bool MqttMeasurementPublisher::publishHumidity(Humidity humidity) const
{
    char humidityPayload[SIZE_PAYLOAD];
    std::snprintf(humidityPayload, SIZE_PAYLOAD, "%d", static_cast<int>(std::round(humidity)));
    return mqttClientService.publish(humidityTopic, humidityPayload, true);
}

bool MqttMeasurementPublisher::publishBatteryLevel(BatteryLevel batteryLevel) const
{
    char batteryLevelPayload[SIZE_PAYLOAD];
    std::snprintf(batteryLevelPayload, SIZE_PAYLOAD, "%d", static_cast<int>(batteryLevel));
    return mqttClientService.publish(batteryLevelTopic, batteryLevelPayload, true);
}