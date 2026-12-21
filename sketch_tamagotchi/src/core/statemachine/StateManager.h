#pragma once

#include <Arduino.h>



namespace statemachine {

    class StateManager {
        public:
            void registerState() {
                Serial.println("StateManager registered");
            }
    };

}
