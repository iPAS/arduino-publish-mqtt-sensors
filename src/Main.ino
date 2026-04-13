/**
 * @author Pasakorn Tiwatthanont
 *
 * Bug: arduino-vscode cannot find the header named with alphabet comming before the main .ino file.
 */
#include "global.h"


// ---------- Setup ----------
void setup() {
    vTaskDelay(1500 / portTICK_PERIOD_MS);  // Wait debugging console

    ets_printf("[%s::%s] Initialized @rev: %s" ENDL, __FILENAME__, __FUNCTION__, __GIT_SHA1_ID__);
}

// ---------- Main ----------
void loop() {

    taskYIELD();
}
