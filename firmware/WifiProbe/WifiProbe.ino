#include <WiFi.h>
#include <wifi_conf.h>
#include "Detector.h"
#include "secrets.h"

Detector detector;
uint32_t lastJoinFinished;

void joinLabNetwork() {
    WiFi.begin(labSsid, labPassword);
    lastJoinFinished = millis();
}

void logEvent(uint32_t now, const char* event) {
    Serial.print(now);
    Serial.print(',');
    Serial.println(event);
}

void setup() {
    Serial.begin(115200);
    joinLabNetwork();
}

void loop() {
    const bool connected = wifi_is_connected_to_ap() == RTW_SUCCESS;
    const uint32_t now = millis();
    const Observation result = detector.sample(now, connected);
    if (result.event) logEvent(now, result.event);
    if (result.alert) logEvent(now, "ALERT_DISCONNECT_BURST");

    if (!connected && now - lastJoinFinished >= 10000) {
        joinLabNetwork();
    }
    delay(250);
}
