const int buttonPin = 2;
const int rled=9;
const int gled=10;
const int bled=11;
int buttonState =0;

bool buttonPress=false;
unsigned long pressingTime=0;
const int longPressInterval=2000;

int lightNum=0;
int rledcolor=0;
int gledcolor=0;
int bledcolor=0;
int rcurrent=0;
int gcurrent=0;
int bcurrent=0;
int rlightcolor=0;
int glightcolor=0;
int blightcolor=0;

int currentMode=0;
unsigned long blinkTimer=0;
const int blinkInterval = 500;
bool blinkOn =true;

const int fadeAmount=2;
int fadeDirection=1;
void setup() {
  // put your setup code here, to run once:
  pinMode(buttonPin,INPUT);
  pinMode(rled,OUTPUT);
  pinMode(gled,OUTPUT);
  pinMode(bled,OUTPUT);
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  checkButton();
  setRGBcolor(rcurrent,gcurrent,bcurrent);
  updateLEDcolor();
}
void setRGBcolor(int r, int g,int b){
  analogWrite(rled,r);
  analogWrite(gled,g);
  analogWrite(bled,b);
}
void checkButton(){
  buttonState = digitalRead(buttonPin);

  if(buttonState == 1&&!buttonPress){
    pressingTime=millis();
    buttonPress=true;
  }
  if(buttonState == 0&&!buttonPress){
    unsigned long currentTime = millis();
    if(currentTime - pressingTime< longPressInterval){
      Serial.println("short click");
      changeLEDcolor();
      changeMode();
    }
    buttonPress=false;
  }
  else{
    Serial.println("long click");
    digitalWrite(rled,1);
    digitalWrite(gled,1);
    digitalWrite(bled,1);

  }
}
void changeLEDcolor(){
  lightNum=lightNum+1;
  if(lightNum>=3)
    lightNum=0;
  if(lightNum==0){
     rledcolor=255;
     gledcolor=0;
     bledcolor=255;
  }

  if(lightNum==1){
     rledcolor=0;
     gledcolor=0;
     bledcolor=255;
  }
    
  if(lightNum==2){
     rledcolor=0;
     gledcolor=255;
     bledcolor=255;
  }

}
void changeMode(){
  currentMode = currentMode+1;
  if (currentMode >=3){
    currentMode =0;
  }
  if(currentMode == 1){
    blinkTimer=0;
    blinkOn =true;
  }
  if(currentMode == 2){
    fadeDirection=1;
  }
}
void updateLEDcolor(){
  if(currentMode == 0 ){
    rcurrent=rlightcolor;
    bcurrent=blightcolor;
    gcurrent=glightcolor;
  }
  else if(currentMode==1){
    unsigned long currentTimer = millis();
    if(currentTimer- blinkTimer> blinkInterval){
      blinkOn=!blinkOn;
      blinkTimer = currentTimer;
    }
    if(blinkOn){
    rcurrent=rlightcolor;
    bcurrent=blightcolor;
    gcurrent=glightcolor;

  }
  else{
    rcurrent=255;
    bcurrent=255;
    gcurrent=255;

  }
  }
  
  else if (currentMode==2){
    bool negativeDir=false;
    if(rlightcolor==0){
      rcurrent = rcurrent + fadeDirection*fadeAmount;
      if(rcurrent=rcurrent>(255-rlightcolor)||(rcurrent<0)){
        negativeDir=true;
      }
      if(rcurrent<0)rcurrent=0;
      if(rcurrent>255)rcurrent=255;
    }

        if(glightcolor==0){
      gcurrent = gcurrent + fadeDirection*fadeAmount;
      if(gcurrent=rcurrent>(255-glightcolor)||(gcurrent<0)){
        negativeDir=true;
      }
      if(gcurrent<0)gcurrent=0;
      if(gcurrent>255)gcurrent=255;
    }
    
        if(blightcolor==0){
      bcurrent = bcurrent + fadeDirection*fadeAmount;
      if(bcurrent=bcurrent>(255-blightcolor)||(bcurrent<0)){
        negativeDir=true;
      }
      if(bcurrent<0)bcurrent=0;
      if(bcurrent>255)bcurrent=255;
    }
    if(negativeDir){
      fadeDirection=-fadeDirection;

      delay(10);
    }
  }
}