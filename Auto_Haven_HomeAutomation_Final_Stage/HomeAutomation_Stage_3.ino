#include <Wire.h>
#include <LiquidCrystal_I2C.h>


// Initialize the LCD with I2C address 0x27 (adjust if needed)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- Define PWM pins for MOSFET control ---
// Use D5 for the motor (Fan) and D6 for the LED (Light)
const int motorPWM = 5;
const int ledPWM   = 6;

// Initialize state variables:
// The LED and motor start off (0 brightness/speed)
int currentBrightness = 0; // LED brightness (range: 17 to 255)
int currentMotorSpeed = 0; // Motor speed (range: 51 to 255)

void setup() {
  // Set up PWM pins as outputs for the LED and motor.
  pinMode(motorPWM, OUTPUT);
  pinMode(ledPWM, OUTPUT);
  
  // Initially, ensure both outputs are OFF
  analogWrite(motorPWM, 0);
  analogWrite(ledPWM, 0);

  // Initialize the LCD but keep it off initially.
  lcd.begin(16,2);
  lcd.noDisplay();    // Keep the LCD display turned off at startup
  lcd.clear();

  // Start Serial for manual input (9600 baud)
  Serial.begin(9600);
  Serial.println("Manual mode active. Enter a command number (1-13).");
  printManualMenu();
}

void loop() {
  // Process manual commands via Serial Monitor
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    if (input.length() > 0) {
      // If the input starts with a digit, assume it's a manual numeric option
      if (isDigit(input.charAt(0))) {
        int option = input.toInt();
        executeManualCommand(option);
      } else {
        Serial.println("Invalid input. Please enter a number between 1 and 13.");
      }
      printManualMenu();
    }
  }
}

// Command Execution: called by both manual numeric mapping and direct command (if desired)
void executeCommand(String command) {
  // --- TV Section: LCD control ---
  if (command == "TV_ON") {
    // Turn on LCD display (without backlight, per your requirement)
    lcd.display();
    lcd.backlight();
    delay(1000); // Wait 1 second after turning on LCD

    // Display a series of messages with 2-second gaps
    lcd.clear();
    lcd.print("Hello!!");
    Serial.println("LCD: Hello!!");
    delay(1000);

    lcd.clear();
    lcd.print("Welcome to");
    Serial.println("LCD: Welcome to");
    delay(1000);

    lcd.clear();
    lcd.print("POLARIZER!!");
    Serial.println("LCD: POLARIZER!!");
    delay(1000);

    lcd.clear();
    lcd.print("This is");
    Serial.println("LCD: This is");
    delay(1000);

    lcd.clear();
    lcd.print("Home Automation");
    Serial.println("LCD: Auto Haven");
    delay(1000);

    lcd.clear();
    lcd.print("Thank You!");
    Serial.println("LCD: Thank You!");
  }
  else if (command == "TV_OFF") {
    // Turn off the LCD display
    lcd.noDisplay();
    lcd.noBacklight();
    Serial.println("LCD turned OFF.");
  }
  
  // --- Light Section: LED control ---
  else if (command == "LED_ON") {
    // Turn LED on at maximum brightness (PWM value 255)
    currentBrightness = 255;
    analogWrite(ledPWM, currentBrightness);
    Serial.println("LED turned ON at brightness 255.");
  }
  else if (command == "LED_OFF") {
    // Turn LED off and reset brightness to 0
    analogWrite(ledPWM, 0);
    currentBrightness = 0;
    Serial.println("LED turned OFF.");
  }
  else if (command == "LED_PLUS") {
    // Increase LED brightness by 17 (max 255)
    if (currentBrightness == 0) {
      Serial.println("LED is off. Please turn it on first with LED_ON.");
    } else if (currentBrightness < 255) {
      currentBrightness += 17;
      if (currentBrightness > 255) currentBrightness = 255;
      analogWrite(ledPWM, currentBrightness);
      Serial.print("LED brightness increased to ");
      Serial.println(currentBrightness);
    } else {
      Serial.println("LED is at maximum brightness.");
    }
  }
  else if (command == "LED_MINUS") {
    // Decrease LED brightness by 17 (min 17)
    if (currentBrightness == 0) {
      Serial.println("LED is off. Please turn it on first with LED_ON.");
    } else if (currentBrightness > 17) {
      currentBrightness -= 17;
      if (currentBrightness < 17) currentBrightness = 17;
      analogWrite(ledPWM, currentBrightness);
      Serial.print("LED brightness decreased to ");
      Serial.println(currentBrightness);
    } else {
      Serial.println("LED is at minimum brightness.");
    }
  }
  
  // --- Fan Section: Motor control ---
  else if (command == "FAN_ON") {
    // Turn motor/fan on at maximum speed (PWM 255)
    currentMotorSpeed = 255;
    analogWrite(motorPWM, currentMotorSpeed);
    Serial.println("Fan turned ON at maximum speed.");
  }
  else if (command == "FAN_OFF") {
    // Turn motor/fan off and reset motor speed to 0
    analogWrite(motorPWM, 0);
    currentMotorSpeed = 0;
    Serial.println("Fan turned OFF.");
  }
  else if (command.startsWith("FAN_SPEED_")) {
    // Set fan speed based on numeric level (1 to 5)
    int speedLevel = command.substring(10).toInt();
    if (speedLevel >= 1 && speedLevel <= 5) {
      currentMotorSpeed = speedLevel * 51; // Mapping: 1→51, 2→102, etc.
      analogWrite(motorPWM, currentMotorSpeed);
      Serial.print("Fan speed set to ");
      Serial.println(currentMotorSpeed);
    } else {
      Serial.println("Invalid fan speed level.");
    }
  }
  else {
    Serial.println("Unknown command received.");
  }
}

// Print the manual control menu listing numeric options
void printManualMenu() {
  Serial.println("\nManual Control Menu:");
  Serial.println("1: TV ON");
  Serial.println("2: TV OFF");
  Serial.println("3: LED ON");
  Serial.println("4: LED OFF");
  Serial.println("5: LED PLUS (increase brightness)");
  Serial.println("6: LED MINUS (decrease brightness)");
  Serial.println("7: FAN ON");
  Serial.println("8: FAN OFF");
  Serial.println("9: FAN SPEED 1 (51)");
  Serial.println("10: FAN SPEED 2 (102)");
  Serial.println("11: FAN SPEED 3 (153)");
  Serial.println("12: FAN SPEED 4 (204)");
  Serial.println("13: FAN SPEED 5 (255)");
  Serial.print("Enter your option: ");
}

// Map numeric options (1-13) to textual commands for execution.
void executeManualCommand(int option) {
  switch(option) {
    case 1:
      executeCommand("TV_ON");
      break;
    case 2:
      executeCommand("TV_OFF");
      break;
    case 3:
      executeCommand("LED_ON");
      break;
    case 4:
      executeCommand("LED_OFF");
      break;
    case 5:
      executeCommand("LED_PLUS");
      break;
    case 6:
      executeCommand("LED_MINUS");
      break;
    case 7:
      executeCommand("FAN_ON");
      break;
    case 8:
      executeCommand("FAN_OFF");
      break;
    case 9:
      executeCommand("FAN_SPEED_1");
      break;
    case 10:
      executeCommand("FAN_SPEED_2");
      break;
    case 11:
      executeCommand("FAN_SPEED_3");
      break;
    case 12:
      executeCommand("FAN_SPEED_4");
      break;
    case 13:
      executeCommand("FAN_SPEED_5");
      break;
    default:
      Serial.println("Invalid option. Please choose from the menu.");
      break;
  }
}
