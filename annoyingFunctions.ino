void time(){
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
  counter = 0; //so when your on this screen counter is 0
}