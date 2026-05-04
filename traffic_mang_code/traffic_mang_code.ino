#include <SPI.h>
#include <LoRa.h>

// ================= LoRa PIN MAP =================
#define LORA_SS     16
#define LORA_RST    33
#define LORA_DIO0   32

// ================= TRAFFIC LIGHT PINS =================

// NORTH
#define N_RED     2
#define N_YELLOW  4
#define N_GREEN   5

// SOUTH
#define S_RED     18
#define S_YELLOW  19
#define S_GREEN   21

// EAST
#define E_RED     22
#define E_YELLOW  23
#define E_GREEN   25

// WEST
#define W_RED     26
#define W_YELLOW  27
#define W_GREEN   14

// ================= SETUP =================
void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(N_RED, OUTPUT); pinMode(N_YELLOW, OUTPUT); pinMode(N_GREEN, OUTPUT);
  pinMode(S_RED, OUTPUT); pinMode(S_YELLOW, OUTPUT); pinMode(S_GREEN, OUTPUT);
  pinMode(E_RED, OUTPUT); pinMode(E_YELLOW, OUTPUT); pinMode(E_GREEN, OUTPUT);
  pinMode(W_RED, OUTPUT); pinMode(W_YELLOW, OUTPUT); pinMode(W_GREEN, OUTPUT);

  allRed();

  SPI.begin(13, 12, 17, 16);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(433E6)) {
    Serial.println("❌ LoRa init failed");
    while (1);
  }

  Serial.println("✅ Emergency Traffic Receiver READY");
}

// ================= LOOP ==================
void loop() {
  int packetSize = LoRa.parsePacket();
  if (!packetSize) return;

  String msg = "";
  while (LoRa.available()) {
    msg += (char)LoRa.read();
  }

  msg.trim();
  Serial.println("📡 Received:");
  Serial.println(msg);
  Serial.println("--------------------");

  processDirection(msg);
}

// ================= DIRECTION PARSER =================
void processDirection(String msg) {

  int index = msg.indexOf("DIRECTION:");
  if (index == -1) {
    Serial.println("❌ DIRECTION not found");
    return;
  }

  String direction = msg.substring(index + 10);
  direction.trim();

  int nl = direction.indexOf('\n');
  if (nl != -1) direction = direction.substring(0, nl);

  direction.trim();
  Serial.println("➡️ Direction: " + direction);

  if (direction == "NORTH SOUTH" || direction == "SOUTH NORTH") {
    emergency_NS();
  }
  else if (direction == "NORTH EAST") {
    emergency_NE();
  }
  else if (direction == "NORTH WEST") {
    emergency_NW();
  }
  else if (direction == "EAST SOUTH") {
    emergency_ES();
  }
  else if (direction == "EAST WEST" || direction == "WEST EAST") {
    emergency_EW();
  }
  else {
    Serial.println("❌ Unknown direction");
  }
}

// ================= COMMON =================
void allRed() {
  digitalWrite(N_RED, HIGH); digitalWrite(N_GREEN, LOW); digitalWrite(N_YELLOW, LOW);
  digitalWrite(S_RED, HIGH); digitalWrite(S_GREEN, LOW); digitalWrite(S_YELLOW, LOW);
  digitalWrite(E_RED, HIGH); digitalWrite(E_GREEN, LOW); digitalWrite(E_YELLOW, LOW);
  digitalWrite(W_RED, HIGH); digitalWrite(W_GREEN, LOW); digitalWrite(W_YELLOW, LOW);
}

// ================= YELLOW BLINK =================
void blinkYellow(int y1, int y2) {
  for (int i = 0; i < 3; i++) {
    digitalWrite(y1, HIGH);
    digitalWrite(y2, HIGH);
    delay(300);
    digitalWrite(y1, LOW);
    digitalWrite(y2, LOW);
    delay(300);
  }
}

// ================= EMERGENCY LOGIC =================

// NORTH ↔ SOUTH
void emergency_NS() {
  allRed();
  blinkYellow(N_YELLOW, S_YELLOW);
  digitalWrite(N_RED, LOW); digitalWrite(N_GREEN, HIGH);
  digitalWrite(S_RED, LOW); digitalWrite(S_GREEN, HIGH);
  Serial.println("🚑 EMERGENCY: NORTH ↔ SOUTH GREEN");
}

// NORTH → EAST
void emergency_NE() {
  allRed();
  blinkYellow(N_YELLOW, E_YELLOW);
  digitalWrite(N_RED, LOW); digitalWrite(N_GREEN, HIGH);
  digitalWrite(E_RED, LOW); digitalWrite(E_GREEN, HIGH);
  Serial.println("🚑 EMERGENCY: NORTH → EAST GREEN");
}

// NORTH → WEST
void emergency_NW() {
  allRed();
  blinkYellow(N_YELLOW, W_YELLOW);
  digitalWrite(N_RED, LOW); digitalWrite(N_GREEN, HIGH);
  digitalWrite(W_RED, LOW); digitalWrite(W_GREEN, HIGH);
  Serial.println("🚑 EMERGENCY: NORTH → WEST GREEN");
}

// EAST → SOUTH
void emergency_ES() {
  allRed();
  blinkYellow(E_YELLOW, S_YELLOW);
  digitalWrite(E_RED, LOW); digitalWrite(E_GREEN, HIGH);
  digitalWrite(S_RED, LOW); digitalWrite(S_GREEN, HIGH);
  Serial.println("🚑 EMERGENCY: EAST → SOUTH GREEN");
}

// EAST ↔ WEST
void emergency_EW() {
  allRed();
  blinkYellow(E_YELLOW, W_YELLOW);
  digitalWrite(E_RED, LOW); digitalWrite(E_GREEN, HIGH);
  digitalWrite(W_RED, LOW); digitalWrite(W_GREEN, HIGH);
  Serial.println("🚑 EMERGENCY: EAST ↔ WEST GREEN");
}


Receiving Side