#include <RadarSensor.h>

#include <HardwareSerial.h>
#include <MyLD2410.h>
#include <SerialLog.h>

namespace {

class CountingStream : public Stream {
public:
  explicit CountingStream(HardwareSerial& serial) : _serial(serial) {}

  int available() override { return _serial.available(); }

  int read() override
  {
    const int value = _serial.read();
    if (value >= 0)
    {
      ++_receivedBytes;
      _lastByteMs = millis();
    }
    return value;
  }

  int peek() override { return _serial.peek(); }
  void flush() override { _serial.flush(); }
  size_t write(uint8_t value) override { return _serial.write(value); }
  size_t write(const uint8_t* buffer, size_t size) override
  {
    return _serial.write(buffer, size);
  }

  uint32_t receivedBytes() const { return _receivedBytes; }
  uint32_t lastByteMs() const { return _lastByteMs; }

private:
  HardwareSerial& _serial;
  uint32_t _receivedBytes = 0;
  uint32_t _lastByteMs = 0;
};

// UART1 exista pe toate tintele ESP32; pinii sunt rutati prin matricea GPIO.
HardwareSerial radarSerial(1);
CountingStream radarStream(radarSerial);
MyLD2410 radar(radarStream, false);
bool radarStarted = false;
uint32_t lastValidFrameMs = 0;
RadarSnapshot latest = {
  false, false, false, false, false,
  0, 0, 0, 0, 0, UINT32_MAX,
  -1, -1, 0, 0, UINT32_MAX, false
};

}  // namespace

void radarSensorBegin(bool enabled, int8_t rxPin, int8_t txPin, uint32_t baudRate)
{
  if (!enabled || rxPin < 0)
  {
    serialLog.println("[LD2410C] Dezactivat (neconfigurat)");
    return;
  }

  latest.supported = true;
  latest.rxPin = rxPin;
  latest.txPin = txPin;
  latest.baudRate = baudRate;

  radarSerial.setRxBufferSize(512);
  radarSerial.begin(baudRate, SERIAL_8N1, rxPin, txPin);
  radarStarted = true;
  serialLog.printf("[LD2410C] MyLD2410: RX=GPIO%d TX=%d, %lu baud\n",
                   rxPin, txPin, static_cast<unsigned long>(baudRate));
  // Fara TX radarul nu poate primi comenzi; cadrele de date sunt totusi citite.
  if (txPin >= 0 && radar.begin())
    serialLog.println("[LD2410C] Senzor detectat de MyLD2410");
  else
    serialLog.println("[LD2410C] Fara raspuns initial; ascultarea UART continua");
}

void radarSensorPoll()
{
  if (!radarStarted) return;

  const uint32_t now = millis();
  if (radar.check() == MyLD2410::DATA)
  {
    lastValidFrameMs = now;
    latest.presence = radar.presenceDetected();
    latest.moving = radar.movingTargetDetected();
    latest.stationary = radar.stationaryTargetDetected();
    latest.movingDistanceCm = static_cast<uint16_t>(radar.movingTargetDistance());
    latest.movingEnergy = radar.movingTargetSignal();
    latest.stationaryDistanceCm =
      static_cast<uint16_t>(radar.stationaryTargetDistance());
    latest.stationaryEnergy = radar.stationaryTargetSignal();
    latest.detectionDistanceCm = static_cast<uint16_t>(radar.detectedDistance());
  }

  latest.connected = lastValidFrameMs != 0 && now - lastValidFrameMs <= 2000;
  latest.ageMs = lastValidFrameMs == 0 ? UINT32_MAX : now - lastValidFrameMs;
  latest.receivedBytes = radarStream.receivedBytes();
  const uint32_t lastByteMs = radarStream.lastByteMs();
  latest.lastByteAgeMs = lastByteMs == 0 ? UINT32_MAX : now - lastByteMs;
  latest.baudScanning = false;
}

RadarSnapshot radarSensorSnapshot()
{
  return latest;
}
