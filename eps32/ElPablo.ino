#include <ServoC6.h>
#include <ServoC6Core.h>
#include <ServoC6Feedback.h>
#include <ServoConfig.h>
#include <ServoPins.h>
#include <drv8231A.h>
#include <WiFi.h>
#include <Wire.h>
#include "Adafruit_TCS34725.h"



//define PINS
#define PIN_SDA_RGB 23
#define PIN_SCL_RGB 22
#define ot_sortierung 47
#define ot 0
#define LED_PIN 21





 // Initialisierung des Sensors
Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);
 
 const char* ssid = "ELPABLO";
 const char* password = "MrTrutle";
  WiFiServer server(1234);
  WiFiClient client;

 Servo360 motorL(SERVO_6);
 Servo360 motorR(SERVO_5);
 Servo360 Schlitten(SERVO_3);
 Servo360 Sortierung(SERVO_1);
 

 volatile bool zehnHzhandle = false;
 volatile bool sorthandle = false;
 volatile bool greifhandle = false;
 volatile bool zitterhandle = false;
 bool sortstate = false;
 bool zehnHzstate = false;
 bool greifenstate = false;
 bool zitterstate = false;
 int tick = 0;
 




void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println("Verbinde mit WLAN...");
  WiFi.softAP(ssid, password, 1, false);


  Serial.println("AP gestartet!");
  Serial.println(WiFi.softAPIP());
  delay(500);
  server.begin();
  delay(500);
  motorL.setControlMode(SPEED_CONTROL);
  motorR.setControlMode(SPEED_CONTROL);
  Schlitten.setControlMode(POSITION_CONTROL);
  Schlitten.setPositionControlSpeed(500);
  Schlitten.setGoal(0,ot);
  delay(1000);
  pinMode(LED_PIN, OUTPUT);
 //Sortierung Setup
  Serial.println("--- TCS34725 Test startet ---");

  Wire.begin(PIN_SDA_RGB, PIN_SCL_RGB);
    if (tcs.begin()) {
    Serial.println("Sensor gefunden! Messung startet...");
  } else {
    Serial.println("KEIN SENSOR GEFUNDEN! Bitte Pins (SDA) und (SCL) prüfen.");
  }
  Sortierung.setControlMode(POSITION_CONTROL);
  Sortierung.setPositionControlSpeed(550);
  Sortierung.setGoal(0,ot_sortierung);
 delay(1000);
  


}


void loop() {

  if (!client || !client.connected()){
      client = server.available();
      if(client){
        client.setNoDelay(true);
      }
    }
    if (client && client.connected()) {
  static unsigned long t=0;
  if(millis()-t>1000){
    t=millis();
   // Serial.print("connected, avail=");
    //Serial.println(client.available());
  }
}
   
  char c= lesen();
  if (c != '\0') { Serial.print("RX: "); Serial.println(c); }
    if(c != '\0'){
      switch(c){
        case 'w': 
        drive_forward(); 
        break;

        case 'a': 
        drive_left();
        break;

        case 's': 
        drive_backward();
        break;

        case 'd': 
        drive_right();
        break;

        case 'b': 
        stop();
        break;

        case '1':
         if(!sortstate){
        sort();
        } else {
        sortstop();
        }
        sortstate = !sortstate;
        break;

        case '2':
         if(!zehnHzstate){
        zehnHz();
        } else {
        zehnHzstop();
        }
        zehnHzstate = !zehnHzstate;
        break;

        case '3':
         if(!greifenstate){
        greifen();
        } else {
        loslassen();
        }
        greifenstate = !greifenstate;
        break;

         case '4':
         Serial.println("LED");
        LED();
        delay(100);
        LED();
        delay(100);
        LED();
        delay(100);
        LED();
        break;

         case '5':
         if(!zitterstate){
        greifen();
        } else {
        loslassen();
        }
        zitterstate = !zitterstate;
        break;
      }
    }
    
handleZehnHz();
handlezitter();
handlesort();
handlegreifen();
}


char lesen()
{
    if(client && client.connected() && client.available() > 0){
      char c = client.read();
    return c;
    }
    return '\0';

}

void drive_forward(){
  motorL.setSpeed(300);
  motorR.setSpeed(-300);
  Serial.println("w");
}

void drive_right(){
  motorL.setSpeed(500);
  motorR.setSpeed(300);
  Serial.println("d");

 }

 void drive_left(){
  motorL.setSpeed(-300);
  motorR.setSpeed(-500);
  Serial.println("a");
 }

 void drive_backward(){
  motorL.setSpeed(-300);
  motorR.setSpeed(300);
  Serial.println("s");
  
 }

 void stop()
 {
  motorL.stop();
  motorR.stop();
  Serial.println("b");
 }


void sort()
{
    sorthandle = true;
  Serial.println("1");
}
void sortstop()
 {
   sorthandle = false;
 }

  void greifen()
 {
    greifhandle = true;
  Serial.println("3");

 }

void loslassen()
{
  greifhandle = false;
  Schlitten.setGoal(0,ot);
  tick  = 0;

}

void zehnHz()
 {
  zehnHzhandle = true;
  Serial.println("2");
 }


void zehnHzstop()
 {
    zehnHzhandle = false;    
    stop();
    Serial.println("4");
 }

 void zitter()
 {
    zitterhandle = true;

 }

 void zitternicht()
 {
    zitterhandle = false; 
 }

void handlesort(){
  if(!sorthandle){
    return;}
  sorthandle = true;
  uint16_t r, g, b, c;

  // Werte auslesen
  tcs.getRawData(&r, &g, &b, &c);

  // Ausgabe im Monitor Debuggen
  Serial.print("R: "); Serial.print(r);
  Serial.print(" | G: "); Serial.print(g);
  Serial.print(" | B: "); Serial.print(b);
  Serial.print(" | Clear: "); Serial.println(c);

  /*if(c > 2500) {
    Serial.println("Weiß");
    Sortierung.setGoal(0,ot_sortierung + (-85));
    delay(3000);
    Sortierung.setGoal(0, ot_sortierung);
    delay(3000);
  } else if(c < 400) {
    Serial.println("Hintergrund");
  } else if(g > 420 && g < 610) {
    Serial.println("Grün");
    Sortierung.setGoal(0, ot_sortierung + 180);
    delay(3000);
    Sortierung.setGoal(0, ot_sortierung);
    delay(3000);
  } else if(g > 120 && g < 300) {
    Serial.println("Schwarz");
    Sortierung.setGoal(0, ot_sortierung + 180);
    delay(3000);
    Sortierung.setGoal(0, ot_sortierung + 280);
    delay(3000);
    Sortierung.setGoal(0, ot_sortierung);
    delay(3000);
  } else {
    Serial.println("Keine Ahnung");
  }*/
  delay(1000);
  
 }
 
 void handlegreifen(){
  if(!greifhandle){
    return;
  }
  if(tick <= 290){
   Schlitten.setGoal(0,ot + tick);
  Serial.println(tick);
  delay(200);
  tick= tick +10;
  }
 }

 

void handleZehnHz(){
   if (!zehnHzhandle) return;

  static unsigned long lastToggle = 0;
  static bool state = false;

  unsigned long now = millis();
  if (now - lastToggle >= 100) { // 10 Hz
    lastToggle = now;
    state = !state;

    if (state) {
  motorL.setSpeed(100);
      motorR.setSpeed(200);
    } else {
     motorL.setSpeed(-200);
      motorR.setSpeed(-100);
    }
  }
}

void handlezitter(){
  if(!zitterhandle) return;

 Sortierung.setPositionControlSpeed(100);
 Sortierung.setGoal(0, ot_sortierung);
 delay(500);
 Sortierung.setGoal(0, ot_sortierung - 15);
 delay(500);
 Sortierung.setGoal(0, ot_sortierung + 15);
 delay(1000);
 Sortierung.setGoal(0, ot_sortierung);
 Sortierung.setPositionControlSpeed(500);
 delay(500);
}

void LED(){
  Serial.println("LED RUN");
  digitalWrite(LED_PIN, HIGH); // LED ein
  delay(100);
  digitalWrite(LED_PIN, LOW);  // LED aus
  delay(100);
  
 }




