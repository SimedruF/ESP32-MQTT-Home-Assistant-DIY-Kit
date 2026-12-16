#include "HardwareConfig.h"
#include <SerialLog.h>

#include <esp32-hal-gpio.h>
#include <soc/soc_caps.h>

#ifndef DEVICE_PROFILE_NAME
#define DEVICE_PROFILE_NAME "Generic ESP32"
#endif

namespace {

struct PinRole {
  const char* name;
  int pin;
  bool requiresOutput;
};

bool isAssigned(int pin)
{
  return pin != PIN_DISABLED;
}

bool validPinNumber(int pin)
{
  return pin >= 0 && pin < SOC_GPIO_PIN_COUNT && digitalPinIsValid(pin);
}

String jsonEscape(const String& value)
{
  String escaped;
  escaped.reserve(value.length() + 8);
  for (size_t i = 0; i < value.length(); ++i) {
    const char c = value[i];
    if (c == '"' || c == '\\') {
      escaped += '\\';
      escaped += c;
    } else if (c == '\n') {
      escaped += F("\\n");
    } else if (c == '\r') {
      escaped += F("\\r");
    } else {
      escaped += c;
    }
  }
  return escaped;
}

const char* assignedRole(const HardwareConfig& config, int pin)
{
  if (config.radarEnabled) {
    if (config.radarRxPin == pin) return "LD2410C RX";
    if (config.radarTxPin == pin) return "LD2410C TX";
  }
  if (config.dhtPin == pin) return "DHT";
  if (config.pirPin == pin) return "PIR";
  if (config.relayPin == pin) return "relay";
  if (config.digitalInputPin == pin) return "intrare digitala";
  if (config.heartbeatPin == pin) return "heartbeat";
  if (config.oledBus == OLED_BUS_I2C) {
    if (config.sdaPin == pin) return "I2C SDA";
    if (config.sclPin == pin) return "I2C SCL";
  }
  if (config.oledBus == OLED_BUS_SPI) {
    if (config.spiSckPin == pin) return "OLED SPI SCK";
    if (config.spiMosiPin == pin) return "OLED SPI MOSI";
    if (config.oledCsPin == pin) return "OLED CS";
    if (config.oledDcPin == pin) return "OLED DC";
    if (config.oledRstPin == pin) return "OLED RST";
  }
  return "";
}

}  // namespace

const char* targetName()
{
#if defined(CONFIG_IDF_TARGET_ESP32S3)
  return "ESP32-S3";
#elif defined(CONFIG_IDF_TARGET_ESP32C6)
  return "ESP32-C6";
#elif defined(CONFIG_IDF_TARGET_ESP32C3)
  return "ESP32-C3";
#elif defined(CONFIG_IDF_TARGET_ESP32)
  return "ESP32";
#else
  return "ESP32 family";
#endif
}

const char* buildProfileName()
{
  return DEVICE_PROFILE_NAME;
}

namespace {
HardwareConfig baseDefaults()
{
#if defined(BOARD_LILYGO_T_ZIGBEE)
  return {4, 5, 6, PIN_DISABLED, 7, 8, 1, true, true,
          DIGITAL_INPUT_PULLUP, 0x3C};
#elif defined(BOARD_ESP32_C6_SUPERMINI)
  return {0, 1, 2, PIN_DISABLED, 3, 20, 19, true, true,
          DIGITAL_INPUT_PULLUP, 0x3C};
#elif defined(CONFIG_IDF_TARGET_ESP32S3)
  return {4, 5, 7, PIN_DISABLED, 15, 8, 9, true, true,
          DIGITAL_INPUT_PULLUP, 0x3C};
#elif defined(CONFIG_IDF_TARGET_ESP32C6)
  return {2, 3, 7, PIN_DISABLED, 18, 6, 10, true, true,
          DIGITAL_INPUT_PULLUP, 0x3C};
#elif defined(CONFIG_IDF_TARGET_ESP32C3)
  return {4, 3, 7, PIN_DISABLED, 10, 6, 5, true, true,
          DIGITAL_INPUT_PULLUP, 0x3C};
#else
  return {4, 32, 23, PIN_DISABLED, 18, 21, 22, true, true,
          DIGITAL_INPUT_PULLUP, 0x3C};
#endif
}
}  // namespace

HardwareConfig HardwareConfigStore::defaults() const
{
  HardwareConfig config = baseDefaults();
  config.oledBus = OLED_BUS_I2C;
  config.spiSckPin = PIN_DISABLED;
  config.spiMosiPin = PIN_DISABLED;
  config.oledCsPin = PIN_DISABLED;
  config.oledDcPin = PIN_DISABLED;
  config.oledRstPin = PIN_DISABLED;
  config.dhtModel = DHT_MODEL_11;
  // Radarul este dezactivat implicit; pinii sunt doar sugestii pentru UI.
  config.radarEnabled = false;
#if defined(CONFIG_IDF_TARGET_ESP32S3)
  config.radarRxPin = 18;
  config.radarTxPin = 17;
#elif defined(CONFIG_IDF_TARGET_ESP32)
  config.radarRxPin = 16;
  config.radarTxPin = 17;
#else
  config.radarRxPin = PIN_DISABLED;
  config.radarTxPin = PIN_DISABLED;
#endif
  config.radarBaud = RADAR_DEFAULT_BAUD;
  return config;
}

HardwareConfig HardwareConfigStore::load()
{
  HardwareConfig config = defaults();
  // Create the namespace on first boot to avoid a harmless NOT_FOUND error
  // from Preferences when a new/erased board is opened read-only.
  if (!_preferences.begin("hardware", false)) {
    serialLog.println("[HW] NVS indisponibil; se folosesc valorile implicite");
    return config;
  }
  config.dhtPin = _preferences.getChar("dht", config.dhtPin);
  config.pirPin = _preferences.getChar("pir", config.pirPin);
  config.relayPin = _preferences.getChar("relay", config.relayPin);
  config.digitalInputPin = _preferences.getChar("din", config.digitalInputPin);
  config.heartbeatPin = _preferences.getChar("heart", config.heartbeatPin);
  config.sdaPin = _preferences.getChar("sda", config.sdaPin);
  config.sclPin = _preferences.getChar("scl", config.sclPin);
  config.relayActiveLow = _preferences.getBool("relay_low", config.relayActiveLow);
  config.digitalInputActiveLow =
    _preferences.getBool("din_low", config.digitalInputActiveLow);
  config.digitalInputMode =
    _preferences.getUChar("din_mode", config.digitalInputMode);
  config.oledAddress = _preferences.getUChar("oled_addr", config.oledAddress);
  config.oledBus = _preferences.getUChar("oled_bus", config.oledBus);
  config.spiSckPin = _preferences.getChar("spi_sck", config.spiSckPin);
  config.spiMosiPin = _preferences.getChar("spi_mosi", config.spiMosiPin);
  config.oledCsPin = _preferences.getChar("oled_cs", config.oledCsPin);
  config.oledDcPin = _preferences.getChar("oled_dc", config.oledDcPin);
  config.oledRstPin = _preferences.getChar("oled_rst", config.oledRstPin);
  config.dhtModel = _preferences.getUChar("dht_model", config.dhtModel);
  config.radarEnabled = _preferences.getBool("radar_en", config.radarEnabled);
  config.radarRxPin = _preferences.getChar("radar_rx", config.radarRxPin);
  config.radarTxPin = _preferences.getChar("radar_tx", config.radarTxPin);
  config.radarBaud = _preferences.getULong("radar_baud", config.radarBaud);
  _preferences.end();

  String error;
  if (!validateHardwareConfig(config, error)) {
    serialLog.println("[HW] Configuratie NVS invalida: " + error);
    serialLog.println("[HW] Se folosesc valorile implicite pentru " + String(buildProfileName()));
    config = defaults();
  }
  return config;
}

bool HardwareConfigStore::save(const HardwareConfig& config)
{
  String error;
  if (!validateHardwareConfig(config, error)) return false;

  if (!_preferences.begin("hardware", false)) return false;
  bool ok = true;
  ok &= _preferences.putChar("dht", config.dhtPin) > 0;
  ok &= _preferences.putChar("pir", config.pirPin) > 0;
  ok &= _preferences.putChar("relay", config.relayPin) > 0;
  ok &= _preferences.putChar("din", config.digitalInputPin) > 0;
  ok &= _preferences.putChar("heart", config.heartbeatPin) > 0;
  ok &= _preferences.putChar("sda", config.sdaPin) > 0;
  ok &= _preferences.putChar("scl", config.sclPin) > 0;
  ok &= _preferences.putBool("relay_low", config.relayActiveLow) > 0;
  ok &= _preferences.putBool("din_low", config.digitalInputActiveLow) > 0;
  ok &= _preferences.putUChar("din_mode", config.digitalInputMode) > 0;
  ok &= _preferences.putUChar("oled_addr", config.oledAddress) > 0;
  ok &= _preferences.putUChar("oled_bus", config.oledBus) > 0;
  ok &= _preferences.putChar("spi_sck", config.spiSckPin) > 0;
  ok &= _preferences.putChar("spi_mosi", config.spiMosiPin) > 0;
  ok &= _preferences.putChar("oled_cs", config.oledCsPin) > 0;
  ok &= _preferences.putChar("oled_dc", config.oledDcPin) > 0;
  ok &= _preferences.putChar("oled_rst", config.oledRstPin) > 0;
  ok &= _preferences.putUChar("dht_model", config.dhtModel) > 0;
  ok &= _preferences.putBool("radar_en", config.radarEnabled) > 0;
  ok &= _preferences.putChar("radar_rx", config.radarRxPin) > 0;
  ok &= _preferences.putChar("radar_tx", config.radarTxPin) > 0;
  ok &= _preferences.putULong("radar_baud", config.radarBaud) > 0;
  _preferences.end();
  return ok;
}

void HardwareConfigStore::clear()
{
  if (!_preferences.begin("hardware", false)) return;
  _preferences.clear();
  _preferences.end();
}

bool isReservedPin(int pin)
{
#if defined(PIN_RGB_LED)
  if (pin == PIN_RGB_LED) return true;
#endif

#if defined(BOARD_LILYGO_T_ZIGBEE)
  return pin == 0 || pin == 3 || (pin >= 9 && pin <= 19);
#elif defined(BOARD_ESP32_C6_SUPERMINI)
  return pin == 12 || pin == 13 || (pin >= 24 && pin <= 30);
#elif defined(CONFIG_IDF_TARGET_ESP32S3)
  return pin >= 26 && pin <= 34;
#elif defined(CONFIG_IDF_TARGET_ESP32C6)
  return pin == 14 || (pin >= 24 && pin <= 30);
#elif defined(CONFIG_IDF_TARGET_ESP32C3)
  return pin >= 11 && pin <= 17;
#elif defined(CONFIG_IDF_TARGET_ESP32)
  return pin >= 6 && pin <= 11;
#else
  return false;
#endif
}

const char* pinRestriction(int pin)
{
#if defined(PIN_RGB_LED)
  if (pin == PIN_RGB_LED) return "LED RGB onboard";
#endif

#if defined(BOARD_LILYGO_T_ZIGBEE)
  if (pin == 0) return "alimentare coprocesor Zigbee TLSR8258";
  if (pin == 3) return "LED albastru onboard";
  if (pin == 9 || pin == 10) return "neexpus pe LILYGO T-ZIGBEE";
  if (pin >= 11 && pin <= 17) return "rezervat pentru memoria flash";
  if (pin == 18 || pin == 19) return "UART intern catre TLSR8258";
#elif defined(BOARD_ESP32_C6_SUPERMINI)
  if (pin == 12 || pin == 13) return "rezervat pentru USB Serial/JTAG";
  if (pin >= 24 && pin <= 30) return "rezervat pentru memoria flash";
#elif defined(CONFIG_IDF_TARGET_ESP32S3)
  if (pin >= 26 && pin <= 32) return "rezervat pentru memoria flash";
  if (pin == 33 || pin == 34) return "neexpus pe ESP32-S3-DevKitC-1";
#elif defined(CONFIG_IDF_TARGET_ESP32C6)
  if (pin == 14) return "neexpus pe ESP32-C6-DevKitC-1";
  if (pin >= 24 && pin <= 30) return "rezervat pentru memoria flash";
#elif defined(CONFIG_IDF_TARGET_ESP32C3)
  if (pin == 11) return "neexpus pe ESP32-C3-DevKitM-1";
  if (pin >= 12 && pin <= 17) return "rezervat pentru memoria flash";
#elif defined(CONFIG_IDF_TARGET_ESP32)
  if (pin >= 6 && pin <= 11) return "rezervat pentru memoria flash";
#endif
  return "";
}

const char* pinWarning(int pin)
{
#if defined(PIN_RGB_LED)
  if (pin == PIN_RGB_LED) return "";
#endif

#if defined(BOARD_LILYGO_T_ZIGBEE)
  if (pin == 2) return "buton USER onboard si pin de boot/strapping";
  if (pin == 8) return "pin de boot/strapping";
  if (pin == 20 || pin == 21) return "UART0 folosit pentru programare/log";
#elif defined(BOARD_ESP32_C6_SUPERMINI)
  if (pin == 9) return "buton BOOT onboard si pin de boot/strapping";
  if (pin == 15) return "LED albastru onboard si pin de boot/strapping";
  if (pin == 4 || pin == 5) return "pin de boot/strapping";
#elif defined(CONFIG_IDF_TARGET_ESP32S3)
  if (pin == 19 || pin == 20) return "USB OTG/JTAG implicit";
  if (pin == 43 || pin == 44) return "UART0 folosit pentru programare/log";
  if (pin >= 35 && pin <= 37) return "indisponibil pe modulele cu flash/PSRAM Octal";
  if (pin == 38) return "LED RGB onboard pe unele revizii";
  if (pin == 0 || pin == 3 || pin == 45 || pin == 46) return "pin de boot/strapping";
#elif defined(CONFIG_IDF_TARGET_ESP32C6)
  if (pin == 12 || pin == 13) return "USB-JTAG implicit";
  if (pin == 4 || pin == 5 || pin == 8 || pin == 9 || pin == 15) return "pin de boot/strapping";
#elif defined(CONFIG_IDF_TARGET_ESP32C3)
  if (pin == 18 || pin == 19) return "USB-JTAG implicit";
  if (pin == 2 || pin == 8 || pin == 9) return "pin de boot/strapping";
#elif defined(CONFIG_IDF_TARGET_ESP32)
  if (pin >= 34 && pin <= 39) return "doar intrare";
  if (pin == 0 || pin == 2 || pin == 5 || pin == 12 || pin == 15) return "pin de boot/strapping";
#endif
  return "";
}

bool isValidRadarBaud(uint32_t baud)
{
  switch (baud) {
    case 9600: case 19200: case 38400: case 57600:
    case 115200: case 230400: case 256000: case 460800:
      return true;
    default:
      return false;
  }
}

bool validateHardwareConfig(const HardwareConfig& config, String& error)
{
  // Magistrala I2C este folosita doar de OLED: pinii I2C conteaza doar in
  // modul I2C, iar pinii SPI doar in modul SPI. Valorile celeilalte magistrale
  // sunt pastrate pentru UI, dar nu ocupa GPIO.
  const bool spi = config.oledBus == OLED_BUS_SPI;
  const PinRole roles[] = {
    {"DHT", config.dhtPin, true},
    {"PIR", config.pirPin, false},
    {"releu", config.relayPin, true},
    {"intrare digitala", config.digitalInputPin, false},
    {"heartbeat", config.heartbeatPin, true},
    {"I2C SDA", spi ? PIN_DISABLED : config.sdaPin, true},
    {"I2C SCL", spi ? PIN_DISABLED : config.sclPin, true},
    {"OLED SPI SCK", spi ? config.spiSckPin : PIN_DISABLED, true},
    {"OLED SPI MOSI", spi ? config.spiMosiPin : PIN_DISABLED, true},
    {"OLED CS", spi ? config.oledCsPin : PIN_DISABLED, true},
    {"OLED DC", spi ? config.oledDcPin : PIN_DISABLED, true},
    {"OLED RST", spi ? config.oledRstPin : PIN_DISABLED, true},
    {"LD2410C RX", config.radarEnabled ? config.radarRxPin : PIN_DISABLED, false},
    {"LD2410C TX", config.radarEnabled ? config.radarTxPin : PIN_DISABLED, true},
  };

  if (config.dhtModel != DHT_MODEL_11 && config.dhtModel != DHT_MODEL_22) {
    error = F("modelul DHT trebuie sa fie DHT11 sau DHT22");
    return false;
  }
  if (config.radarEnabled) {
    if (!isAssigned(config.radarRxPin)) {
      error = F("LD2410C necesita pinul RX (TX radar -> RX ESP32)");
      return false;
    }
    if (!isValidRadarBaud(config.radarBaud)) {
      error = F("viteza UART LD2410C este invalida");
      return false;
    }
  }

  if (config.oledBus > OLED_BUS_SPI) {
    error = F("interfata OLED este invalida");
    return false;
  }
  if (spi) {
    const bool anySpi = isAssigned(config.spiSckPin) || isAssigned(config.spiMosiPin) ||
                        isAssigned(config.oledCsPin) || isAssigned(config.oledDcPin) ||
                        isAssigned(config.oledRstPin);
    const bool requiredSpi = isAssigned(config.spiSckPin) && isAssigned(config.spiMosiPin) &&
                             isAssigned(config.oledCsPin) && isAssigned(config.oledDcPin);
    if (anySpi && !requiredSpi) {
      error = F("OLED SPI necesita SCK, MOSI, CS si DC (RST este optional)");
      return false;
    }
  }

  if (!spi && isAssigned(config.sdaPin) != isAssigned(config.sclPin)) {
    error = F("SDA si SCL trebuie configurati impreuna sau dezactivati impreuna");
    return false;
  }

  if (config.oledAddress != 0x3C && config.oledAddress != 0x3D) {
    error = F("adresa OLED trebuie sa fie 0x3C sau 0x3D");
    return false;
  }
  if (config.digitalInputMode > DIGITAL_INPUT_PULLDOWN) {
    error = F("modul intrarii digitale este invalid");
    return false;
  }

  for (const PinRole& role : roles) {
    if (!isAssigned(role.pin)) continue;
    if (!validPinNumber(role.pin)) {
      error = String(role.name) + F(": GPIO invalid pentru acest cip");
      return false;
    }
    if (isReservedPin(role.pin)) {
      error = String(role.name) + F(": GPIO") + role.pin + F(" este ") + pinRestriction(role.pin);
      return false;
    }
    if (role.requiresOutput && !digitalPinCanOutput(role.pin)) {
      error = String(role.name) + F(": GPIO") + role.pin + F(" nu poate fi iesire");
      return false;
    }
  }

  for (size_t i = 0; i < sizeof(roles) / sizeof(roles[0]); ++i) {
    if (!isAssigned(roles[i].pin)) continue;
    for (size_t j = i + 1; j < sizeof(roles) / sizeof(roles[0]); ++j) {
      if (roles[i].pin == roles[j].pin) {
        error = String(F("GPIO")) + roles[i].pin + F(" este atribuit simultan pentru ") +
                roles[i].name + F(" si ") + roles[j].name;
        return false;
      }
    }
  }

  error = "";
  return true;
}

String hardwareConfigToJson(const HardwareConfig& config)
{
  String json;
  json.reserve(640);
  json = F("{\"target\":\"");
  json += jsonEscape(targetName());
  json += F("\",\"profile\":\"");
  json += jsonEscape(buildProfileName());
  json += F("\",\"gpio_count\":");
  json += SOC_GPIO_PIN_COUNT;
  json += F(",\"dht_pin\":");
  json += config.dhtPin;
  json += F(",\"pir_pin\":");
  json += config.pirPin;
  json += F(",\"relay_pin\":");
  json += config.relayPin;
  json += F(",\"digital_input_pin\":");
  json += config.digitalInputPin;
  json += F(",\"heartbeat_pin\":");
  json += config.heartbeatPin;
  json += F(",\"sda_pin\":");
  json += config.sdaPin;
  json += F(",\"scl_pin\":");
  json += config.sclPin;
  json += F(",\"relay_active_low\":");
  json += config.relayActiveLow ? F("true") : F("false");
  json += F(",\"digital_input_active_low\":");
  json += config.digitalInputActiveLow ? F("true") : F("false");
  json += F(",\"digital_input_mode\":");
  json += config.digitalInputMode;
  json += F(",\"oled_address\":");
  json += config.oledAddress;
  json += F(",\"oled_bus\":");
  json += config.oledBus;
  json += F(",\"spi_sck_pin\":");
  json += config.spiSckPin;
  json += F(",\"spi_mosi_pin\":");
  json += config.spiMosiPin;
  json += F(",\"oled_cs_pin\":");
  json += config.oledCsPin;
  json += F(",\"oled_dc_pin\":");
  json += config.oledDcPin;
  json += F(",\"oled_rst_pin\":");
  json += config.oledRstPin;
  json += F(",\"dht_model\":");
  json += config.dhtModel;
  json += F(",\"radar_enabled\":");
  json += config.radarEnabled ? F("true") : F("false");
  json += F(",\"radar_rx_pin\":");
  json += config.radarRxPin;
  json += F(",\"radar_tx_pin\":");
  json += config.radarTxPin;
  json += F(",\"radar_baud\":");
  json += config.radarBaud;
  json += '}';
  return json;
}

String gpioInventoryToJson(const HardwareConfig& config)
{
  String json;
  json.reserve(1800);
  json = '[';
  bool first = true;
  for (int pin = 0; pin < SOC_GPIO_PIN_COUNT; ++pin) {
    if (!digitalPinIsValid(pin)) continue;
    if (!first) json += ',';
    first = false;

    json += F("{\"pin\":");
    json += pin;
    json += F(",\"output\":");
    json += digitalPinCanOutput(pin) ? F("true") : F("false");
    json += F(",\"reserved\":");
    json += isReservedPin(pin) ? F("true") : F("false");
    json += F(",\"restriction\":\"");
    json += pinRestriction(pin);
    json += '"';
    json += F(",\"role\":\"");
    json += assignedRole(config, pin);
    json += F("\",\"warning\":\"");
    json += pinWarning(pin);
    json += F("\"}");
  }
  json += ']';
  return json;
}
