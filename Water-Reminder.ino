const int ledPin = 2; 
unsigned long reminderInterval = 1UL * 60UL * 1000UL;    
unsigned long blinkDuration = 30UL * 1000UL;           
unsigned long blinkSpeed = 300;
unsigned long lastReminderTime = 0;
unsigned long blinkStartTime = 0;
bool isBlinking = false;
bool ledState = false;
unsigned long lastBlinkToggle = 0;

void setup() {
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  Serial.begin(115200);
  Serial.println("جهاز تذكير شرب الماء جاهز!");
  lastReminderTime = millis();
}

void loop() {
  unsigned long currentTime = millis();

  // تحقق: هل حان وقت التذكير؟
  if (!isBlinking && (currentTime - lastReminderTime >= reminderInterval)) {
    isBlinking = true;
    blinkStartTime = currentTime;
    Serial.println("وقت شرب الماء! 💧");
  }

  
  if (isBlinking) {
    // وميض سريع
    if (currentTime - lastBlinkToggle >= blinkSpeed) {
      ledState = !ledState;
      digitalWrite(ledPin, ledState);
      lastBlinkToggle = currentTime;
    }

  
    if (currentTime - blinkStartTime >= blinkDuration) {
      isBlinking = false;
      digitalWrite(ledPin, LOW);
      lastReminderTime = currentTime;
      Serial.println("انتهى التذكير، العد التنازلي بدأ من جديد");
    }
  }
}

