#include <BluetoothSerial.h>
#include <ESP32Servo.h>

BluetoothSerial SerialBT;

// Servo objects
Servo s1, s2, s3, s4;

// Servo angles
int a1 = 90;  // Base (S1)
int a2 = 90;  // Arm (S2)
int a3 = 90;  // Arm (S3)
int a4 = 90;  // Gripper (S4)

// Buffer for incoming data
String data = "";

void setup() {
  Serial.begin(115200);
  SerialBT.begin("RobotArm");  // Bluetooth name

  // Allocate timers (important for ESP32)
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  // Attach servos (change pins if needed)
  s1.attach(23, 500, 2400);
  s2.attach(27, 500, 2400);
  s3.attach(18, 500, 2400);
  s4.attach(13, 500, 2400);

  // Initial position
  s1.write(a1);
  s2.write(a2);
  s3.write(a3);
  s4.write(a4);

  Serial.println("=== ROBOT ARM READY ===");
}

void loop() {

  while (SerialBT.available()) {
    char c = SerialBT.read();

    // Detect start of new command
    if (c == 'A' || c == 'B' || c == 'C' || c == 'D') {
      if (data.length() > 0) {
        processCommand(data);
        data = "";
      }
    }

    data += c;
  }
}

// Function to process command
void processCommand(String cmd) {
  char servoID = cmd.charAt(0);
  int value = cmd.substring(1).toInt();

  value = constrain(value, 0, 180); // safety

  switch (servoID) {

    case 'A':  // S1 Base Rotation
      a1 = value;
      s1.write(a1);
      Serial.print("S1 → ");
      Serial.println(a1);
      break;

    case 'B':  // S2 Arm Up/Down
      a2 = value;
      s2.write(a2);
      Serial.print("S2 → ");
      Serial.println(a2);
      break;

    case 'C':  // S3 Arm Extension
      a3 = value;
      s3.write(a3);
      Serial.print("S3 → ");
      Serial.println(a3);
      break;

    case 'D':  // S4 Gripper
      a4 = value;
      s4.write(a4);
      Serial.print("S4 (Gripper) → ");
      Serial.println(a4);
      break;
  }
}