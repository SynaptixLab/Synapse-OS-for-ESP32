#include <Arduino.h>
#include "Synapse.h"
SYNAPSE synapse;
// Headless boot is intentional. No GPIO or peripheral is initialized.
void setup() { synapse.system.bootSequence(synapse); }
void loop() { synapse.tock(millis()); delay(1); }
