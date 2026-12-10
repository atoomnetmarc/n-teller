/*
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <Arduino.h>

#include <ConfigStore.h>
#include <esp8266/LittleFsFileStorage.h>

class AppConfig {
public:
    AppConfig();

    bool begin();

    const char *hostname() const;
    const char *mqttBroker() const;
    uint16_t mqttPort() const;
    const char *checkedInTopic() const;
    const char *stateTopic() const;

    size_t wifiNetworkCount() const;
    const config::WifiNetwork &wifiNetwork(size_t index) const;
    bool saveWifi(const char *ssid, const char *password);

    bool setMqttBroker(const char *value);
    bool setMqttPort(uint16_t value);
    bool setCheckedInTopic(const char *value);
    bool setStateTopic(const char *value);
    bool setMqtt(const char *broker, uint16_t port, const char *checkedInTopic, const char *stateTopic);

    const char *displayColor() const;
    bool setDisplayColor(const char *value);

    config::ConfigStore &store();

private:
    class MqttExtension : public config::Extension {
    public:
        const char *name() const override;
        bool load(config::Storage &storage) override;
        bool save(config::Storage &storage) const override;
        void clear() override;

        char broker[65] = "revspace.nl";
        char checkedInTopic[65] = "revspace/doorduino/checked-in";
        char stateTopic[65] = "revspace/state";
        uint16_t port = 1883;
        char displayColor[16] = "blue";
    };

    config::esp8266::LittleFsFileStorage mStorage;
    config::ConfigStore mStore;
    MqttExtension mExtension;
};

extern AppConfig appConfig;
