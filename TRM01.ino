#include <IRremote.hpp>

#define IR_RECEIVE_PIN 2
#define IR_SEND_PIN 3
#define BUTTON_PIN 4

IRData lastSignal;
bool hasSignal = false;

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(IR_RECEIVE_PIN, DISABLE_LED_FEEDBACK);
  IrSender.begin(IR_SEND_PIN);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.println("Ready — point remote and press a button to record");
}

void loop() {
  if (IrReceiver.decode()) {
    if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)
        && IrReceiver.decodedIRData.protocol != UNKNOWN) {

      lastSignal = IrReceiver.decodedIRData;
      hasSignal = true;

      Serial.print("Saved — Proto: ");
      Serial.print(getProtocolString(lastSignal.protocol));
      Serial.print(" | Addr: 0x");
      Serial.print(lastSignal.address, HEX);
      Serial.print(" | Cmd: 0x");
      Serial.println(lastSignal.command, HEX);
    }
    IrReceiver.resume();
  }

  if (digitalRead(BUTTON_PIN) == LOW) {
    delay(50);  // debounce
    if (digitalRead(BUTTON_PIN) == LOW) {
      if (hasSignal) {
        Serial.println("Transmitting...");
        IrSender.write(&lastSignal);
        Serial.println("Done!");
      } else {
        Serial.println("No signal saved yet!");
      }
      while (digitalRead(BUTTON_PIN) == LOW);  // wait for release
    }
  }
}
