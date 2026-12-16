#ifndef HARDWARE_CONFIG_H
#define HARDWARE_CONFIG_H

#include <Arduino.h>
#include <Preferences.h>

constexpr int8_t PIN_DISABLED = -1;
constexpr uint8_t DIGITAL_INPUT_FLOATING = 0;
constexpr uint8_t DIGITAL_INPUT_PULLUP = 1;
constexpr uint8_t DIGITAL_INPUT_PULLDOWN = 2;
constexpr uint8_t OLED_BUS_I2C = 0;
constexpr uint8_t OLED_BUS_SPI = 1;
constexpr uint8_t DHT_MODEL_11 = 11;
constexpr uint8_t DHT_MODEL_22 = 22;
constexpr uint32_t RADAR_DEFAULT_BAUD = 256000;

struct HardwareConfig {
  int8_t dhtPin;
  int8_t pirPin;
  int8_t relayPin;
  int8_t digitalInputPin;
  int8_t heartbeatPin;
  int8_t sdaPin;
  int8_t sclPin;
  bool relayActiveLow;
  bool digitalInputActiveLow;
  uint8_t digitalInputMode;
  uint8_t oledAddress;
  // OLED SSD1306 pe SPI (folosit doar cand oledBus == OLED_BUS_SPI)
  uint8_t oledBus;
  int8_t spiSckPin;
  int8_t spiMosiPin;
  int8_t oledCsPin;
  int8_t oledDcPin;
  int8_t oledRstPin;  // optional: PIN_DISABLED daca modulul are reset RC
  // Senzor DHT: 11 sau 22
  uint8_t dhtModel;
  // Radar LD2410C pe UART (pornit doar daca radarEnabled este salvat in NVS)
  bool radarEnabled;
  int8_t radarRxPin;  // ESP32 RX <- TX radar
  int8_t radarTxPin;  // ESP32 TX -> RX radar (optional)
  uint32_t radarBaud;
};

class HardwareConfigStore {
public:
  HardwareConfig defaults() const;
  HardwareConfig load();
  bool save(const HardwareConfig& config);
  void clear();

private:
  Preferences _preferences;
};

const char* targetName();
const char* buildProfileName();
bool isReservedPin(int pin);
bool isValidRadarBaud(uint32_t baud);
const char* pinRestriction(int pin);
const char* pinWarning(int pin);
bool validateHardwareConfig(const HardwareConfig& config, String& error);
String hardwareConfigToJson(const HardwareConfig& config);
String gpioInventoryToJson(const HardwareConfig& config);

#endif
