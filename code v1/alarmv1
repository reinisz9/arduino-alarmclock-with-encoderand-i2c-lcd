#include <LiquidCrystal_I2C.h>
#include <RTClib.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);  // I2C address 0x27, 16 columns and 2 rows
RTC_DS1307 rtc;
const int buzzer = 15;
const int flood = 26;

const int outputA = 4;//stuff for rotary encoder
const int outputB = 16;
int counter = 0;
int aState;
int aLastState;
const int RotarSwitch = 17;
//int Rotarysw;
int LastRotarSwitch;
int Rotarysw;

int wakeuptmh = 6;
int wakeuptmm = 0;
int setField = 0; 
int hour, minute, second;
int tempHour = hour; 
int tempMinute = minute;
int menuState = 0;

unsigned long mills = millis();
const unsigned long lcdRefreshRate = 500;
unsigned long lastLcdRefresh = 0;

DateTime now = rtc.now();
//bool run = true; both of these bools where in a effort to make the alarm stop once pressed, i failed.
//bool sto;

void setup() {
  Serial.begin(115200);
  
  pinMode (outputA,INPUT);
  pinMode (outputB,INPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(flood, INPUT);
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

  // Uncomment to set RTC to the date & time when this sketch was compiled
  //rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
}

void loop() {
  aState = digitalRead(outputA);
  Rotarysw = digitalRead(RotarSwitch);
  Serial.println(Rotarysw);

  if (aState != aLastState){     
     if (digitalRead(outputB) != aState) { 
       counter ++;
     } else {
       counter --;
     }
   } 
   aLastState = aState;

   switch(menuState) {
    case 0:
        time();
        break;
    case 1:
        SetTime();
        break;
    case 2:
        SetAlarm();
        break;
}
  
  hour = now.hour();
  minute = now.minute();
  second = now.second();
  if(mills - lastLcdRefresh > lcdRefreshRate){
    time();
    lastLcdRefresh = millis();
  }
if(Rotarysw != LastRotarSwitch){
  lcd.setCursor(0,0);
  lcd.print("edit time");
  lcd.print("setalarm");

}
  //delay(500);
}


void SetTime() {
    lcd.setCursor(0, 0);
    lcd.print("Set Time:");
    lcd.setCursor(0, 1);
    lcd.print(tempHour); lcd.print(":"); lcd.print(tempMinute);

    if (aState != aLastState) {
        if (digitalRead(outputB) != aState) {
            if (setField == 0) tempHour++;
            else tempMinute++;
        } else {
            if (setField == 0) tempHour--;
            else tempMinute--;
        }
        aLastState = aState;
    }

    if (Rotarysw == LOW && LastRotarSwitch == HIGH) {
        setField++;
        if (setField > 1) {
            rtc.adjust(DateTime(now.year(), now.month(), now.day(), tempHour, tempMinute, 0));
            menuState = 0; // back to main
        }
    }
    LastRotarSwitch = Rotarysw;
}
void SetAlarm(){

}

void time(){
  //supposed to be the main screen showing whens the alarm set and when the alarm is gonna be
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Wake up: ");
  lcd.print(wakeuptmh);
  lcd.print(":");
  lcd.print(wakeuptmm);
  lcd.setCursor(0, 1);
  lcd.print("Time: ");
  lcd.print(hour);
  lcd.print(":");
  lcd.print(minute);
  lcd.print(":");
  lcd.print(second);
  Serial.print(Rotarysw);
  Serial.print(" ");
  Serial.println(counter);
}
