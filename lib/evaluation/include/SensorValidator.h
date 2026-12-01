#pragma once

#include "Measurements.h"
#include "ValidationResults.h"

/**
 * @file SensorValidator.h
 * @brief Defines the validation component for RoomClimateNode measurements.
 */

/**
 * @brief Validates temperature, humidity, and battery level measurements.
 *
 * Evaluates sensor measurements against defined validation rules
 * to identify uninitialized, erroneous, or out-of-range values.
 *
 * Temperature and humidity validation limits are based on the
 * specified measurement ranges of the SHT31 sensor.
 *
 * The validation results are provided as individual flags within a
 * ValidationResults structure, allowing each measurement to be
 * evaluated independently.
 * 
 * Non-finite temperature and humidity values (NaN and infinity)
 * are considered invalid.
 */
class SensorValidator
{
    private:

        /**
         * @brief Validates the temperature measurement.
         *
         * @param measurements Measurement values to validate.
         * @param validationResults Structure receiving the validation result.
         */
        void validateTemperature(const Measurements& measurements, ValidationResults& validationResults) const;

        /**
         * @brief Validates the relative humidity measurement.
         *
         * @param measurements Measurement values to validate.
         * @param validationResults Structure receiving the validation result.
         */   
        void validateHumidity(const Measurements& measurements, ValidationResults& validationResults) const;

        /**
         * @brief Validates the battery level measurement.
         *
         * @param measurements Measurement values to validate.
         * @param validationResults Structure receiving the validation result.
         */
        void validateBatteryLevel(const Measurements& measurements, ValidationResults& validationResults) const;

    public:

        /**
         * @brief Validates all measurements and returns their validation results.
         *
         * Evaluates temperature, relative humidity, and battery level
         * measurements independently.
         *
         * @param measurements Measurement values to validate.
         * @return Validation results for all measurements.
         */
        ValidationResults validateAllSensors(const Measurements& measurements) const;
};