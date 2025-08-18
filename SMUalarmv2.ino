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
int pressCount = 0;

int LcdTimeout = 500;
int LastLcdTimeout = 0;

bool InSettings = false;
int LastCount; //shot in the dark....

//stuff that changes
int wakeuptmh = 6;
int wakeuptmm = 0;
int hour, minute, second;
DateTime now = rtc.now();

void setup() {
  Serial.begin(115200);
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

}
void loop() {
  aState = digitalRead(outputA);
  Rotarysw = digitalRead(!RotarSwitch);//i inverted it bc the pushbutton on the rotary encoder its inverted and i like my pushbuttons
  //traditional god dammit. pusshed is on and not is off. fuck you
  Serial.println(Rotarysw); //trying to debug

  if (Rotarysw != LastSwitchState) { //this is the button counter
    lastDebounceTime = millis();  // Reset debounce timer    no shit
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

  if (aState != aLastState){     
     if (digitalRead(outputB) != aState) { 
       counter ++;
     } else {
       counter --;
     }
   } 
   aLastState = aState;
  //how tf do i do this?? if i try to change alarm or time or anything like that it would probably try and use the switch case
  //again this is specculation but still uuaahhhhahhfhghhgfh
  PickMenu = constrain(counter, 0, 2);
  if(InSettings == false){
  switch(PickMenu){
    case 0:
    if(millis() - LastLcdTimeout > LcdTimeout){
    time();
    LastLcdTimeout = millis();
    
   }
   break;
   case 1:
   lcd.clear();
   lcd.setCursor(0, 0);
   lcd.print("edit alarm?");
   if(Rotarysw == HIGH){
    delay(500); //this is so that SetAlarm() dosnt enter hours instantly, havent tested yet
    SetAlarm();
    InSettings = true;
   }
   break;
   case 2:
   //EditTime();
   break;
    }
  }
}

void SetAlarm(){
  //once again a guess but maybe when your editing a setting like set alarm in this
  //example PickMenu should be paused somehow but idk how
  counter = 0;
  pressCount = 0;
  InSettings = true;
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print(wakeuptmh), lcd.print(":"), lcd.print(wakeuptmm);
//  if(Rotarysw == HIGH){
//    lcd.setCursor(0, 1), lcd.print("__");
//    wakeuptmh = counter;
//    delay(500); //not to enter minutes instantly idk if it works
//    if(Rotarysw == HIGH){                                                                      IM TRYING SOMETHING ELSE WITH BUTTON COUNTING AND SWITCHCASESE
//      lcd.clear();
//      lcd.setCursor(0, 0), lcd.print(wakeuptmh), lcd.print(":"), lcd.print(wakeuptmm);
//      lcd.setCursor(1,3), lcd.print("__");
//      counter = wakeuptmm;
//      wakeuptmm = counter;
//     delay(500); // so it dosnt exit imidiatly
      
    //}
 // }
  switch(pressCount){
    case 1:
    lcd.setCursor(0, 1), lcd.print("__");
    wakeuptmh = counter;
    break;
    case 2:
    lcd.clear();
      lcd.setCursor(0, 0), lcd.print(wakeuptmh), lcd.print(":"), lcd.print(wakeuptmm);
      lcd.setCursor(1,3), lcd.print("__");
      counter = wakeuptmm;
      wakeuptmm = counter;
      break;
      case 3:
      InSettings = false;
  }
  if(wakeuptmm >= 60){
    wakeuptmh ++;
  }
  if(wakeuptmh >= 24){
    wakeuptmh = 0;
    wakeuptmm = 0;
  }
}
void EditTime(){
  //wip and lazy
}