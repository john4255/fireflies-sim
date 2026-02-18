#ifndef FIREFLY
#define FIREFLY

class FireFly {
    private:
        double theta;
        double thetaDot;
        bool isOn;
    public:
        FireFly();
        void update();
        bool checkIsOn();
};

#endif