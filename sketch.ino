
// TAP-TALK - Device A
// ESP32 + 4 Pushbuttons + 2 LEDs
// Initial local testing with simulated reception

#define BTN_YES       13
#define BTN_NO        14
#define BTN_COME      27
#define BTN_SOS       26

#define LED_VIBRATION 25
#define LED_STATUS    33

unsigned long lastPressTime = 0;
const unsigned long debounceDelay = 250;

void setup() {
  Serial.begin(115200);

  pinMode(BTN_YES, INPUT_PULLUP);
  pinMode(BTN_NO, INPUT_PULLUP);
  pinMode(BTN_COME, INPUT_PULLUP);
  pinMode(BTN_SOS, INPUT_PULLUP);

  pinMode(LED_VIBRATION, OUTPUT);
  pinMode(LED_STATUS, OUTPUT);

  digitalWrite(LED_VIBRATION, LOW);
  digitalWrite(LED_STATUS, LOW);

  Serial.println("\n========================");
  Serial.println("TAP-TALK DEVICE A READY");
  Serial.println("========================");
  Serial.println("Press a button to send a message.");
  Serial.println("Type R in Serial Monitor to simulate reception.");
}

void loop() {
  if (millis() - lastPressTime > debounceDelay) {

    if (digitalRead(BTN_YES) == LOW) {
      sendMessage("YES");
    }

    else if (digitalRead(BTN_NO) == LOW) {
      sendMessage("NO");
    }

    else if (digitalRead(BTN_COME) == LOW) {
      sendMessage("COME HERE");
    }

    else if (digitalRead(BTN_SOS) == LOW) {
      sendMessage("SOS");
    }
  }

  // Simulate an incoming message using Serial Monitor
  if (Serial.available()) {
    char input = Serial.read();

    if (input == 'R' || input == 'r') {
      receiveMessage("YES");
    }
  }
}

void sendMessage(const char* message) {
  lastPressTime = millis();

  Serial.print("TRANSMITTING: ");
  Serial.println(message);

  digitalWrite(LED_STATUS, HIGH);
  delay(200);
  digitalWrite(LED_STATUS, LOW);

  // Simulated local transmission feedback
  Serial.println("Transmission test completed.");

  while (digitalRead(BTN_YES) == LOW ||
         digitalRead(BTN_NO) == LOW ||
         digitalRead(BTN_COME) == LOW ||
         digitalRead(BTN_SOS) == LOW) {
    delay(10);
  }
}

void receiveMessage(const char* message) {
  Serial.println("\n*** MESSAGE RECEIVED ***");
  Serial.print("Message: ");
  Serial.println(message);

  // LED represents the vibration motor
  digitalWrite(LED_VIBRATION, HIGH);
  delay(300);
  digitalWrite(LED_VIBRATION, LOW);

  Serial.println("ACK: Message received.");
  Serial.println("------------------------");
}
