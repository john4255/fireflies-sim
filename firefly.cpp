#include "firefly.h"
#include <cstdlib>
#include <iostream>

using namespace std;

FireFly::FireFly() {
    srand(time(0));
    int r = rand() % 100;
    double f = ((double) r) / 1000.0;
    thetaDot = 2.0 * 3.14 * f;
    theta = 0.0;
}

void FireFly::update() {
    // cout << thetaDot << endl;
    if (isOn) {
        isOn = false;
    }
    theta += thetaDot;
    if (theta > 2.0 * 3.14) {
        isOn = true;
        theta = 0.0;
    }
}

bool FireFly::checkIsOn() {
    return isOn;
}