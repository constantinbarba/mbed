


 #include "mbed.h"


BusOut lauflicht(PC_3,PC_2,PC_1,PC_0); // pc0, pc1, pc2 pc3
BusIn taster(PA_1, PA_0);

Ticker ticker;

const int codetabelle[8] = {0b1000, 0b1100, 0b0100, 0b0110, 0b0010, 0b0011, 0b0001, 0b1001}; // bin to decimal: 8, 12, 4, 6, 2, 3, 1, 9

volatile int zaehler = 0;
void takt(){
    zaehler = (zaehler + 1) % 8;
}

enum Zustaende {BA1, BA2, BA3};
Zustaende zustand = BA1;

void UP_BA2(){
    if(zaehler == 1 || zaehler == 3 || zaehler == 5 || zaehler == 7){
        lauflicht = codetabelle[zaehler];
        printf("Lauflicht BA2 = %d\n", zaehler);
    }
}

void UP_BA3(){
    lauflicht = codetabelle[zaehler];
    printf("Lauflicht BA3 = %d\n", zaehler);
}

void UP_BA1(){
    if(zaehler == 0 || zaehler == 2 || zaehler == 4 || zaehler == 6){
        lauflicht = codetabelle[zaehler]; // Lauflicht = 0,0,0,0
        printf("Lauflicht BA1 = %d\n", zaehler);
    }
}

int main() {
    ticker.attach(&takt, 750ms);

    taster.mode(PullDown);

    while (true) {

         if(taster.read() == 3){
            zustand = BA3;
            ThisThread::sleep_for(50ms);
        } else if (taster.read() == 2){
            zustand = BA2;
        } else if (taster.read() == 1){
            zustand = BA1;
        } 

        switch (zustand) {
            case BA1:
                UP_BA1();
                break;
            case BA2:
                UP_BA2();
                break;
            case BA3:
                UP_BA3();
                break;
        }
    }
}
  