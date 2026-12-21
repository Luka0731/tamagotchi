#include "src/core/statemachine/StateManager.h"


void setup() {
  Serial.begin(115200);

  statemachine::StateManager manager;
  manager.registerState();
}

void loop() {
  Serial.println("hi rat");
  delay(500);
}