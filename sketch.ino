
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// =====================================
// VOLTGUARD V5.0
// IoT Equipment Condition Monitoring
// =====================================

// Pin configuration
#define DHTPIN 15
#define DHTTYPE DHT22

#define GREEN_LED 25
#define YELLOW_LED 26
#define RED_LED 23
#define BUZZER 27

#define VIBRATION_PIN 34
#define CURRENT_PIN 35

// Sensor and OLED
DHT dht(DHTPIN, DHTTYPE);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

bool oledReady = false;

// WiFi configuration
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT configuration
const char* mqttServer = "broker.hivemq.com";
const int mqttPort = 1883;

const char* mqttTopic =
  "voltguard/demo/483365837087863809/telemetry";

WiFiClient espClient;
PubSubClient mqttClient(espClient);

// Equipment states
int tempState = 0;
int vibState = 0;
int currentState = 0;
int lowTempState = 0;

int overallState = 0;
int pendingState = 0;
int consecutiveCount = 0;

unsigned long faultCount = 0;
unsigned long lastSample = 0;
unsigned long lastMQTTAttempt = 0;
unsigned long lastWiFiAttempt = 0;

const int CONFIRM_READINGS = 3;
const unsigned long SAMPLE_INTERVAL = 2000;

// =====================================
// STATUS CLASSIFICATION
// =====================================

const char* statusName(int state) {
  if (state == 2) return "CRITICAL";
  if (state == 1) return "WARNING";
  return "NORMAL";
}

// High-threshold hysteresis
int classify(float value, int previous,
             float warning, float critical,
             float warningClear,
             float criticalClear) {

  if (value >= critical)
    return 2;

  if (previous == 2 && value > criticalClear)
    return 2;

  if (value >= warning)
    return 1;

  if (previous >= 1 && value > warningClear)
    return 1;

  return 0;
}

// Low-temperature hysteresis
int classifyLowTemp(float temperature,
                    int previous) {

  if (temperature <= 0)
    return 2;

  if (previous == 2 && temperature < 3)
    return 2;

  if (temperature <= 10)
    return 1;

  if (previous >= 1 && temperature < 13)
    return 1;

  return 0;
}

// =====================================
// LED AND BUZZER CONTROL
// =====================================

void setAlert(int severity) {

  digitalWrite(GREEN_LED, severity == 0);
  digitalWrite(YELLOW_LED, severity == 1);
  digitalWrite(RED_LED, severity == 2);

  if (severity == 2)
    tone(BUZZER, 1000);
  else
    noTone(BUZZER);
}

// =====================================
// FAULT CONFIRMATION AND RECOVERY
// =====================================

void updateState(int newState, bool immediate) {

  if (newState == overallState) {
    consecutiveCount = 0;
    pendingState = overallState;
    return;
  }

  if (newState != pendingState) {
    pendingState = newState;
    consecutiveCount = 1;
  } else {
    consecutiveCount++;
  }

  if (immediate ||
      consecutiveCount >= CONFIRM_READINGS) {

    int previousState = overallState;

    overallState = newState;
    consecutiveCount = 0;

    if (overallState == 2 &&
        previousState != 2) {

      faultCount++;

      Serial.println(
        "EVENT: Critical fault confirmed"
      );
    }

    if (overallState < previousState) {
      Serial.println(
        "EVENT: Condition improving"
      );
    }

    if (overallState == 0) {
      Serial.println(
        "EVENT: Equipment recovered"
      );
    }
  }
}

// =====================================
// WIFI CONNECTION
// =====================================

void connectWiFi() {

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password, 6);

  Serial.println("Connecting to WiFi...");
}

// =====================================
// MQTT CONNECTION MANAGEMENT
// =====================================

void maintainConnection() {

  unsigned long now = millis();

  if (WiFi.status() != WL_CONNECTED) {

    if (now - lastWiFiAttempt >= 15000) {

      lastWiFiAttempt = now;

      Serial.println("Reconnecting WiFi...");
      WiFi.reconnect();
    }

    return;
  }

  if (!mqttClient.connected()) {

    if (now - lastMQTTAttempt >= 5000) {

      lastMQTTAttempt = now;

      String clientId = "VoltGuard-";

      clientId += String(
        (uint32_t)ESP.getEfuseMac(), HEX
      );

      clientId += "-";
      clientId += String(random(0xFFFF), HEX);

      Serial.println("Connecting to MQTT...");

      if (mqttClient.connect(clientId.c_str())) {

        Serial.println("MQTT connected");
        Serial.print("IP address: ");
        Serial.println(WiFi.localIP());

      } else {

        Serial.print("MQTT connection failed: ");
        Serial.println(mqttClient.state());
      }
    }

  } else {

    mqttClient.loop();
  }
}

// =====================================
// MQTT TELEMETRY TRANSMISSION
// =====================================

void publishTelemetry(float temperature,
                      float humidity,
                      float vibration,
                      float current,
                      String fault,
                      int requestedState,
                      bool sensorValid) {

  if (!mqttClient.connected()) {

    Serial.println("MQTT offline - local monitoring active");
    return;
  }

  char payload[512];

  char tempText[24];
  char humText[24];

  if (isnan(temperature))
    snprintf(tempText, sizeof(tempText), "null");
  else
    snprintf(tempText, sizeof(tempText),
             "%.2f", temperature);

  if (isnan(humidity))
    snprintf(humText, sizeof(humText), "null");
  else
    snprintf(humText, sizeof(humText),
             "%.2f", humidity);

  snprintf(
    payload,
    sizeof(payload),

    "{\"device\":\"VoltGuard-01\","
    "\"temperature\":%s,"
    "\"humidity\":%s,"
    "\"vibration\":%.2f,"
    "\"current\":%.2f,"
    "\"status\":\"%s\","
    "\"requested_status\":\"%s\","
    "\"fault\":\"%s\","
    "\"fault_count\":%lu,"
    "\"sensor_valid\":%s,"
    "\"simulated\":true,"
    "\"uptime_ms\":%lu}",

    tempText,
    humText,
    vibration,
    current,
    statusName(overallState),
    statusName(requestedState),
    fault.c_str(),
    faultCount,
    sensorValid ? "true" : "false",
    millis()
  );

  bool published = mqttClient.publish(
    mqttTopic,
    payload
  );

  if (published) {

    Serial.println("MQTT: Data published");
    Serial.println(payload);

  } else {

    Serial.println("MQTT: Publish failed");
  }
}

// =====================================
// OLED MONITORING INTERFACE
// =====================================

void updateDisplay(float temperature,
                   float humidity,
                   float vibration,
                   float current,
                   String fault) {

  if (!oledReady)
    return;

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);

  display.print("VOLTGUARD V5 F:");
  display.print(faultCount);

  display.setCursor(116, 0);

  if (mqttClient.connected())
    display.print("+");
  else
    display.print("-");

  display.drawLine(
    0, 9, 127, 9, SSD1306_WHITE
  );

  display.setCursor(0, 12);

  display.print("T: ");
  display.print(temperature, 1);
  display.println(" C");

  display.print("H: ");
  display.print(humidity, 1);
  display.println(" %");

  display.print("V*: ");
  display.print(vibration, 1);
  display.println(" mm/s");

  display.print("I*: ");
  display.print(current, 1);
  display.println(" A");

  display.print("Fault: ");
  display.println(fault);

  display.fillRect(
    0, 54, 128, 10, SSD1306_WHITE
  );

  display.setTextColor(SSD1306_BLACK);
  display.setCursor(2, 55);

  display.print("STATUS: ");
  display.print(statusName(overallState));

  display.display();
}

// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(115200);

  dht.begin();

  analogReadResolution(12);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  pinMode(VIBRATION_PIN, INPUT);
  pinMode(CURRENT_PIN, INPUT);

  Wire.begin(21, 22);

  oledReady = display.begin(
    SSD1306_SWITCHCAPVCC, 0x3C
  );

  if (!oledReady) {
    Serial.println(
      "OLED initialization failed"
    );
  }

  Serial.println("============================");
  Serial.println("VOLTGUARD V5.0");
  Serial.println("IoT Condition Monitoring");
  Serial.println("============================");

  mqttClient.setServer(
    mqttServer, mqttPort
  );

  mqttClient.setBufferSize(512);
  mqttClient.setSocketTimeout(2);

  connectWiFi();

  lastWiFiAttempt = millis();
}

// =====================================
// MAIN LOOP
// =====================================

void loop() {

  maintainConnection();

  // Non-blocking sampling interval
  if (millis() - lastSample < SAMPLE_INTERVAL)
    return;

  lastSample = millis();

  // Read sensor values
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Simulated vibration: 0-10 mm/s
  float vibration =
    analogRead(VIBRATION_PIN) * 10.0 / 4095.0;

  // Simulated current: 0-15 A
  float current =
    analogRead(CURRENT_PIN) * 15.0 / 4095.0;

  // Sensor failure handling
  if (isnan(temperature) || isnan(humidity)) {

    updateState(2, true);

    setAlert(overallState);

    Serial.println("FAULT: DHT22 sensor error");

    updateDisplay(
      temperature,
      humidity,
      vibration,
      current,
      "SENSOR ERR"
    );

    publishTelemetry(
      temperature,
      humidity,
      vibration,
      current,
      "SENSOR ERR",
      2,
      false
    );

    return;
  }

  // Temperature classification
  tempState = classify(
    temperature,
    tempState,
    50, 70, 45, 65
  );

  // Vibration classification
  vibState = classify(
    vibration,
    vibState,
    4, 7, 3.5, 6
  );

  // Current classification
  currentState = classify(
    current,
    currentState,
    6, 10, 5, 9
  );

  // Low-temperature classification
  lowTempState = classifyLowTemp(
    temperature,
    lowTempState
  );

  // Determine highest severity
  int requestedState = max(
    max(tempState, lowTempState),
    max(vibState, currentState)
  );

  String fault = "NONE";
  int activeFaults = 0;

  if (tempState > 0) {
    fault = "HIGH TEMP";
    activeFaults++;
  }

  if (lowTempState > 0) {
    fault = "LOW TEMP";
    activeFaults++;
  }

  if (vibState > 0) {
    fault = "VIBRATION";
    activeFaults++;
  }

  if (currentState > 0) {
    fault = "CURRENT";
    activeFaults++;
  }

  if (activeFaults > 1)
    fault = "MULTIPLE";

  // Confirm persistent faults
  updateState(requestedState, requestedState == 2);

  // Activate local alerts
  setAlert(overallState);

  // Update OLED
  updateDisplay(
    temperature,
    humidity,
    vibration,
    current,
    fault
  );

  // Serial monitor output
  Serial.println("----------------------------");

  Serial.printf(
    "Temperature: %.2f C\n", temperature
  );

  Serial.printf(
    "Humidity: %.2f %%\n", humidity
  );

  Serial.printf(
    "Simulated Vibration: %.2f mm/s\n",
    vibration
  );

  Serial.printf(
    "Simulated Current: %.2f A\n",
    current
  );

  Serial.print("Detected condition: ");
  Serial.println(fault);

  Serial.print("Requested status: ");
  Serial.println(statusName(requestedState));

  Serial.print("Confirmed status: ");
  Serial.println(statusName(overallState));

  Serial.print("Critical event count: ");
  Serial.println(faultCount);

  if (requestedState != overallState) {

    Serial.print("Confirmation progress: ");
    Serial.print(consecutiveCount);
    Serial.println("/3");
  }

  Serial.print("WiFi: ");

  Serial.println(
    WiFi.status() == WL_CONNECTED
    ? "CONNECTED"
    : "DISCONNECTED"
  );

  Serial.print("MQTT: ");

  Serial.println(
    mqttClient.connected()
    ? "CONNECTED"
    : "DISCONNECTED"
  );

  // Transmit readings to MQTT broker
  publishTelemetry(
    temperature,
    humidity,
    vibration,
    current,
    fault,
    requestedState,
    true
  );
}
