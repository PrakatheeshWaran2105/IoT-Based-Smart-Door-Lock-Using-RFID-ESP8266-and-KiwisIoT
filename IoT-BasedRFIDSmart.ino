
#include <ESP8266WiFi.h>
#include <SPI.h>
#include <MFRC522.h>
#include <KiwisIoT.h>

// ============== RFID PINS ==============
#define SS_PIN D2
#define RST_PIN D1

// ============== OUTPUT PINS ==============
#define LOCK_PIN D0
#define BUZZER_PIN D3
#define GREEN_LED D4
#define RED_LED D8

// ============== WIFI DETAILS ==============
const char* ssid = "wifi name";
const char* password = "wifipassword";

// ============== KIWISIOT ==============
const char* topic = "dash_ID";

KiwisIoT kiwis(ssid, password, topic);

// ============== RFID OBJECT ==============
MFRC522 rfid(SS_PIN, RST_PIN);

// ============== EMPLOYEE DETAILS ==============
struct Employee {
  byte uid[10];
  byte uidLength;
  const char* name;
  const char* organization;
  const char* designation;
};

Employee employees[] = {
  {
    {0xDE, 0xAD, 0xBE, 0xEF},
    4,
    "Prakatheeshwaran.R",
    "Kiwistron",
    "Fullstack Developer"
  }
};

const int employeeCount =
  sizeof(employees) / sizeof(employees[0]);

// ============== DOOR CONTROL ==============
bool doorUnlocked = false;
unsigned long unlockStart = 0;
const unsigned long unlockDuration = 5000;

// ============== DASHBOARD SEND ==============
void sendDashboard(const char* name,
                   const char* access,
                   const char* door) {

  Serial.println("Sending dashboard data...");

  kiwis.send("0", name);
  kiwis.send("1", access);
  kiwis.send("2", door);
}

// ============== FIND EMPLOYEE ==============
int findEmployee() {

  for (int e = 0; e < employeeCount; e++) {

    if (rfid.uid.size != employees[e].uidLength) {
      continue;
    }

    bool matched = true;

    for (byte i = 0; i < rfid.uid.size; i++) {
      if (rfid.uid.uidByte[i] != employees[e].uid[i]) {
        matched = false;
        break;
      }
    }

    if (matched) return e;
  }

  return -1;
}

// ============== ACCESS GRANTED ==============
void accessGranted(int index) {

  Employee &employee = employees[index];

  Serial.println();
  Serial.println("===== ACCESS GRANTED =====");

  Serial.print("Employee: ");
  Serial.println(employee.name);

  Serial.print("Organization: ");
  Serial.println(employee.organization);

  Serial.print("Designation: ");
  Serial.println(employee.designation);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);

  digitalWrite(BUZZER_PIN, HIGH);
  delay(150);
  digitalWrite(BUZZER_PIN, LOW);

  digitalWrite(LOCK_PIN, HIGH);

  doorUnlocked = true;
  unlockStart = millis();

  sendDashboard(
    employee.name,
    "Access Granted",
    "Door Unlocked"
  );
}

// ============== ACCESS DENIED ==============
void accessDenied() {

  Serial.println();
  Serial.println("===== ACCESS DENIED =====");
  Serial.println("Employee: Unknown");

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);

  for (int i = 0; i < 3; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(120);
    digitalWrite(BUZZER_PIN, LOW);
    delay(120);
  }

  digitalWrite(RED_LED, LOW);

  sendDashboard(
    "Unknown Employee",
    "Access Denied",
    "Door Locked"
  );
}

// ============== SETUP ==============
void setup() {

  Serial.begin(115200);
  delay(500);

  pinMode(LOCK_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  digitalWrite(LOCK_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  SPI.begin();
  rfid.PCD_Init();

  Serial.println();
  Serial.println("==============================");
  Serial.println("KIWISTRON RFID SMART DOOR LOCK");
  Serial.println("==============================");

  // Initialize KiwisIoT WiFi and MQTT
  Serial.println("Starting KiwisIoT...");

  kiwis.begin();

  Serial.println("KiwisIoT initialization started");

  Serial.println("Scan your employee ID card...");
}

// ============== MAIN LOOP ==============
void loop() {

  // Keep KiwisIoT connection alive
  kiwis.run();

  // Automatically lock after 5 seconds
  if (doorUnlocked &&
      millis() - unlockStart >= unlockDuration) {

    digitalWrite(LOCK_PIN, LOW);
    digitalWrite(GREEN_LED, LOW);

    doorUnlocked = false;

    Serial.println("DOOR LOCKED");

    sendDashboard(
      "Prakatheeshwaran.R",
      "Access Granted",
      "Door Locked"
    );
  }

  // Scan RFID
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  Serial.print("Card UID: ");

  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) {
      Serial.print("0");
    }

    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");
  }

  Serial.println();

  int employeeIndex = findEmployee();

  if (employeeIndex >= 0) {
    accessGranted(employeeIndex);
  } else {
    accessDenied();
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  Serial.println("Scan ID card again...");
}
