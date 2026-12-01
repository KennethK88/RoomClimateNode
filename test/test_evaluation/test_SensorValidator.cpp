#include <SensorValidator.h>
#include <BatteryConstants.h>
#include <CommonSensorConstants.h>

#include <unity.h>
#include <limits>

namespace
{
    constexpr BatteryLevel BATTERY_LEVEL_DUMMY_VALID = 50;
}

void test_all_sensors_not_initialized_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_NOT_INITIALIZED;
    measurements.humidity = SensorConstants::HUMIDITY_NOT_INITIALIZED;
    measurements.batteryLevel = BatteryConstants::BATTERY_LEVEL_NOT_INITIALIZED;
    
    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);

    // Assert
    TEST_ASSERT_FALSE(validationResults.temperatureValid);
    TEST_ASSERT_FALSE(validationResults.humidityValid);
    TEST_ASSERT_FALSE(validationResults.batteryLevelValid);
}

void test_all_sensors_valid_values_should_be_valid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_DUMMY_VALID;
    measurements.humidity = SensorConstants::HUMIDITY_DUMMY_VALID;
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;
    
    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);

    // Assert
    TEST_ASSERT_TRUE(validationResults.temperatureValid);
    TEST_ASSERT_TRUE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_temperature_not_initialized_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_NOT_INITIALIZED;
    measurements.humidity = SensorConstants::HUMIDITY_DUMMY_VALID;
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;
    
    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);

    // Assert
    TEST_ASSERT_FALSE(validationResults.temperatureValid);
    TEST_ASSERT_TRUE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_temperature_equals_max_valid_should_be_valid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_MAX_VALID;
    measurements.humidity = SensorConstants::HUMIDITY_DUMMY_VALID;
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_TRUE(validationResults.temperatureValid);
    TEST_ASSERT_TRUE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_temperature_equals_min_valid_should_be_valid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_MIN_VALID;
    measurements.humidity = SensorConstants::HUMIDITY_DUMMY_VALID;
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_TRUE(validationResults.temperatureValid);
    TEST_ASSERT_TRUE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_temperature_equals_nan_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = std::numeric_limits<Temperature>::quiet_NaN();
    measurements.humidity = SensorConstants::HUMIDITY_DUMMY_VALID;
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_FALSE(validationResults.temperatureValid);
    TEST_ASSERT_TRUE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_temperature_below_min_valid_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_MIN_VALID - 0.5f;
    measurements.humidity = SensorConstants::HUMIDITY_DUMMY_VALID;
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_FALSE(validationResults.temperatureValid);
    TEST_ASSERT_TRUE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_temperature_above_max_valid_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_MAX_VALID + 0.5f;
    measurements.humidity = SensorConstants::HUMIDITY_DUMMY_VALID;
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_FALSE(validationResults.temperatureValid);
    TEST_ASSERT_TRUE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_temperature_measurement_error_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_MEASUREMENT_ERROR;
    measurements.humidity = SensorConstants::HUMIDITY_DUMMY_VALID;
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;
    
    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);

    // Assert
    TEST_ASSERT_FALSE(validationResults.temperatureValid);
    TEST_ASSERT_TRUE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_humidity_not_initialized_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_DUMMY_VALID;
    measurements.humidity = SensorConstants::HUMIDITY_NOT_INITIALIZED;
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_TRUE(validationResults.temperatureValid);
    TEST_ASSERT_FALSE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_humidity_equals_max_valid_should_be_valid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_DUMMY_VALID;
    measurements.humidity = SensorConstants::HUMIDITY_MAX_VALID;
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_TRUE(validationResults.temperatureValid);
    TEST_ASSERT_TRUE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_humidity_equals_min_valid_should_be_valid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_DUMMY_VALID;
    measurements.humidity = SensorConstants::HUMIDITY_MIN_VALID;
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_TRUE(validationResults.temperatureValid);
    TEST_ASSERT_TRUE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_humidity_equals_nan_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_DUMMY_VALID;
    measurements.humidity = std::numeric_limits<Humidity>::quiet_NaN();
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_TRUE(validationResults.temperatureValid);
    TEST_ASSERT_FALSE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_humidity_below_min_valid_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_DUMMY_VALID;
    measurements.humidity = SensorConstants::HUMIDITY_MIN_VALID - 0.5f;
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_TRUE(validationResults.temperatureValid);
    TEST_ASSERT_FALSE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_humidity_above_max_valid_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_DUMMY_VALID;
    measurements.humidity = SensorConstants::HUMIDITY_MAX_VALID + 0.5f;
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_TRUE(validationResults.temperatureValid);
    TEST_ASSERT_FALSE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_humidity_measurement_error_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_DUMMY_VALID;
    measurements.humidity = SensorConstants::HUMIDITY_MEASUREMENT_ERROR;
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_TRUE(validationResults.temperatureValid);
    TEST_ASSERT_FALSE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_battery_level_not_initialized_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_DUMMY_VALID;
    measurements.humidity = SensorConstants::HUMIDITY_DUMMY_VALID;
    measurements.batteryLevel = BatteryConstants::BATTERY_LEVEL_NOT_INITIALIZED;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_TRUE(validationResults.temperatureValid);
    TEST_ASSERT_TRUE(validationResults.humidityValid);
    TEST_ASSERT_FALSE(validationResults.batteryLevelValid);
}

void test_battery_level_equals_max_valid_should_be_valid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_DUMMY_VALID;
    measurements.humidity = SensorConstants::HUMIDITY_DUMMY_VALID;
    measurements.batteryLevel = BatteryConstants::BATTERY_LEVEL_MAX;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_TRUE(validationResults.temperatureValid);
    TEST_ASSERT_TRUE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_battery_level_equals_min_valid_should_be_valid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_DUMMY_VALID;
    measurements.humidity = SensorConstants::HUMIDITY_DUMMY_VALID;
    measurements.batteryLevel = BatteryConstants::BATTERY_LEVEL_MIN;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_TRUE(validationResults.temperatureValid);
    TEST_ASSERT_TRUE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_battery_level_above_max_valid_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_DUMMY_VALID;
    measurements.humidity = SensorConstants::HUMIDITY_DUMMY_VALID;
    measurements.batteryLevel = BatteryConstants::BATTERY_LEVEL_MAX + 1;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_TRUE(validationResults.temperatureValid);
    TEST_ASSERT_TRUE(validationResults.humidityValid);
    TEST_ASSERT_FALSE(validationResults.batteryLevelValid);
}

void test_temperature_equals_positive_infinity_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = std::numeric_limits<Temperature>::infinity();
    measurements.humidity = SensorConstants::HUMIDITY_DUMMY_VALID;
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_FALSE(validationResults.temperatureValid);
    TEST_ASSERT_TRUE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_temperature_equals_negative_infinity_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = -std::numeric_limits<Temperature>::infinity();
    measurements.humidity = SensorConstants::HUMIDITY_DUMMY_VALID;
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_FALSE(validationResults.temperatureValid);
    TEST_ASSERT_TRUE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_humidity_equals_positive_infinity_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_DUMMY_VALID;
    measurements.humidity = std::numeric_limits<Humidity>::infinity();
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_TRUE(validationResults.temperatureValid);
    TEST_ASSERT_FALSE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}

void test_humidity_equals_negative_infinity_should_be_invalid()
{
    // Arrange
    SensorValidator sensorValidator;
    Measurements measurements;

    measurements.temperature = SensorConstants::TEMPERATURE_DUMMY_VALID;
    measurements.humidity = -std::numeric_limits<Humidity>::infinity();
    measurements.batteryLevel = BATTERY_LEVEL_DUMMY_VALID;

    // Act
    ValidationResults validationResults = sensorValidator.validateAllSensors(measurements);
    
    // Assert
    TEST_ASSERT_TRUE(validationResults.temperatureValid);
    TEST_ASSERT_FALSE(validationResults.humidityValid);
    TEST_ASSERT_TRUE(validationResults.batteryLevelValid);
}