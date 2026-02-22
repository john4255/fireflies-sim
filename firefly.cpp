#include "firefly.h"
#include <cstdlib>
#include <iostream>
#include <cmath>

using namespace std;

const double PI = 3.1415926535;
const double MEAN_T = 100; // 0.25s
const double MEAN_OMEGA = 2.0 * PI / MEAN_T;
const double A = 0.65 * MEAN_OMEGA;

FireFly::FireFly() {
    int randint = rand() % 100;
    double randd = ((double) randint) / 100.0;
    omega = MEAN_OMEGA - 0.5 * A + randd * A;
    // omega = MEAN_OMEGA;
    thetaDot = omega;

    randint = rand() % 100;
    randd = ((double) randint) / 100.0;
    theta = randd * 2.0 * PI;

    bigTheta = theta;
    bigOmega = omega;
}

void FireFly::update() {
    if (isOn) {
        isOn = false;
    }
    
    // Update state
    thetaDot = omega + A * sin(bigTheta - theta);
    theta += thetaDot;
    bigTheta += bigOmega;
    if (theta > 2.0 * PI) {
        isOn = true;
        theta -= 2.0 * PI;
    }
}

bool FireFly::checkIsOn() {
    return isOn;
}

void FireFly::notify(double newBigOmega) {
    bigTheta = 0.0;
    bigOmega = newBigOmega;
}

double FireFly::getThetaDot() {
    return thetaDot;
}