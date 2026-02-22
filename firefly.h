#ifndef FIREFLY
#define FIREFLY

class FireFly {
    private:
        double theta;
        double omega;
        double thetaDot;
        double bigTheta;
        double bigOmega;
        bool isOn;
    public:
        FireFly();
        void update();
        bool checkIsOn();
        void notify(double newBigOmega);
        double getThetaDot();
};

#endif