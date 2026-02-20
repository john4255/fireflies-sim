#ifndef FIREFLY
#define FIREFLY

class FireFly {
    private:
        double theta;
        double thetaDot;
        double omega;
        double bigTheta;
        bool isOn;
    public:
        FireFly();
        void update();
        bool checkIsOn();
        void notify();
        double getThetaDot();
};

#endif