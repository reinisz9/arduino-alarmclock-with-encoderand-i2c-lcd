#include <LiquidCrystal_I2C.h>
#include <RTClib.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);  // I2C address 0x27, 16 columns and 2 rows
RTC_DS1307 rtc;

//rotary encoder stuff
const int outputA = 4;
const int outputB = 16;
const int RotarSwitch = 17;
int Rotarysw;
int RotarSwitchState;
int LastSwitchState = HIGH;
int counter = 0;
int PickMenu = 0;
int aState;
int aLastState;
//pins
const int buzzer = 15;
const int flood = 26;

unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;
int pressCount;

int LcdTimeout = 1000;
int LastLcdTimeout = 0;

bool InSettings = false;
int LastCount = 0; //shot in the dark....
int balls; //debug

//stuff that changes
int wakeuptmh = 6;
int wakeuptmm = 0;
int hour, minute, second;
DateTime now;

unsigned long lastRotaryTime = 0;
const int debounceTime = 5; // ms

void setup() {
  Serial.begin(9600);
  InSettings = false;
  pressCount = 0;
  pinMode (outputA,INPUT);
  pinMode (outputB,INPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(flood, OUTPUT);
  pinMode(RotarSwitch, INPUT_PULLUP);
  
  lcd.init();        // Initialize the LCD
  lcd.backlight();   // Enable the backlight

  // SETUP RTC MODULE
  if (!rtc.begin()) {
    Serial.println("RTC module is NOT found");
    Serial.flush();
    while (true);  // Halt if RTC not found
  }
  aLastState = digitalRead(outputA);
  //rtc.adjust(DateTime(F(__DATE__), F(__TIME__))); //adits rtc time to when sketch was uploaded
}

void loop() {

  now = rtc.now();
  hour = now.hour();
  minute = now.minute();
  second = now.second();

  aState = digitalRead(outputA);
  Rotarysw = digitalRead(RotarSwitch);//i inverted it bc the pushbutton on the rotary encoder its inverted and i like my pushbuttons
  //traditional god dammit. pusshed is on and not is off. fuck you

  
  // aState = digitalRead(outputA);
  // if (aState != aLastState){     
  //   if (digitalRead(outputB) != aState) { 
  //     counter ++;
  //   } else {
  //     counter --;
  //   }
  // } 
  // aLastState = aState;
 

  if (Rotarysw != LastSwitchState) { //this is the button counter
    lastDebounceTime = millis();  // Reset debounce timer
  }

    if ((millis() - lastDebounceTime) > debounceDelay) {
    if (Rotarysw != RotarSwitchState) {
      RotarSwitchState = Rotarysw;

      if (RotarSwitchState == HIGH) { 
        pressCount++;
        Serial.print("Encoder Button Pressed: ");
        Serial.println(pressCount);
      }
    }
  }

    LastSwitchState = Rotarysw;
  Serial.println(counter);

checkEncoder();

  if(InSettings == false){

    //PickMenu = constrain(counter, 0, 1);
    //counter = 0;
    counter = constrain(counter, 0, 1);
  switch(counter){
    case 0:
    if(millis() - LastLcdTimeout > LcdTimeout){
    time();
    LastLcdTimeout = millis();
    }
   break;
   case 1:
   if(millis() - LastLcdTimeout > LcdTimeout){
       lcd.clear();
   lcd.setCursor(0, 0);
   lcd.print("edit alarm?");
   LastLcdTimeout = millis();
   }
   if(pressCount >= 0){
    SetAlarm();
   }
   break;
   case 2:
   //EditTime();
   break;
    }
  }

if(InSettings == true && counter == 1){
  SetAlarm();
  if(pressCount >= 2){
    InSettings = false;
    counter = 1;
  }
}
  


  
}

void SetAlarm(){
  InSettings = true;
  balls = true;
    if(millis() - LastLcdTimeout > LcdTimeout){
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("editing time :3");
      LastLcdTimeout = millis();
    }
  }

void time(){
  now = rtc.now();
  hour = now.hour();
  minute = now.minute();
  second = now.second();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Wake up: ");
  lcd.print(wakeuptmh);
  lcd.print(":");
  lcd.print(wakeuptmm);

  lcd.print(" ");
  lcd.print(counter);
  
  lcd.setCursor(0, 1);
  lcd.print("Time: ");
  lcd.print(hour);
  lcd.print(":");
  lcd.print(minute);
  lcd.print(":");
  lcd.print(second);
  //counter = 0; //so when your on this screen counter is 0
}

void checkEncoder() {
  if (millis() - lastRotaryTime > debounceTime) {
    int aState = digitalRead(outputA);
    if (aState != aLastState) {
      if (digitalRead(outputB) != aState) {
        counter++;
      } else {
        counter--;
      }
      lastRotaryTime = millis();
    }
    aLastState = aState;
  }
}