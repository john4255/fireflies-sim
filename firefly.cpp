#include "firefly.h"
#include <cstdlib>
#include <iostream>
#include <cmath>

using namespace std;

const double A = 0.5;
const double PI = 3.1415926535;
const double MEAN_OMEGA = 2.0;

FireFly::FireFly() {
    int randint = rand() % 100;
    double randd = ((double) randint) / 100.0;
    omega = MEAN_OMEGA - A + 2.0 * A * randd;

    int r2 = rand() % 100;
    double d = ((double) r2) / 100.0;
    theta = d * 2.0 * PI;
    bigTheta = theta;
}

void FireFly::update() {
    if (isOn) {
        isOn = false;
    }

    // Update state variables
    thetaDot = omega + A * sin(bigTheta - theta);
    theta += thetaDot;
    if (theta > 2.0 * PI) {
        isOn = true;
        theta -= 2.0 * PI;
    }
}

bool FireFly::checkIsOn() {
    return isOn;
}

void FireFly::notify() {
    bigTheta = 2.0 * PI;
}