#include <Wire.h>
#include <SoftwareSerial.h>

#define FSR_PIN A0
#define Killswitch 4
#define EmergencySwitch 2
#define BlueLED 8
#define GreenLED 9

bool Killswitchval = false;
bool emergencySwitchval = false;

// Pre-defined pattern sequences validated during testing
int pattern1[] = {1, 1, 0, 0, 1, 1, 0, 0, 1, 1}; // 1100110011
int pattern2[] = {1, 1, 0, 1, 1, 0, 1, 1};       // 11011011

int currentPattern[10];
int pattern1Length = sizeof(pattern1) / sizeof(pattern1[0]);
int pattern2Length = sizeof(pattern2) / sizeof(pattern2[0]);
int threshold = 600;

SoftwareSerial mySerial(10, 11);

void setup() {
  Serial.begin(115200);
  pinMode(FSR_PIN, INPUT);
  pinMode(Killswitch, INPUT_PULLUP);
  pinMode(EmergencySwitch, INPUT_PULLUP);
  pinMode(BlueLED, OUTPUT);
  pinMode(GreenLED, OUTPUT);
  
  mySerial.begin(9600);
  digitalWrite(BlueLED, LOW);
  digitalWrite(GreenLED, LOW);
}

void loop() {
  int fsrValue = analogRead(FSR_PIN);
  int tap = (fsrValue > threshold) ? 1 : 0;
  int Killswitch_state = digitalRead(Killswitch);
  int EmergencySwitch_state = digitalRead(EmergencySwitch);
  
  // Shift window array for real-time stream tracking
  for (int i = 1; i < pattern1Length; i++) {
    currentPattern[i-1] = currentPattern[i];
  }
  currentPattern[pattern1Length - 1] = tap;
  
  Serial.println(fsrValue);
  
  if (fsrValue > threshold) {
    digitalWrite(BlueLED, HIGH);
  } else {
    digitalWrite(BlueLED, LOW);
  }
  
  bool patternDetected1 = true;
  bool patternDetected2 = true;
  
  for (int i = 0; i < pattern1Length; i++) {
    if (currentPattern[i] != pattern1[i]) {
      patternDetected1 = false;
      break;
    }
  }
  
  for (int i = 0; i < pattern2Length; i++) {
    if (currentPattern[i] != pattern2[i]) {
      patternDetected2 = false;
      break;
    }
  }
  
  Killswitchval = (Killswitch_state == LOW);
  emergencySwitchval = (EmergencySwitch_state == LOW);
  
  if (emergencySwitchval) {
    Serial.println("Emergency switch activated!");
    SendMessage("+918431411934", "Urgent! Help me immediately! Location: 12.935617018701898, 77.53426492242905");
    delay(1000);
  } 
  else if ((patternDetected1 || patternDetected2) && !Killswitchval) {
    Serial.println("Pattern Detected! Waiting for 6 seconds before sending SMS...");
    for (int i = 0; i < 6; i++) {
      delay(1000);
      Killswitch_state = digitalRead(Killswitch);
      if (Killswitch_state == LOW) {
        Serial.println("Kill switch pressed. Aborting SMS.");
        return;
      }
    }
    Serial.println("Sending SMS...");
    SendMessage("+918431411934", "Urgent! Help me immediately! Location: 12.935617018701898, 77.53426492242905");
    digitalWrite(GreenLED, HIGH);
    delay(3000);
    digitalWrite(GreenLED, LOW);
    delay(1000);
  } 
  else if (Killswitchval) {
    Serial.println("Operation killed, kill switch engaged.");
  }
  delay(500);
}

void SendMessage(String number, String message) {
  mySerial.println("AT+CMGF=1");
  delay(500);
  Serial.println(readSerial());
  mySerial.println("AT+CMGS=\"" + number + "\"");
  delay(500);
  Serial.println(readSerial());
  mySerial.print(message);
  delay(500);
  mySerial.write(26); 
  String response = readSerial();
  Serial.println(response);
  Serial.println("SMS SENT SUCCESSFULLY");
}

String readSerial() {
  delay(100);
  String data = "";
  while (mySerial.available()) {
    data += mySerial.readString();
  }
  return data;
}

