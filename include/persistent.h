#ifndef SQUATARA_PERSISTENT_H
#define SQUATARA_PERSISTENT_H

Preferences inline preferences;

constexpr const char *LOG_LEVEL_KEY = "log-level";
constexpr const char *THRESHOLD_KEY = "threshold";
constexpr const char *BATTERY_KEY = "battery";
constexpr const char *BUZZTIME_KEY = "buzztime";
constexpr const char *HYSTERESIS_KEY = "hysteresis";

static void setup_log_level()
{
    if (!preferences.isKey(LOG_LEVEL_KEY)) preferences.putUChar(LOG_LEVEL_KEY, static_cast<uint8_t>(LogLevel::None));
    Logger.setLevel(static_cast<LogLevel>(preferences.getUChar(LOG_LEVEL_KEY, static_cast<uint8_t>(LogLevel::None))));
}

static void setup_persistent()
{
    if (!preferences.isKey(THRESHOLD_KEY)) preferences.putUChar(THRESHOLD_KEY, 75 /* % */);
    if (!preferences.isKey(BATTERY_KEY)) preferences.putUChar(BATTERY_KEY, true /* battery present */);
    if (!preferences.isKey(BUZZTIME_KEY)) preferences.putFloat(BUZZTIME_KEY, 2.0/* seconds */);
    if (!preferences.isKey(HYSTERESIS_KEY)) preferences.putUChar(HYSTERESIS_KEY, 5 /* % */);
}

#endif //SQUATARA_PERSISTENT_H
