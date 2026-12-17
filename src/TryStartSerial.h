#ifndef TRYSTARTSERIAL_H_
#define TRYSTARTSERIAL_H_

#include <Arduino.h>

#ifndef LED_BUILTIN
#define LED_BUILTIN -1
#endif  // !LED_BUILTIN

bool inline try_start_serial(const char *start_msg, int wait_secs=2)
{
    constexpr int FLASHES=3;

    if constexpr (LED_BUILTIN >= 0)pinMode(LED_BUILTIN, OUTPUT);
    for (int cnt=0; cnt < FLASHES; cnt++)
    {
        if constexpr (LED_BUILTIN >= 0)digitalWrite(LED_BUILTIN, HIGH);
        delay(100);
        if constexpr (LED_BUILTIN >= 0)digitalWrite(LED_BUILTIN, LOW);
        delay(100);
    }
    Serial.begin(115200);
    unsigned long max_time=millis() + wait_secs * 1000;

    while (!Serial && millis() < max_time)
    {
        delay(10);  // poll again after a short time...
    }
    delay(250); // wait just a bit to make sure everything is settled
    Serial.println(start_msg);

    return static_cast<bool>(Serial); // report whether a host is actually connected
}

#endif  // TRYSTARTSERIAL_H_
