#include "serial.h"

void readserial() {
    String command; // for incoming serial data
    // send data only when you receive data:
    if (Serial.available() > 0) {
        // read the incoming byte:
        command = Serial.readStringUntil('\n');
    }
    menue(mainmenue, submenue, command);
}

void menue(int hauptmenue, int untermenue, String befehl) {
    //Serial.print(hauptmenue);
    //Serial.print(", ");
    //Serial.print(untermenue);
    //Serial.print(", ");
    //Serial.print(befehl+"\n");
}