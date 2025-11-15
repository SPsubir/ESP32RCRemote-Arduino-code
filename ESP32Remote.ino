
#include <ESP32Servo.h>
#include <WiFi.h>
//4 channel
#define ch1 13
#define ch2 12
#define ch3 14
#define ch4a 26
#define ch4b 27
String serverInputString = "";         // a string to hold incoming data
boolean stringComplete = false;  // whether the string is complete

int ch1Value = 90;
int ch2Value = 0;
int ch3Value = 90;
int ch4Value = 90;

//#define SendKey 0  //Button to send data Flash BTN on NodeMCU

int port = 1999;  //Port number
WiFiServer server(port);

//Server connect to WiFi Network
const char *ssid = "ILD";  //Enter your wifi SSID
const char *password = "01234567";  //Enter your wifi Password
/*IPAddress local_IP(192, 168, 43, 184);
// Set your Gateway IP address
IPAddress gateway(192, 168, 43, 1);

IPAddress subnet(255, 255, 255, 0);
*/

//server Read

//initiallising seervo
Servo channel1;
Servo channel2;
Servo channel3;
Servo channel4a;
Servo channel4b;

void ServerRead(void) {
  WiFiClient client = server.available();
  bool x=conncet_server();
  if (client) {
    while(client.connected()){
      //Serial.println(".");
      bool x=conncet_server();
      //Serial.print("h");
      while (client.available() > 0) {
        bool x=conncet_server();
        //Serial.println("i");
        char inChar = (char)client.read();
        switch (inChar){
          case '@':
            stringComplete = true;
            break;
        }
        if (inChar == '\0') { // Look for newline character to mark end of string
          //Serial.println("working");
          break;
          }
        //Serial.print(".");
        serverInputString+=inChar;
         
      }
    }
    client.stop();
  }
}


void setup() 
{
  pinMode(2,OUTPUT);//STATUS OF WIFI
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  
  channel1.setPeriodHertz(50);      // Standard 50hz servo
  channel2.setPeriodHertz(50);      // Standard 50hz servo
  channel3.setPeriodHertz(50);      // Standard 50hz servo
  channel4a.setPeriodHertz(50);      // Standard 50hz servo
  channel4b.setPeriodHertz(50);      // Standard 50hz servo
  
  channel1.attach(ch1,500,2500);
  channel2.attach(ch2,1000,2000);
  channel3.attach(ch3,500,2500);
  channel4a.attach(ch4a,500,2500);
  channel4b.attach(ch4b,500,2500);
  
  Serial.begin(115200);
  //pinMode(SendKey,INPUT_PULLUP);  //Btn to send data
  Serial.println();
  
  channel1.write(ch1Value);
  channel2.write(ch2Value);
  channel3.write(ch3Value);
  channel4a.write(ch4Value);
  channel4b.write(ch4Value);
/*
  if (!WiFi.config(local_IP, gateway, subnet)) {
    Serial.println("STA Failed to configure");
  }*/
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password); //Connect to wifi
 
  // Wait for connection  
  Serial.println("Connecting to Wifi");
  while (WiFi.status() != WL_CONNECTED) {   
  //while(conncet_server()){
    delay(500);
    Serial.print("*");
    delay(500);
  }

  Serial.println("");
  Serial.print("Connected to ");
  Serial.println(ssid);

  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());  
  server.begin();
  Serial.print("Open Telnet and connect to IP:");
  Serial.print(WiFi.localIP());
  Serial.print(" on port ");
  Serial.println(port);
  
}

void loop() {
  //WiFiClient client = server.available();
  ServerRead();
  bool x=conncet_server();
  if (stringComplete) {
    // Process the string
    processString(serverInputString);
    // Clear the string for the next input
    serverInputString = "";
    stringComplete = false;
  }
  channel1.write(ch1Value);//moving servo
  channel2.write(ch2Value);
  channel3.write(ch3Value);
  channel4a.write(ch4Value);
  channel4b.write(ch4Value);
  //print the Wi-Fi status every 30 seconds
  
  //conncet_server();
}

void processString(String str) {
  str.trim(); // Remove leading/trailing whitespace, including newline
  //Serial.print("Received: ");
  //Serial.println(str);

  ch1Value = getValue(str, "ch1-", ':');
  ch2Value = getValue(str, "ch2-", '!');
  ch3Value = getValue(str, "ch3-", '*');
  ch4Value = getValue(str, "ch4-", '@'); //Null terminator since its the last channel
  ch2Value-=180;
    
  if(ch1Value<=0) ch1Value=0;
  if(ch1Value>=180) ch1Value=180;
  
  if(ch2Value<=0) ch2Value=0;
  if(ch2Value>=180) ch2Value=180;
  
  if(ch3Value<=0) ch3Value=0;
  if(ch3Value>=180) ch3Value=180;
  
  if(ch4Value<=0) ch4Value=0;
  if(ch4Value>=180) ch4Value=180;

  Serial.print("ch1: ");
  Serial.print(ch1Value);
  Serial.print(", ch2: ");
  Serial.print(ch2Value);
  Serial.print(", ch3: ");
  Serial.print(ch3Value);
  Serial.print(", ch4: ");
  Serial.print(ch4Value);
  Serial.println();
}

int getValue(String str, String prefix, char separator) {
  int prefixIndex = str.indexOf(prefix);
  if (prefixIndex == -1) {
    return -1; // Prefix not found
  }

  int valueStartIndex = prefixIndex + prefix.length();
  int valueEndIndex;
    if (separator == '\0') //check if it is the last channel
    {
        valueEndIndex = str.length();
    }
    else
    {
        valueEndIndex = str.indexOf(separator, valueStartIndex);
        if (valueEndIndex == -1)
        {
            return -1; // Separator not found
        }
    }


  String valueStr = str.substring(valueStartIndex, valueEndIndex);

  return valueStr.toInt();
}

bool conncet_server(){
  digitalWrite(2, LOW);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    //Serial.print("W ");
    delay(500);
  }
  switch (WiFi.status()){
    case 3:
      digitalWrite(2, HIGH);
      return false;
      break;
  }
  return true;
}
/********************************proto-1.04**********************/
