/*
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 */

#include "AppConfig.h"

#include <ESP8266WiFi.h>

#include <cstdio>
#include <cstring>

namespace {
    void copyString(char *out, size_t outSize, const char *value) {
        if (outSize == 0) {
            return;
        }
        if (value == nullptr) {
            out[0] = '\0';
            return;
        }
        std::strncpy(out, value, outSize - 1);
        out[outSize - 1] = '\0';
    }

    bool isDisplayColor(const char *value) {
        if (value == nullptr) {
            return false;
        }
        static const char *colors[] = {
            "blue", "green", "jade", "orange", "red", "yellow", "white", "amber",
        };
        for (size_t i = 0; i < sizeof(colors) / sizeof(colors[0]); ++i) {
            if (std::strcmp(value, colors[i]) == 0) {
                return true;
            }
        }
        return false;
    }
}

AppConfig appConfig;

AppConfig::AppConfig()
    : mStore(mStorage) {
}

const char *AppConfig::MqttExtension::name() const {
    return "nteller";
}

bool AppConfig::MqttExtension::load(config::Storage &storage) {
    char buffer[128];
    if (storage.getString("mqtt_broker", buffer, sizeof(buffer))) {
        copyString(broker, sizeof(broker), buffer);
    }
    if (storage.getString("mqtt_checked_in_topic", buffer, sizeof(buffer))) {
        copyString(checkedInTopic, sizeof(checkedInTopic), buffer);
    }
    if (storage.getString("mqtt_state_topic", buffer, sizeof(buffer))) {
        copyString(stateTopic, sizeof(stateTopic), buffer);
    }
    if (storage.getString("display_color", buffer, sizeof(buffer)) && isDisplayColor(buffer)) {
        copyString(displayColor, sizeof(displayColor), buffer);
    }
    port = static_cast<uint16_t>(storage.getInt("mqtt_port", port));
    return true;
}

bool AppConfig::MqttExtension::save(config::Storage &storage) const {
    bool ok = storage.putString("mqtt_broker", broker);
    ok = storage.putString("mqtt_checked_in_topic", checkedInTopic) && ok;
    ok = storage.putString("mqtt_state_topic", stateTopic) && ok;
    ok = storage.putInt("mqtt_port", port) && ok;
    ok = storage.putString("display_color", displayColor) && ok;
    return ok;
}

void AppConfig::MqttExtension::clear() {
    copyString(broker, sizeof(broker), "revspace.nl");
    copyString(checkedInTopic, sizeof(checkedInTopic), "revspace/doorduino/checked-in");
    copyString(stateTopic, sizeof(stateTopic), "revspace/state");
    port = 1883;
    copyString(displayColor, sizeof(displayColor), "blue");
}

bool AppConfig::begin() {
    String mac = WiFi.macAddress();
    mac.replace(":", "");
    mac.toLowerCase();
    const char *suffix = mac.length() >= 6 ? mac.c_str() + mac.length() - 6 : mac.c_str();
    char defaultHostname[33];
    std::snprintf(defaultHostname, sizeof(defaultHostname), "nteller-%s", suffix);

    if (!mStorage.begin()) {
        return false;
    }

    if (!mStore.begin(&mExtension)) {
        return false;
    }

    mStore.setDefaultHostname(defaultHostname);
    const char *stored = mStore.hostname();
    if (std::strncmp(stored, "nteller-", 8) == 0 && std::strlen(stored) == 20) {
        mStore.setHostname("");
    }

    if (mStore.wifiNetworkCount() == 0 || mStore.wifiNetwork(0).ssid[0] == '\0') {
        const String ssid = WiFi.SSID();
        const String password = WiFi.psk();
        if (ssid.length() > 0) {
            saveWifi(ssid.c_str(), password.c_str());
        }
    }

    return true;
}

const char *AppConfig::hostname() const {
    return mStore.hostname();
}

const char *AppConfig::mqttBroker() const {
    return mExtension.broker;
}

uint16_t AppConfig::mqttPort() const {
    return mExtension.port;
}

const char *AppConfig::checkedInTopic() const {
    return mExtension.checkedInTopic;
}

const char *AppConfig::stateTopic() const {
    return mExtension.stateTopic;
}

size_t AppConfig::wifiNetworkCount() const {
    return mStore.wifiNetworkCount();
}

const config::WifiNetwork &AppConfig::wifiNetwork(size_t index) const {
    return mStore.wifiNetwork(index);
}

bool AppConfig::saveWifi(const char *ssid, const char *password) {
    config::WifiNetwork network{};
    copyString(network.ssid, sizeof(network.ssid), ssid);
    copyString(network.pass, sizeof(network.pass), password);
    return mStore.setWifiNetworks(&network, 1);
}

bool AppConfig::setMqttBroker(const char *value) {
    copyString(mExtension.broker, sizeof(mExtension.broker), value);
    return mExtension.save(mStorage);
}

bool AppConfig::setMqttPort(uint16_t value) {
    mExtension.port = value;
    return mExtension.save(mStorage);
}

bool AppConfig::setCheckedInTopic(const char *value) {
    copyString(mExtension.checkedInTopic, sizeof(mExtension.checkedInTopic), value);
    return mExtension.save(mStorage);
}

bool AppConfig::setStateTopic(const char *value) {
    copyString(mExtension.stateTopic, sizeof(mExtension.stateTopic), value);
    return mExtension.save(mStorage);
}

bool AppConfig::setMqtt(const char *broker, uint16_t port, const char *checkedInTopic, const char *stateTopic) {
    copyString(mExtension.broker, sizeof(mExtension.broker), broker);
    mExtension.port = port;
    copyString(mExtension.checkedInTopic, sizeof(mExtension.checkedInTopic), checkedInTopic);
    copyString(mExtension.stateTopic, sizeof(mExtension.stateTopic), stateTopic);
    return mExtension.save(mStorage);
}

const char *AppConfig::displayColor() const {
    return mExtension.displayColor;
}

bool AppConfig::setDisplayColor(const char *value) {
    if (!isDisplayColor(value)) {
        return false;
    }
    copyString(mExtension.displayColor, sizeof(mExtension.displayColor), value);
    return mExtension.save(mStorage);
}

config::ConfigStore &AppConfig::store() {
    return mStore;
}
