#include <LiquidCrystal_I2C.h>
#include <RTClib.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);  // I2C address 0x27, 16 columns and 2 rows
RTC_DS1307 rtc;

//rotary encoder stuff
const int outputA = 4;
const int outputB = 16;
const int RotarSwitch = 17;
int aState;
int aLastState;
int LastSwitchState = HIGH;
int counter = 0;
int cunt = 0;
int Rotarysw;
int RotarSwitchState;
bool settings;
bool check = true;

const int buzzer = 15;
const int flood = 26;

unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;
int pressCount;

int LcdTimeout = 1000;
int LastLcdTimeout = 10;

//stuff that changes
int wakeuptmh = 6;
int wakeuptmm = 0;
int hour, minute, second;
DateTime now;

unsigned long lastRotaryTime = 0;
const int debounceTime = 10; // ms

void setup() {
  Serial.begin(9600);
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
  Rotarysw = digitalRead(RotarSwitch);

  aState = digitalRead(outputA);
  Rotarysw = digitalRead(RotarSwitch);//i inverted it bc the pushbutton on the rotary encoder its inverted and i like my pushbuttons
  //traditional god dammit. pusshed is on and not is off. fuck you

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

  while(check){
    checkEncoder();
  }
  
  counter = constrain(counter, 0, 1);
  
  if(counter > 0){
    checkEncoderTwo();
    settingsMenu();
    check = false;
    //balls = true;
  }
  else{
    check = true;
    if(millis() - LastLcdTimeout > LcdTimeout){
    time();
    }
  }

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

  void checkEncoderTwo() {
  if (millis() - lastRotaryTime > debounceTime) {
    int aState = digitalRead(outputA);
    if (aState != aLastState) {
      if (digitalRead(outputB) != aState) {
        cunt++;
      } else {
        cunt--;
      }
      lastRotaryTime = millis();
    }
    aLastState = aState;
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

void settingsMenu(){
//just a test for now
  cunt = constrain(cunt, 0, 2);
  pressCount = 0;
  if(millis() - LastLcdTimeout > LcdTimeout){

    switch (cunt){
      case 1:
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("-");
      lcd.setCursor(0, 1);
      lcd.print("time");
      lcd.setCursor(1,1);
      lcd.print("alarm");
      if(pressCount > 0){
        cunt = 0;
        check = true;
        pressCount = 0;
        //settings = false;
      }
      break;

      case 2:
      pressCount = 0;
      lcd.clear();
      lcd.setCursor(1, 0);
      lcd.print("-");
      lcd.setCursor(1, 1);
      lcd.print("alarm");
      lcd.setCursor(0,1);
      lcd.print("time");
      if(pressCount > 0){
        editTime();
        

    }
    break;
    }
  lcd.setCursor(0, 1);
  lcd.print("alarm");
  }
}
void editTime(){
 if(millis() - LastLcdTimeout > LcdTimeout){
  lcd.clear();
  lcd.setCursor(0,0);
    lcd.print("editing time :3");
  
 }
}