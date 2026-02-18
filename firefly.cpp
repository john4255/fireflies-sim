#include "firefly.h"
#include <cstdlib>
#include <iostream>

using namespace std;

FireFly::FireFly() {
    int r = rand() % 100;
    double period = ((double) r);
    thetaDot = 2.0 * 3.14 / period;

    int r2 = rand() % 100;
    double d = ((double) r2) / 100.0;
    theta = d * 2.0 * 3.14;
}

void FireFly::update() {
    // cout << thetaDot << endl;
    if (isOn) {
        isOn = false;
    }
    theta += thetaDot;
    if (theta > 2.0 * 3.14) {
        isOn = true;
        theta -= 2.0 * 3.14;
    }
}

bool FireFly::checkIsOn() {
    return isOn;
}