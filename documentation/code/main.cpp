#include <Arduino.h>

//VOLTAGE CONTROL 
const int bjtVchar = 22;
const int bjtVmanual = 23;
//VOLTAGE POT
const int vcs = 18;
const int vinc = 19;
const int vud = 21;

//CURRENT CONTROL
const int bjtIchar = 26;
const int bjtImanual = 27;
//CURRENT POT
const int ics = 12;
const int iinc = 25;
const int iud = 13;





//MODE CONTROL
const int modeButton = 16;
String mode = "static";
int lastModeButtonStatus = HIGH;



const unsigned long bounce = 80;
unsigned long changeModeTime = 0;




//Modo Estático
void staticVoltage() {
  digitalWrite(bjtVmanual, LOW);
  pinMode(bjtVmanual, OUTPUT);

  digitalWrite(bjtImanual, LOW);
  pinMode(bjtImanual, OUTPUT);


  digitalWrite(bjtVchar, LOW);
  pinMode(bjtVchar, OUTPUT);

  digitalWrite(bjtIchar, LOW);
  pinMode(bjtIchar, OUTPUT);

};


//Modo Manual 0-24V
void manual() {
  digitalWrite(bjtVmanual, HIGH);

  digitalWrite(bjtImanual, HIGH);


  digitalWrite(bjtVchar, LOW);

  digitalWrite(bjtIchar, LOW);

};



//Modo Cargador
void charger() {
  digitalWrite(bjtVmanual, LOW);

  digitalWrite(bjtImanual, LOW);


  digitalWrite(bjtVchar, HIGH);

  digitalWrite(bjtIchar, HIGH);
};





void setup() {
  digitalWrite(bjtVmanual, LOW);
  pinMode(bjtVmanual, OUTPUT);

  digitalWrite(bjtImanual, LOW);
  pinMode(bjtImanual, OUTPUT);


  digitalWrite(bjtVchar, LOW);
  pinMode(bjtVchar, OUTPUT);

  digitalWrite(bjtIchar, LOW);
  pinMode(bjtIchar, OUTPUT);  


  pinMode(modeButton, INPUT_PULLUP);




};


void loop() {
  unsigned long now = millis(); //Cuanto tiempo ha transcurrido hasta ahora
  int modeButtonStatus = digitalRead(modeButton); //que marca el boton

  if (modeButtonStatus == LOW && lastModeButtonStatus == HIGH){
    if ((now - changeModeTime) >= bounce){ //changemodetime es mas adelante, pero esta linea es para que no se pudra todo con los rebotes
      if (mode == "static"){
        manual();
        mode = "manual";

      }
      else if(mode == "manual") {
        charger();
        mode = "charger";
      }
      else{
        staticVoltage();
        mode = "static";
      };
      changeModeTime=now;
    };

  };

  lastModeButtonStatus=modeButtonStatus;

};
