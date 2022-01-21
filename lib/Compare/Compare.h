/**
 * @file compare.h
 * @author Joscha Wagner (joscha@nebensound.com)
 * @brief lib to compare values
 *
 * Copyright (c) Nebensound GmbH 2022
 *
 */
#pragma once
#include <Arduino.h>

namespace Compare
{
    typedef enum
    {
        NoCompare,
        MinCompare,
        MaxCompare,
        AllCompare
    } LimitMode;

    struct compare_result
    {
        struct MinStruct
        {
            bool trigger;
            bool release;
        };
        MinStruct min;
        struct MaxStruct
        {
            bool trigger;
            bool release;
        };
        MaxStruct max;
    };

    template <typename T>
    struct Limit
    {
        LimitMode mode;
        T min;
        T min_release;
        T max;
        T max_release;
    };

    /**
     * @brief function to compare a value to a max
     *
     * @tparam T
     * @param value the value that is compared
     * @param limit
     * @return compare_result
     */
    template <typename T>
    compare_result calc(T value, Limit<T> limit)
    {
        compare_result result;
        switch (limit.mode)
        {
        case MaxCompare:
            result.min.release = true;
            result.min.trigger = true;
            result.max.trigger = value > limit.max;
            result.max.release = value < limit.max_release;
            return result;
        case MinCompare:
            result.max.release = true;
            result.max.trigger = true;
            result.min.trigger = value < limit.min;
            result.min.release = value > limit.min_release;
            return result;
        case AllCompare:
            result.min.trigger = value < limit.min;
            result.min.release = value > limit.min_release;
            result.max.trigger = value > limit.max;
            result.max.release = value < limit.max_release;
            return result;
        default:
            result.max.release = true;
            result.max.trigger = true;
            result.min.release = true;
            result.min.trigger = true;
            return result;
        }
    }

    /**
     * @brief function to compare a value to a max
     *
     * @tparam T
     * @param value the value that is compared
     * @param max maximum
     * @param max_release
     * @return compare_result
     */
    template <typename T>
    inline compare_result calcmax(T value, T max, T max_release) { return calc<T>(value, {MaxCompare, max, max_release, max, max_release}); };

    /**
     * @brief function to compare a value to a max
     *
     * @tparam T
     * @param value the value that is compared
     * @param max maximum
     * @return compare_result
     */
    template <typename T>
    inline compare_result calcmax(T value, T max) { return calcmax(value, max, max); }

    /**
     * @brief function to compare a value to a max
     *
     * @tparam T
     * @param value the value that is compared
     * @param min minimum
     * @param min_release
     * @return compare_result
     */
    template <typename T>
    inline compare_result calcmin(T value, T min, T min_release) { return calc<T>(value, {MinCompare, min, min_release, min, min_release}); };

    /**
     * @brief function to compare a value to a max
     *
     * @tparam T
     * @param value the value that is compared
     * @param min minimum
     * @return compare_result
     */
    template <typename T>
    inline compare_result calcmin(T value, T min) { return calcmin(value, min, min); }

    /**
     * @brief function to compare a value to a max
     *
     * @tparam T
     * @param value the value that is compared
     * @param min minimum
     * @param min_release
     * @param max minimum
     * @param max_release
     * @return compare_result
     */
    template <typename T>
    inline compare_result calc(T value, T min, T min_release, T max, T max_release) { return calc<T>(value, {MinCompare, min, min_release, max, max_release}); };

    /**
     * @brief function to compare a value to a max
     *
     * @tparam T
     * @param value the value that is compared
     * @param min minimum
     * @param min_release
     * @param max minimum
     * @param max_release
     * @return compare_result
     */
    template <typename T>
    inline compare_result calc(T value, T min, T max) { return calc(value, min, min, max, max); }

    /**
     * @brief returns a String with a meassage like "Signal 1 is smaller then 4.00V (3.80V)"
     *
     * @tparam T
     * @param value The value
     * @param limit a limit object
     * @param signalname the signal name
     * @param unit
     * @param indent
     * @param persition
     * @return String
     */
    template <typename T>
    inline String print(T value, Limit<T> limit, String signalname, String unit, bool indent = false, unsigned int persition = 3)
    {
        String result;
        compare_result compare_result = calc(value, limit);
        result = (indent) ? "   " : "";
        String minText;
        minText = signalname + " is smaller than " + String(limit.min, persition) + unit + " (" + String(value, persition) + unit + ")";
        String maxText;
        maxText = signalname + " is bigger than " + String(limit.max, persition) + unit + " (" + String(value, persition) + unit + ")";
        switch (limit.mode)
        {
        case MaxCompare:
            result = (compare_result.max.trigger) ? result + maxText : "";
            return result;
        case MinCompare:
            result = (compare_result.min.trigger) ? result + minText : "";
            return result;
        case AllCompare:
            if (compare_result.min.trigger)
                result = result + minText;
            else if (compare_result.max.trigger)
                result = result + maxText;
            else
                result = "";
            return result;
        default:
            return "";
        }
    }
} // namespace compare
