#include <DHT.h>

#define DHTPIN      4
#define DHTTYPE     DHT22
#define RELAY_PIN   26
#define GREEN_LED   25
#define YELLOW_LED  27
#define RED_LED     14
#define BUZZER_PIN  13

#define RELAY_ON    HIGH
#define RELAY_OFF   LOW

DHT dht(DHTPIN, DHTTYPE);


const float FAN_ON_TEMP    = 26.0;
const float FAN_OFF_TEMP   = 24.0;
const float HUM_HIGH_ON    = 60.0;
const float HUM_HIGH_OFF   = 58.0;

enum Zone { SAFE, MODERATE, AT_RISK };

bool fanOn = false;
unsigned long lastRead = 0;

Zone tempZone(float t) {
  if (t >= 20 && t <= 24) return SAFE;
  if ((t >= 18 && t < 20) || (t > 24 && t <= 26)) return MODERATE;
  return AT_RISK;
}

Zone humZone(float h) {
  if (h >= 40 && h <= 60) return SAFE;
  if ((h >= 30 && h < 40) || (h > 60 && h <= 70)) return MODERATE;
  return AT_RISK;
}

Zone worstZone(Zone a, Zone b) {
  return (a > b) ? a : b;
}

void showZone(Zone z) {
  digitalWrite(GREEN_LED,  z == SAFE);
  digitalWrite(YELLOW_LED, z == MODERATE);
  digitalWrite(RED_LED,    z == AT_RISK);

  if (z == AT_RISK) {
    tone(BUZZER_PIN, 1000);
  } else {
    noTone(BUZZER_PIN);
  }
}

void controlFan(float t, float h) {
  bool highTempCond = (t > FAN_ON_TEMP);
  bool highHumCond  = (h > HUM_HIGH_ON);


  if ((highTempCond || highHumCond) && !fanOn) {
    fanOn = true;
    digitalWrite(RELAY_PIN, RELAY_ON);

    if (highTempCond && highHumCond) {
      Serial.println("Fan ON (High Temp & High Humidity)");
    } else if (highTempCond) {
      Serial.println("Fan ON (High Temp)");
    } else {
      Serial.println("Fan ON (High Humidity)");
    }
  }

  else if ((t < FAN_OFF_TEMP && h < HUM_HIGH_OFF) && fanOn) {
    fanOn = false;
    digitalWrite(RELAY_PIN, RELAY_OFF);
    Serial.println("Fan OFF");
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, RELAY_OFF);
  showZone(SAFE);
  Serial.println("Nursery monitor ready");
}

void loop() {
  if (millis() - lastRead >= 2500) {
    lastRead = millis();

    float t = dht.readTemperature();
    float h = dht.readHumidity();

    if (isnan(t) || isnan(h)) {
      return;
    }

    Zone z = worstZone(tempZone(t), humZone(h));

    Serial.printf("Temp: %.1f C | Humidity: %.1f %% | Zone: %s\n",
                  t, h,
                  z == SAFE ? "SAFE" : (z == MODERATE ? "MODERATE" : "AT RISK"));

    showZone(z);
    controlFan(t, h);
  }
}