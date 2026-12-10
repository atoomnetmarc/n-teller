/*
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 */

#include "SerialCliCommands.h"

#include <Arduino.h>
#include <ESP8266WiFi.h>

#include <AsyncMqttClient.h>
#include <ConfigStoreCli.h>

#include <cstdlib>
#include <cstring>
#include <ctime>

#include "AppConfig.h"
#include "DisplayManager.h"

extern AsyncMqttClient mqttClient;
extern DisplayManager display;

namespace {
    void cmdStatus(cli::SerialCli &cli, int argc, char **argv) {
        (void)argc;
        (void)argv;
        cli.writef("HOSTNAME: %s\r\n", appConfig.hostname());
        cli.writef("WIFI: %s (%s)\r\n", WiFi.SSID().c_str(),
                   WiFi.isConnected() ? "connected" : "disconnected");
        cli.writef("IP: %s\r\n", WiFi.localIP().toString().c_str());
        cli.writef("MQTT: %s:%u\r\n", appConfig.mqttBroker(), appConfig.mqttPort());
        cli.writef("TOPICS: %s, %s\r\n", appConfig.checkedInTopic(), appConfig.stateTopic());
        cli.writef("PORTAL: %s\r\n", isConfigPortalActive() ? "ON" : "OFF");
        const time_t now = time(nullptr);
        char localTime[20] = "not set";
        // Before the first NTP sync the clock counts from 1970.
        if (now > 1700000000) {
            strftime(localTime, sizeof(localTime), "%Y-%m-%d %H:%M:%S", localtime(&now));
        }
        cli.writef("TIME: %s\r\n", localTime);
    }

    void cmdInfo(cli::SerialCli &cli, int argc, char **argv) {
        (void)argc;
        (void)argv;
        cli.writef("VERSION: %s\r\n", PRODUCT_VERSION);
        cli.writef("CHIP ID: %06X\r\n", ESP.getChipId());
        cli.writef("CORE: %s\r\n", ESP.getCoreVersion().c_str());
        cli.writef("SDK: %s\r\n", ESP.getSdkVersion());
        cli.writef("FLASH: %u bytes\r\n", ESP.getFlashChipRealSize());
        cli.writef("SKETCH: %u bytes, %u bytes free\r\n", ESP.getSketchSize(), ESP.getFreeSketchSpace());
        cli.writef("RESET: %s\r\n", ESP.getResetReason().c_str());
    }

    void cmdHeap(cli::SerialCli &cli, int argc, char **argv) {
        (void)argc;
        (void)argv;
        cli.writef("HEAP FREE: %u bytes\r\n", ESP.getFreeHeap());
        cli.writef("HEAP MAX BLOCK: %u bytes\r\n", ESP.getMaxFreeBlockSize());
        cli.writef("HEAP FRAGMENTATION: %u%%\r\n", ESP.getHeapFragmentation());
    }

    void cmdDisplay(cli::SerialCli &cli, int argc, char **argv) {
        (void)argc;
        (void)argv;
        cli.writef("DISPLAY: %s\r\n", display.content());
        cli.writef("PORTAL: %s\r\n", isConfigPortalActive() ? "ON" : "OFF");
    }

    void cmdWifi(cli::SerialCli &cli, int argc, char **argv) {
        if (argc == 1 || (argc == 2 && std::strcmp(argv[1], "status") == 0)) {
            cli.writef("WIFI: %s\r\n", WiFi.isConnected() ? "connected" : "disconnected");
            for (size_t i = 0; i < appConfig.wifiNetworkCount(); ++i) {
                cli.writef("WIFI %zu: %s\r\n", i, appConfig.wifiNetwork(i).ssid);
            }
            if (WiFi.isConnected()) {
                cli.writef("SSID: %s, CHANNEL: %d\r\n", WiFi.SSID().c_str(), WiFi.channel());
                cli.writef("IP: %s\r\n", WiFi.localIP().toString().c_str());
            }
            return;
        }

        if (argc == 2 && std::strcmp(argv[1], "scan") == 0) {
            const int8_t count = WiFi.scanNetworks();
            for (int8_t i = 0; i < count; ++i) {
                cli.writef("  %-32s ch %2d rssi %d\r\n", WiFi.SSID(i).c_str(), WiFi.channel(i), WiFi.RSSI(i));
            }
            cli.writef("WIFI SCAN: %d networks\r\n", count < 0 ? 0 : count);
            WiFi.scanDelete();
            return;
        }

        if (argc == 2 && std::strcmp(argv[1], "reconnect") == 0) {
            WiFi.disconnect();
            cli.write("WIFI RECONNECT: OK\r\n");
            return;
        }

        if (argc == 4 && std::strcmp(argv[1], "set") == 0) {
            const bool ok = appConfig.saveWifi(argv[2], argv[3]);
            if (ok) {
                reloadWifiNetworks();
            }
            cli.writef("WIFI SET: %s\r\n", ok ? "OK" : "FAILED");
            return;
        }

        if (argc == 2 && std::strcmp(argv[1], "portal") == 0) {
            cli.writef("WIFI PORTAL: %s\r\n", startConfigPortal() ? "OK" : "FAILED");
            return;
        }

        cli.write("usage: wifi [status] | wifi scan | wifi reconnect | wifi set <ssid> <pass> | wifi portal\r\n");
    }

    void cmdMqtt(cli::SerialCli &cli, int argc, char **argv) {
        if (argc == 2 && std::strcmp(argv[1], "status") == 0) {
            cli.writef("MQTT CONNECTED: %s\r\n", mqttClient.connected() ? "true" : "false");
            return;
        }

        if (argc == 2 && (std::strcmp(argv[1], "connect") == 0 || std::strcmp(argv[1], "disconnect") == 0)) {
            const bool enabled = std::strcmp(argv[1], "connect") == 0;
            setMqttEnabled(enabled);
            cli.writef("MQTT: %s\r\n", enabled ? "CONNECTING" : "DISCONNECTED");
            return;
        }

        if (argc == 1) {
            cli.writef("MQTT BROKER: %s:%u\r\n", appConfig.mqttBroker(), appConfig.mqttPort());
            cli.writef("MQTT CHECKED-IN: %s\r\n", appConfig.checkedInTopic());
            cli.writef("MQTT STATE: %s\r\n", appConfig.stateTopic());
            return;
        }

        if (argc == 3 && std::strcmp(argv[1], "broker") == 0) {
            cli.writef("MQTT BROKER: %s\r\n", appConfig.setMqttBroker(argv[2]) ? "OK" : "FAILED");
            applyMqttConfig();
            return;
        }

        if (argc == 3 && std::strcmp(argv[1], "port") == 0) {
            const long value = std::strtol(argv[2], nullptr, 10);
            if (value <= 0 || value > 65535) {
                cli.write("ERROR: invalid port\r\n");
                return;
            }
            cli.writef("MQTT PORT: %s\r\n",
                       appConfig.setMqttPort(static_cast<uint16_t>(value)) ? "OK" : "FAILED");
            applyMqttConfig();
            return;
        }

        if (argc == 4 && std::strcmp(argv[1], "topic") == 0) {
            if (std::strcmp(argv[2], "in") == 0) {
                cli.writef("MQTT CHECKED-IN: %s\r\n",
                           appConfig.setCheckedInTopic(argv[3]) ? "OK" : "FAILED");
                applyMqttConfig();
                return;
            }
            if (std::strcmp(argv[2], "state") == 0) {
                cli.writef("MQTT STATE: %s\r\n",
                           appConfig.setStateTopic(argv[3]) ? "OK" : "FAILED");
                applyMqttConfig();
                return;
            }
        }

        cli.write("usage: mqtt | mqtt status | mqtt connect|disconnect | mqtt broker <host> | mqtt port <port> | mqtt topic in|state <topic>\r\n");
    }

    void cmdPortal(cli::SerialCli &cli, int argc, char **argv) {
        if (argc == 2 && std::strcmp(argv[1], "off") == 0) {
            stopConfigPortal();
            cli.write("WIFI PORTAL: OFF\r\n");
            return;
        }
        if (argc == 1 || (argc == 2 && std::strcmp(argv[1], "on") == 0)) {
            cli.writef("WIFI PORTAL: %s\r\n", startConfigPortal() ? "ON" : "FAILED");
            return;
        }
        cli.write("usage: portal on|off\r\n");
    }

    void cmdReboot(cli::SerialCli &cli, int argc, char **argv) {
        (void)argc;
        (void)argv;
        cli.write("REBOOTING...\r\n");
        delay(100);
        ESP.restart();
    }

    void cmdFactoryReset(cli::SerialCli &cli, int argc, char **argv) {
        if (argc < 2 || std::strcmp(argv[1], "confirm") != 0) {
            cli.write("usage: factoryreset confirm\r\n");
            return;
        }
        cli.writef("FACTORY RESET: %s\r\n",
                   appConfig.store().factoryReset() ? "OK" : "FAILED");
        delay(100);
        ESP.restart();
    }
}

void registerSerialCliCommands(cli::SerialCli &cli) {
    config::registerConfigCommands(cli, appConfig.store());
    cli.registerCommand({"status", [&cli](int argc, char **argv) { cmdStatus(cli, argc, argv); },
                         "Show hostname, WiFi and MQTT configuration"});
    cli.registerCommand({"wifi", [&cli](int argc, char **argv) { cmdWifi(cli, argc, argv); },
                         "WiFi: wifi [status] | scan | reconnect | set <ssid> <pass> | portal"});
    cli.registerCommand({"mqtt", [&cli](int argc, char **argv) { cmdMqtt(cli, argc, argv); },
                         "Show or set MQTT configuration"});
    cli.registerCommand({"portal", [&cli](int argc, char **argv) { cmdPortal(cli, argc, argv); },
                         "Start or stop the WiFi config portal: portal on|off"});
    cli.registerCommand({"reboot", [&cli](int argc, char **argv) { cmdReboot(cli, argc, argv); },
                         "Reboot the device"});
    cli.registerCommand({"factoryreset", [&cli](int argc, char **argv) { cmdFactoryReset(cli, argc, argv); },
                         "Erase all configuration and reboot: factoryreset confirm"});
    cli.registerCommand({"info", [&cli](int argc, char **argv) { cmdInfo(cli, argc, argv); },
                         "Firmware version and chip info"});
    cli.registerCommand({"heap", [&cli](int argc, char **argv) { cmdHeap(cli, argc, argv); },
                         "Free heap overview"});
    cli.registerCommand({"display", [&cli](int argc, char **argv) { cmdDisplay(cli, argc, argv); },
                         "Show the current display content and portal state"});
}
