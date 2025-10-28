#include <SPI.h> 
#include<nRF24L01.h> 
#include<RF24.h> 
 
 
//enclosed is the code for multiplexer switching 
byte controlPinsLoneMux[] = {B00000000, //using switched digital pins to set the mux pins from 0-7 //enclosed is the code for multiplexer switching 
                             B10000000, //7.6.5.4.3.2.1.0 
                             B01000000, 
                             B11000000, 
                             B00100000, 
                             B10100000, 
                             B01100000, 
                             B11100000 
                            }; 
 
byte muxValuesA[] = {0, 0, 0, 0, 0, 0, 0, 0}; //holding  1-8 
byte muxValuesB[] = {0, 0, 0, 0, 0, 0, 0, 0}; //holding  9-17 
byte muxValuesC[] = {0, 0, 0, 0, 0, 0, 0, 0}; //holding  18-24 
byte muxValuesAM[] = {0, 0, 0, 0, 0, 0, 0, 0}; //holding 1-8
byte muxValuesBM[] = {0, 0, 0, 0, 0, 0, 0, 0}; //holding 9-17
int muxValuesCM[] = {0, 0, 0, 0, 0, 0, 0, 0}; //holding 18-24
int muxValues[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
int calValues[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}; 
byte calValuesA[] = {0,0,0,0,0,0,0,0};
byte calValuesB[] = {0,0,0,0,0,0,0,0};
byte calValuesC[] = {0,0,0,0,0,0,0,0};
byte calValuesAM[] = {0,0,0,0,0,0,0,0};
byte calValuesBM[] = {0,0,0,0,0,0,0,0};
byte calValuesCM[] = {0,0,0,0,0,0,0,0};

bool lowSensors = false;
float lTouch = 0;
unsigned long lTtime = 0;
unsigned long lTclock = 0;
bool reset = true;
 
int calibrate; 
int buttonPin = 14; 
bool printing; 
int lightSetting; 
int totalmuxA; 
byte muxValuesZA[] = {0, 0, 0, 0, 0, 0, 0, 0}; //holding  1-8 
byte muxValuesZB[] = {0, 0, 0, 0, 0, 0, 0, 0}; //holding  9-17 
byte muxValuesZC[] = {0, 0, 0, 0, 0, 0, 0, 0}; //holding  18-24 

int totalmuxB; 
int totalmuxC; 
int avgMuxA; 
int avgMuxB; 
int avgMuxC; 
int calibrated; 
int DarkAvg; 
int eight; 
bool expiredCal; 
bool firstWrng; 
bool autocalibration = false; 
int DarkTotal; 
int avgD; 
bool push; 
long OutputInterval = 1500; 
unsigned long rStart = 0;
long rIntrvl = 60000;
unsigned long BaseTime; 
unsigned long CurrentTime; 
unsigned long PreviousTime; 
unsigned long expired; 
bool expire = false; 
bool printrecal; 
bool aligned; 
bool pushed; 
double IRsetting; 
bool calibrationStored = false;
unsigned long lastwrng; 
unsigned long powerOnTime = 0;
long selfAdjTime = 500;
bool selfCal = false;

int Low = 0;
int Low1 = 0;
int Low2 = 0;
int Low3 = 0;
int Low4 = 0;
int lTrend = 0;
float lastX = 0;
float lastY = 0;

int highTouch1 = 0;
int highTouch2 = 0;
int highTouch3 = 0;
int lowTouch1 = 0;
int lowTouch2 = 0;
int lowTouch3 = 0;
int lastDiff = 0;
int currentDiff = 0;

bool tapped = false;  
unsigned long tappedTime = NULL;  
bool fingerDown = false;  
unsigned long calStart; 
unsigned long wrngStrt; 
unsigned int wrngIntrvl = /*900000*/ 30000; 
unsigned int expireIntrvl =  /*7200000*/ 60000; 
unsigned long expireStrt; 
unsigned long expireLst; 
bool adjusted = false;

bool n = false;
bool t = false;
bool c = false;
bool d = false;
bool r = false;

bool cPrinted = true;
bool dPrinted = true;
bool wrote = false;
bool moduleCalStored = false;
bool moddedTouch = false;
 
unsigned long StartTime; 
 
  
  

/* 
unsigned long twentytwo = 0; 
unsigned long twentythree = 0; 
unsigned long twentyfour = 0; 
unsigned long twentyfive = 0; 
unsigned long twentyone = 0; 
unsigned long twenty = 0; 
unsigned long nineteen = 0; 
unsigned long eighteen = 0; 
unsigned long seventeen = 0; 
*/ 
const int calTime = 2000; 
unsigned long currentCal; 
 
RF24 radio(8,9); 
 
const uint64_t wAddress[] = {0xD31373D0A1LL}; 
const uint64_t rAddress[] = {0xD31373D0E5LL};
 
//const byte rxAddr[6] = "TRAN1"; 

int prevAnalog  = 0;
int analogSame = 0;
bool secMod = false;
int sensorNumb = 24;
 
void setup() { 
  StartTime = micros(); 
  Serial.begin(9600); 
  radio.begin(); 
  radio.setPALevel (RF24_PA_LOW);
  radio.setRetries(10,8); 
  radio.openWritingPipe(wAddress[0]); 
  radio.openReadingPipe(1, rAddress[0]);
  //radio.stopListening(); 
  DDRD = B11100000; //setting digital pins 7-5 to OUTPUTS
  BaseTime = millis(); 
  //pinMode(14, INPUT); 
  //pinMode(6, OUTPUT); 
  //pinMode(5, OUTPUT); 
  //pinMode(4, OUTPUT); 
  pinMode(10, OUTPUT); 
  pinMode(15, OUTPUT); //receivers
  digitalWrite(15, HIGH);
  pinMode(14, OUTPUT);
  digitalWrite(14, HIGH);
} 
 
void setPinMux(int outputMuxPin) { 
  PORTD = controlPinsLoneMux[outputMuxPin];       //setting sewdxa{;;e'f}digital 4-6 to follow the truth table instructions 
 
} 

 void muxVals() {
 
  Serial.println();
  Serial.println(F("Values for multiplexer:"));
  Serial.println(F("==========================="));
  for (int a = 0; a < sensorNumb; a++) {
    Serial.print(a);
    Serial.print(F(" = "));
    Serial.println(muxValues[a]);
  }
  Serial.println(F("==========================="));
}
 
void muxVals1() { 

  Serial.println(); 
  Serial.println(F("Values for multiplexer:")); 
  Serial.println(F("===========================")); 
  for (int a = 0; a < 8; a++) { 
    Serial.print(a); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesA[a]); 
  } 
  Serial.println(F("===========================")); 
} 
 
void muxVals2() { 

  for (int b1 = 0; b1 < 8; b1++) { 
  for (int b = 8; b < 17; b++) { 
  if (b == 8 && b1 == 0){ 
    Serial.print(b); 
    Serial.print(F(" = "));  
    Serial.println(muxValuesB[b1]); 
  } 
  if (b == 9 && b1 == 1){ 
    Serial.print(b); 
    Serial.print(F(" = "));  
    Serial.println(muxValuesB[b1]); 
  } 
  if (b == 10 && b1 == 2){ 
    Serial.print(b); 
    Serial.print(F(" = "));  
    Serial.println(muxValuesB[b1]); 
  } 
  if (b == 11 && b1 == 3){ 
    Serial.print(b); 
    Serial.print(F(" = "));  
    Serial.println(muxValuesB[b1]); 
  } 
  if (b == 12 && b1 == 4){ 
    Serial.print(b); 
    Serial.print(F(" = "));  
    Serial.println(muxValuesB[b1]); 
  } 
  if (b == 13 && b1 == 5){ 
    Serial.print(b); 
    Serial.print(F(" = "));  
    Serial.println(muxValuesB[b1]); 
  } 
  if (b == 14 && b1 == 6){ 
    Serial.print(b); 
    Serial.print(F(" = "));  
    Serial.println(muxValuesB[b1]); 
  } 
  if (b == 15 && b1 == 7){ 
    Serial.print(b); 
    Serial.print(F(" = "));  
    Serial.println(muxValuesB[b1]); 
  } 
  } 
  }  
     
   
  Serial.println(F("===========================")); 
} 
 
void muxVals3() { 

  for (int c1 = 0; c1 < 8; c1++) { 
  for (int c = 16; c < 24; c++) { 
  if (c == 16 && c1 == 0){ 
    Serial.print(c); 
    Serial.print(F(" = "));  
    Serial.println(muxValuesC[c1]); 
  } 
  if (c == 17 && c1 == 1){ 
    Serial.print(c); 
    Serial.print(F(" = "));  
    Serial.println(muxValuesC[c1]); 
  } 
  if (c == 18 && c1 == 2){ 
    Serial.print(c); 
    Serial.print(F(" = "));  
    Serial.println(muxValuesC[c1]); 
  } 
  if (c == 19 && c1 == 3){ 
    Serial.print(c); 
    Serial.print(F(" = "));  
    Serial.println(muxValuesC[c1]); 
  } 
  if (c == 20 && c1 == 4){ 
    Serial.print(c); 
    Serial.print(F(" = "));  
    Serial.println(muxValuesC[c1]); 
  } 
  if (c == 21 && c1 == 5){ 
    Serial.print(c); 
    Serial.print(F(" = "));  
    Serial.println(muxValuesC[c1]); 
  } 
  if (c == 22 && c1 == 6){ 
    Serial.print(c); 
    Serial.print(F(" = "));  
    Serial.println(muxValuesC[c1]); 
  } 
  if (c == 23 && c1 == 7){ 
    Serial.print(c); 
    Serial.print(F(" = "));  
    Serial.println(muxValuesC[c1]); 
  } 
  } 
  }  
     
   
  Serial.println(F("===========================")); 
} 

void calVals1() { 
  Serial.println(); 
  Serial.println(F("Calibrated Values:")); 
  Serial.println(F("===========================")); 
  for (int a = 0; a < 8; a++) { 
    Serial.print(a); 
    Serial.print(F(" = ")); 
    Serial.println(calValuesA[a]); 
  } 
  Serial.println(F("===========================")); 
} 
 
void calVals2() { 
  int b;
  int b1;
  for (int b1 = 0; b1 < 8; b1++) { 
  for (int b = 8; b < 17; b++) { 
  if (b == 8 && b1 == 0){ 
    Serial.print(b); 
    Serial.print(F(" = "));  
    Serial.println(calValuesB[b1]); 
  } 
  if (b == 9 && b1 == 1){ 
    Serial.print(b); 
    Serial.print(F(" = "));  
    Serial.println(calValuesB[b1]); 
  } 
  if (b == 10 && b1 == 2){ 
    Serial.print(b); 
    Serial.print(F(" = "));  
    Serial.println(calValuesB[b1]); 
  } 
  if (b == 11 && b1 == 3){ 
    Serial.print(b); 
    Serial.print(F(" = "));  
    Serial.println(calValuesB[b1]); 
  } 
  if (b == 12 && b1 == 4){ 
    Serial.print(b); 
    Serial.print(F(" = "));  
    Serial.println(calValuesB[b1]); 
  } 
  if (b == 13 && b1 == 5){ 
    Serial.print(b); 
    Serial.print(F(" = "));  
    Serial.println(calValuesB[b1]); 
  } 
  if (b == 14 && b1 == 6){ 
    Serial.print(b); 
    Serial.print(F(" = "));  
    Serial.println(calValuesB[b1]); 
  } 
  if (b == 15 && b1 == 7){ 
    Serial.print(b); 
    Serial.print(F(" = "));  
    Serial.println(calValuesB[b1]); 
  } 
  } 
  }  
     
   
  Serial.println(F("===========================")); 
} 
 
void calVals3() { 
  
  for (int c1 = 0; c1 < 8; c1++) { 
  for (int c = 16; c < 24; c++) { 
  if (c == 16 && c1 == 0){ 
    Serial.print(c); 
    Serial.print(F(" = "));  
    Serial.println(calValuesC[c1]); 
  } 
  if (c == 17 && c1 == 1){ 
    Serial.print(c); 
    Serial.print(F(" = "));  
    Serial.println(calValuesC[c1]); 
  } 
  if (c == 18 && c1 == 2){ 
    Serial.print(c); 
    Serial.print(F(" = "));  
    Serial.println(calValuesC[c1]); 
  } 
  if (c == 19 && c1 == 3){ 
    Serial.print(c); 
    Serial.print(F(" = "));  
    Serial.println(calValuesC[c1]); 
  } 
  if (c == 20 && c1 == 4){ 
    Serial.print(c); 
    Serial.print(F(" = "));  
    Serial.println(calValuesC[c1]); 
  } 
  if (c == 21 && c1 == 5){ 
    Serial.print(c); 
    Serial.print(F(" = "));  
    Serial.println(calValuesC[c1]); 
  } 
  if (c == 22 && c1 == 6){ 
    Serial.print(c); 
    Serial.print(F(" = "));  
    Serial.println(calValuesC[c1]); 
  } 
  if (c == 23 && c1 == 7){ 
    Serial.print(c); 
    Serial.print(F(" = "));  
    Serial.println(calValuesC[c1]); 
  } 
  } 
  }  
     
   
  Serial.println(F("===========================")); 
} 

void calMuxDiffA() { 
  Serial.println(); 
  Serial.println(F("Current Difference Between Calibrated Values and Current Values:")); 
  Serial.println(F("===========================")); 
 for (int a = 0; a < 8; a++){ 
    Serial.print(a); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesA[a] - calValuesA[a]); 
 }
  Serial.println(F("===========================")); 
}

void calMuxDiffB(){

 for (int a = 0; a < 8; a++){
  for (int b = 8; b <16; b++){ 
  if ( a == 0 && b == 8){
    Serial.print(b); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesB[a] - calValuesB[a]);
  } 
  if ( a == 1 && b == 9){
    Serial.print(b); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesB[a] - calValuesB[a]);
  } 
  if ( a == 2 && b == 10){
    Serial.print(b); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesB[a] - calValuesB[a]);
  } 
  if ( a == 3 && b == 11){
    Serial.print(b); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesB[a] - calValuesB[a]);
  } 
  if ( a == 4 && b == 12){
    Serial.print(b); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesB[a] - calValuesB[a]);
  } 
  if ( a == 5 && b == 13){
    Serial.print(b); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesB[a] - calValuesB[a]);
  } 
  if ( a == 6 && b == 14){
    Serial.print(b); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesB[a] - calValuesB[a]);
  } 
  if ( a == 7 && b == 15){
    Serial.print(b); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesB[a] - calValuesB[a]);
  } 
 }
 }
  Serial.println("===========================");
  
}

void calMuxDiffC(){

 for (int a = 0; a < 8; a++){ 
  for (int b = 16; b < 24; b++){
   if ( a == 0 && b == 16){
    Serial.print(b); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesC[a] - calValuesC[a]); 
   }
   if ( a == 1 && b == 17){
    Serial.print(b); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesC[a] - calValuesC[a]); 
   }
   if ( a == 2 && b == 18){
    Serial.print(b); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesC[a] - calValuesC[a]); 
   }
   if ( a == 3 && b == 19){
    Serial.print(b); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesC[a] - calValuesC[a]); 
   }
   if ( a == 4 && b == 20){
    Serial.print(b); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesC[a] - calValuesC[a]); 
   }
   if ( a == 5 && b == 21){
    Serial.print(b); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesC[a] - calValuesC[a]); 
   }
   if ( a == 6 && b == 22){
    Serial.print(b); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesC[a] - calValuesC[a]); 
   }
   if ( a == 7 && b == 23){
    Serial.print(b); 
    Serial.print(F(" = ")); 
    Serial.println(muxValuesC[a] - calValuesC[a]); 
   }
 }
 }
  Serial.println("==========================="); 
}
 
void PrintMuxA() { 
  Serial.print(F("The total for mux A is: ")); 
  Serial.print(totalmuxA); 
  Serial.println(); 
  Serial.print(F("Calibration is: ")); 
  if (pushed == true){ 
    Serial.print(F("Active")); 
  } 
  else{ Serial.print(F("Inactive")); 
  } 
  Serial.println(); 
  Serial.print(F("The average value for mux A is: ")); 
  Serial.print(avgMuxA); 
  Serial.println(); 
} 
 
 
 
void PrintMuxB() { 
  Serial.print(F("The total for mux B is: ")); 
  Serial.print(totalmuxB); 
  Serial.println(); 
  Serial.print(F("The average value for mux B is: ")); 
  Serial.print(avgMuxB); 
  Serial.println(); 
} 
 
 
 
void PrintMuxC() { 
  Serial.print(F("The total for mux C is: ")); 
  Serial.print(totalmuxC); 
  Serial.println(); 
  Serial.print(F("The average value for mux C is: ")); 
  Serial.print(avgMuxC); 
  Serial.println(); 
} 
 
void PrintSystemVariables() { 
  Serial.print(F("The light setting is at: ")); 
  Serial.print(IRsetting); 
  Serial.println(); 
  Serial.print(F("The system is: ")); 
if(aligned == true){ 
  Serial.print(F("Aligned")); 
} 
else if(aligned != true){ 
  Serial.print(F("Not aligned")); 
} 
  Serial.println(); 
  Serial.print(F("The average Dark time is: ")); 
  Serial.print(avgD); 
  Serial.println(); 
  Serial.print(F("The time is: ")); 
  Serial.print(CurrentTime); 
   
  Serial.println(); 
  Serial.print(F("The calibration expired at: ")); 
  Serial.print(expired); 
 
  Serial.println(); 
  Serial.print(F("The last warning was put out at: ")); 
  Serial.print(lastwrng); 
   
} 

 
void timeloop(){ 
currentCal = millis(); 
 
} 

void Update(bool m){
  if(m == true){
    radio.stopListening();
float xModules[] = {24, 7}; 
if(radio.write(xModules, sizeof(xModules))){
Serial.println("Updated X modules");
}
moduleCalStored = true;
radio.startListening();
m = false;
  }
}

bool calArray (){
unsigned long prodCalA;
unsigned long prodCalB;
unsigned long prodCalC;
Low = 0;
Low1 = 0;
Low2 = 0;
Low3 = 0;
Low4 = 0;

int a;
int b;
int c;
int threes = 0;
int twoos = 0;
int ones = 0;
int zeroes = 0;
bool low = true;

bool paired = false;

 /*Assign Calibration Values A*/

 calValuesA[0] = muxValuesA[0];
 calValuesA[1] = muxValuesA[1];
 calValuesA[2] = muxValuesA[2];
 calValuesA[3] = muxValuesA[3];
 calValuesA[4] = muxValuesA[4];
 calValuesA[5] = muxValuesA[5];
 calValuesA[6] = muxValuesA[6];
 calValuesA[7] = muxValuesA[7];

 /*Assign Calibration Values B*/
 calValuesB[0] = muxValuesB[0];
 calValuesB[1] = muxValuesB[1];
 calValuesB[2] = muxValuesB[2];
 calValuesB[3] = muxValuesB[3];
 calValuesB[4] = muxValuesB[4];
 calValuesB[5] = muxValuesB[5];
 calValuesB[6] = muxValuesB[6];
 calValuesB[7] = muxValuesB[7];

 /*Assign Calibration Values C*/
 calValuesC[0] = muxValuesC[0];
 calValuesC[1] = muxValuesC[1];
 calValuesC[2] = muxValuesC[2];
 calValuesC[3] = muxValuesC[3];
 calValuesC[4] = muxValuesC[4];
 calValuesC[5] = muxValuesC[5];
 calValuesC[6] = muxValuesC[6];
 calValuesC[7] = muxValuesC[7];

   calValues[0] = calValuesA[0];
   calValues[1] = calValuesA[1];
   calValues[2] = calValuesA[2];
   calValues[3] = calValuesA[3];
   calValues[4] = calValuesA[4];
   calValues[5] = calValuesA[5];
   calValues[6] = calValuesA[6];
   calValues[7] = calValuesA[7];
   calValues[8] = calValuesB[0];
   calValues[9] = calValuesB[1];
   calValues[10] = calValuesB[2];
   calValues[11] = calValuesB[3];
   calValues[12] = calValuesB[4];
   calValues[13] = calValuesB[5];
   calValues[14] = calValuesB[6];
   calValues[15] = calValuesB[7];
   calValues[16] = calValuesC[0];
   calValues[17] = calValuesC[1];
   calValues[18] = calValuesC[2];
   calValues[19] = calValuesC[3];
   calValues[20] = calValuesC[4];
   calValues[21] = calValuesC[5];
   calValues[22] = calValuesC[6];
   calValues[23] = calValuesC[7];

if(secMod == true){
  /*Assign Calibration Values A*/

calValuesAM[0] = muxValuesAM[0];
calValuesAM[1] = muxValuesAM[1];
calValuesAM[2] = muxValuesAM[2];
calValuesAM[3] = muxValuesAM[3];
calValuesAM[4] = muxValuesAM[4];
calValuesAM[5] = muxValuesAM[5];
calValuesAM[6] = muxValuesAM[6];
calValuesAM[7] = muxValuesAM[7];

/*Assign Calibration Values B*/
calValuesBM[0] = muxValuesBM[0];
calValuesBM[1] = muxValuesBM[1];
calValuesBM[2] = muxValuesBM[2];
calValuesBM[3] = muxValuesBM[3];
calValuesBM[4] = muxValuesBM[4];
calValuesBM[5] = muxValuesBM[5];
calValuesBM[6] = muxValuesBM[6];
calValuesBM[7] = muxValuesBM[7];

/*Assign Calibration Values C*/
calValuesCM[0] = muxValuesCM[0];
calValuesCM[1] = muxValuesCM[1];
calValuesCM[2] = muxValuesCM[2];
calValuesCM[3] = muxValuesCM[3];
calValuesCM[4] = muxValuesCM[4];
calValuesCM[5] = muxValuesCM[5];
calValuesCM[6] = muxValuesCM[6];
calValuesCM[7] = muxValuesCM[7];

calValues[24] = calValuesAM[0];
calValues[25] = calValuesAM[1];
calValues[26] = calValuesAM[2];
calValues[27] = calValuesAM[3];
calValues[28] = calValuesAM[4];
calValues[29] = calValuesAM[5];
calValues[30] = calValuesAM[6];
calValues[31] = calValuesAM[7];
calValues[32] = calValuesBM[0];
calValues[33] = calValuesBM[1];
calValues[34] = calValuesBM[2];
calValues[35] = calValuesBM[3];
calValues[36] = calValuesBM[4];
calValues[37] = calValuesBM[5];
calValues[38] = calValuesBM[6];
calValues[39] = calValuesBM[7];
calValues[40] = calValuesCM[0];
calValues[41] = calValuesCM[1];
calValues[42] = calValuesCM[2];
calValues[43] = calValuesCM[3];
calValues[44] = calValuesCM[4];
calValues[45] = calValuesCM[5];
calValues[46] = calValuesCM[6];
calValues[47] = calValuesCM[7];

if(moduleCalStored == false){
  radio.stopListening();
float xModules[] = {24, 7}; 
if(radio.write(xModules, sizeof(xModules))){
Serial.println("Updated X modules");
}
moduleCalStored = true;
radio.startListening();
}
}

for (int a:calValuesA){
  if (a == 0) ++zeroes;
  if (a == 1) ++ones;
  if (a == 2) ++twoos;
  if (a == 3) ++threes;
}

for (int b:calValuesB){
  if (b == 0) ++zeroes;
  if (b == 1) ++ones;
  if (b == 2) ++twoos;
  if (b == 3) ++threes;
}

for (int c:calValuesC){
  if (c == 0) ++zeroes;
  if (c == 1) ++ones;
  if (c == 2) ++twoos;
  if (c == 3) ++threes;
}

  //if (zeroes /*+ ones + twoos + threes*/ == 0){
  calibrationStored = true;
  paired = true;   
  low = false;  
Serial.println();
Serial.print(F("Calibration Successful! "));
  //}
  //else {
    //calibrationStored = false;
    //low = true;
    //paired = false;

//Serial.println();
//Serial.print(F("Calibration Failed!"));
//for(int a = 0; a < 8; a++){
  //if(nonCalibrated[a] == true){
    //Serial.println();
    //Serial.print("This point couldn't be calibrated: ");
    //Serial.print(a);
  //}
//}
Serial.println();
Serial.print(F("There are this many zeroes: "));
Serial.print(zeroes);

Serial.println();
Serial.print(F("There are this many ones: "));
Serial.print(ones);
    
Serial.println();
Serial.print(F("There are this many twoos: "));
Serial.print(twoos);

/*Serial.println();
Serial.print(F("There are this many threes: "));
Serial.print(threes);
*/
//}
return paired; 
}
void loop() {
   
/*
if(CurrentTime >= powerOnTime + 20000 && selfCal == false){
  autocalibration = true;
  powerOnTime = millis();
}

if(powerOnTime != 0 && CurrentTime - selfAdjTime >= powerOnTime && selfCal == false){
  r = true;
  selfCal = true;
}*/

 lTclock = millis(); 
char input = 'O';
bool written = true;
int ones = 0;
int twoos = 0;
int threes = 0;
int fours = 0;
int fives = 0;
int sixes = 0;
int sevens = 0;

double X25 = 0;   
double X26 = 0;   
double X27 = 0;  
double X28 = 0;  
double X29 = 0;   
double X30 = 0;  
double X31 = 0;  
double X32 = 0;   
double X33 = 0;  
double X34 = 0;  
double X35 = 0;   
double X36 = 0;  
double X37 = 0;  
double X38 = 0;  
double X39 = 0;  
double X40 = 0;  
double X41 = 0;   
double X42 = 0;  
double X43 = 0;   
double X44 = 0;  
double X45 = 0;   
double X46 = 0;  
double X47 = 0;   
double X48 = 0;  

bool Xhalf25 = false;
bool Xhalf26 = false;
bool Xhalf27 = false;
bool Xhalf28 = false;
bool Xhalf29 = false;
bool Xhalf30 = false;
bool Xhalf31 = false;
bool Xhalf32 = false;
bool Xhalf33 = false;
bool Xhalf34 = false;
bool Xhalf35 = false;
bool Xhalf36 = false;
bool Xhalf37 = false;
bool Xhalf38 = false;
bool Xhalf39 = false;
bool Xhalf40 = false;
bool Xhalf41 = false;
bool Xhalf42 = false;
bool Xhalf43 = false;
bool Xhalf44 = false;
bool Xhalf45 = false;
bool Xhalf46 = false;
bool Xhalf47 = false;
bool Xhalf48 = false;
float touchedValues[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
  
bool Touch = false;
bool lowSensors = false;
//char sending = totalmuxB;
bool sent = false;
const char text [] = "Hello World!"; 
byte message = 1; 
float sending[] = {0,0};
 
//if(!radio.write(&message, 1/*sizeof(text)*/));{ 
 // Serial.println(); 
  //Serial.print(F("Failed to send!")); 
//} 
//if(radio.write(&sending, 1/*sizeof(text)*/));{  
  //Serial.println(); 
  //Serial.print(F("Success sending byte!")); 
  //sent = true;
//} 


 
CurrentTime = millis(); 
//calibrate = digitalRead(buttonPin); 


radio.startListening();
if(radio.available()){
 float command[] = {0,0};
  radio.read(command, sizeof(command));
  if(command[1] == 1){
    autocalibration = true;
    n = false;
    r = true;
  }
  if(command[1] == 2){
    n = false;
    r = true;
  }
  if(command[1] == 3){
    n = true;
  }
  if(command[1] == 5){
    bool m = true;
    Update(m);
  }
}
//radio.stopListening();
     
if (/*calibrate == HIGH ||*/ autocalibration == true){ 
expire = false; 
autocalibration = false; 
calStart = millis(); 
expireStrt = millis(); 
push = true; 
pushed = true; 
firstWrng = false; 
//digitalWrite(15, LOW); //receivers
calibrated = 2;
calArray(); 
/*if (!calArray){
  aligned = true;
  Serial.println();
  Serial.print(F("Sensors are not aligned!"));
}

else {
  Serial.println();
  Serial.print(F("Sensors are aligned!"));
}
*/
//BaseTime = millis(); 
 
} 
   
if(calibrate == HIGH){ // added for the recal printing glitch 
 printrecal = false;   
  } 
 
/*if (pushed == true){ 
  timeloop(); 
} 
 
if (currentCal <= calStart + calTime && calibrate != HIGH ){ 
    pushed = false; 
} 
*/ 
 while (pushed == true){ 
  IRsetting = (totalmuxA + totalmuxB + totalmuxC)/24; 
  currentCal = millis(); 
  //digitalWrite(10, HIGH); 
  BaseTime = millis(); 
  //if (printing == false){ 
Serial.flush(); 
Serial.println();   
if (printrecal == false){ 
Serial.print(F("Calibrating..."));  
} 
else { 
  Serial.print(F("Auto-recalibrating...")); 
} 
if (currentCal <= calStart + calTime /*&& calibrate != HIGH*/ ){   
    //digitalWrite(15, HIGH);  
    pushed = false; 
    //digitalWrite(10, LOW); 
    //break;  
      
  } 
 //} 
} 
   
 
if (CurrentTime - expireStrt >= 7200000 /*30000*/ && CurrentTime - expireStrt >= expireIntrvl && firstWrng != true && expireStrt > 500){  
//digitalWrite(10, LOW); 
Serial.println(); 
Serial.print(F("It has been 2 hours since the last calibration, you should consider recalibrating.")); 
expireStrt = millis(); 
expired = millis(); 
expire = true; 
firstWrng = true; 
wrngStrt = millis(); 
calibrated = 1; 
} 
 
if (firstWrng == true && CurrentTime - wrngIntrvl >= wrngStrt ){ 
Serial.println(); 
Serial.print(F("Recalibration recommended!")); 
wrngStrt = millis(); 
lastwrng = millis(); 
 
    } 
 
 if (expire == true && CurrentTime - 1860000 /*63000*/ >= expired && expired > 1) /* && fingerdown == false*/{ // expired > 1 added for gltch 
  //autocalibration = true; 
  printrecal = true; 
 }  
 
if (expire == true && CurrentTime - 7200000 >= expired){ 
  calibrated = 0; 
} 
int a;
  for (int a = 0; a < 8; a++) { 
 
 
    setPinMux(a); 
    muxValuesA[a] = analogRead(5); 
    muxValuesB[a] = analogRead(6); 
    muxValuesC[a] = analogRead(7); 

if(secMod == true){
muxValuesAM[a] = analogRead(2);
muxValuesBM[a] = analogRead(3);
muxValuesCM[a] = analogRead(4);
}

if(a == 7){
if (secMod == false){
  if(analogSame < 5){
    if(prevAnalog == 0){
      prevAnalog = analogRead(2);  
    }
    else{
      int currentAnalog = analogRead(2);
      if(currentAnalog <= prevAnalog + 5 && currentAnalog >= prevAnalog - 5){
        analogSame = analogSame + 1;
      }
    }
  }
  else{
    secMod = true;
  }
}
}
   muxValues[0] = muxValuesA[0];
   muxValues[1] = muxValuesA[1];
   muxValues[2] = muxValuesA[2];
   muxValues[3] = muxValuesA[3];
   muxValues[4] = muxValuesA[4];
   muxValues[5] = muxValuesA[5];
   muxValues[6] = muxValuesA[6];
   muxValues[7] = muxValuesA[7];
   muxValues[8] = muxValuesB[0];
   muxValues[9] = muxValuesB[1];
   muxValues[10] = muxValuesB[2];
   muxValues[11] = muxValuesB[3];
   muxValues[12] = muxValuesB[4];
   muxValues[13] = muxValuesB[5];
   muxValues[14] = muxValuesB[6];
   muxValues[15] = muxValuesB[7];
   muxValues[16] = muxValuesC[0];
   muxValues[17] = muxValuesC[1];
   muxValues[18] = muxValuesC[2];
   muxValues[19] = muxValuesC[3];
   muxValues[20] = muxValuesC[4];
   muxValues[21] = muxValuesC[5];
   muxValues[22] = muxValuesC[6];
   muxValues[23] = muxValuesC[7];

   if (secMod == true){
muxValues[24] = muxValuesAM[0];
muxValues[25] = muxValuesAM[1];
muxValues[26] = muxValuesAM[2];
muxValues[27] = muxValuesAM[3];
muxValues[28] = muxValuesAM[4];
muxValues[29] = muxValuesAM[5];
muxValues[30] = muxValuesAM[6];
muxValues[31] = muxValuesAM[7];
muxValues[32] = muxValuesBM[0];
muxValues[33] = muxValuesBM[1];
muxValues[34] = muxValuesBM[2];
muxValues[35] = muxValuesBM[3];
muxValues[36] = muxValuesBM[4];
muxValues[37] = muxValuesBM[5];
muxValues[38] = muxValuesBM[6];
muxValues[39] = muxValuesBM[7];
muxValues[40] = muxValuesCM[0];
muxValues[41] = muxValuesCM[1];
muxValues[42] = muxValuesCM[2];
muxValues[43] = muxValuesCM[3];
muxValues[44] = muxValuesCM[4];
muxValues[45] = muxValuesCM[5];
muxValues[46] = muxValuesCM[6];
muxValues[47] = muxValuesCM[7];
   }
   
  }

if(secMod == true && moduleCalStored == false && muxValues[47] > 0){
  //calArray();
  sensorNumb = 48;
}
 
totalmuxA = (muxValuesA[0] + muxValuesA[1] + muxValuesA[2] +  
muxValuesA[3] + muxValuesA[4] + muxValuesA[5] + muxValuesA[6]  
+ muxValuesA[7]); 
 
avgMuxA = totalmuxA/8; 
 
totalmuxB = (muxValuesB[0] + muxValuesB[1] + muxValuesB[2] +  
muxValuesB[3] + muxValuesB[4] + muxValuesB[5] + muxValuesB[6]  
+ muxValuesB[7]); 
 
avgMuxB = totalmuxB/8; 
 
totalmuxC = (muxValuesC[0] + muxValuesC[1] + muxValuesC[2] +  
muxValuesC[3] + muxValuesC[4] + muxValuesC[5] + muxValuesC[6]  
+ muxValuesC[7]); 
 
avgMuxC = totalmuxC/8; 
 
   
int touched1[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
int touched[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
int touched4[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
int touched5[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
int touched6[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
int touched3[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
int fourTouches = 0;
int threeTouches = 0;
int fiveTouches = 0;
int twoTouches = 0;
int oneTouches = 0;
int fourTouch = 0;
int threeTouch = 0;
int fiveTouch = 0;
int twoTouch = 0;
int oneTouch = 0;
float touchedValuesY[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
float rTouchedValuesY[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
bool noPrint = false;
int group[] = {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1};
float adjustedGroup[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
float adjustedDiff[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
float adjustedCalibrated[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
float groupCoef[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
int low[] = {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1};
int bLow[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
int highestVariance = 0;
int highestPoint = 0;
int calibratedHighestPoint = 0;
bool done = false;
int touch = -1;
int down = 0;
int currentHighestGroup = -1;
float percentTouch[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
int lowCons[] = {0,0,0};
int highCons[] = {0,0,0};
int replaced[] = {0,0,0,0};
int calculatedReplace = 0;
bool addHalf = false;
bool subHalf = false;
int secondTouch = -1;
 
if (calibrationStored == true){ 

   for (int a = 0; a <sensorNumb; a++){
    
 if (muxValues[a] <= calValues[a] - 2){
n = false;
down++;  
  if (low[0] != -1 && low[1] != -1 && low[2] != -1 && low[3] != -1 && low[4] != -1 && low[5] != -1 && low[6] != -1 && low[7] != -1 && low[8] != -1 && low[9] == -1){

low[9] = a;

group[a] = muxValues[a];

//Serial.println();
//Serial.print("stored 10: ");
//Serial.print(low[9]);

}

if (low[0] != -1 && low[1] != -1 && low[2] != -1 && low[3] != -1 && low[4] != -1 && low[5] != -1 && low[6] != -1 && low[7] != -1 && low[8] == -1 && low[9] == -1){

low[8] = a;

group[a] = muxValues[a];

//Serial.println();
//Serial.print("stored 9: ");
//Serial.print(low[8]);

}

if (low[0] != -1 && low[1] != -1 && low[2] != -1 && low[3] != -1 && low[4] != -1 && low[5] != -1 && low[6] != -1 && low[7] == -1 && low[8] == -1 && low[9] == -1){

low[7] = a;

group[a] = muxValues[a];

//Serial.println();
//Serial.print("stored 8: ");
//Serial.print(low[7]);

}

if (low[0] != -1 && low[1] != -1 && low[2] != -1 && low[3] != -1 && low[4] != -1 && low[5] != -1 && low[6] == -1 && low[7] == -1 && low[8] == -1 && low[9] == -1){

low[6] = a;

group[a] = muxValues[a];

//Serial.println();
//Serial.print("stored 7: ");
//Serial.print(low[6]);

}

if (low[0] != -1 && low[1] != -1 && low[2] != -1 && low[3] != -1 && low[4] != -1 && low[5] == -1 && low[6] == -1 && low[7] == -1 && low[8] == -1 && low[9] == -1){

low[5] = a;

group[a] = muxValues[a];

//Serial.println();
//Serial.print("stored 6: ");
//Serial.print(low[5]);

}

  if (low[0] != -1 && low[1] != -1 && low[2] != -1 && low[3] != -1 && low[4] == -1 && low[5] == -1 && low[6] == -1 && low[7] == -1 && low[8] == -1 && low[9] == -1){
    low[4] = a;
    group[a] = muxValues[a];
  //Serial.println();
  //Serial.print("stored 5: ");
  //Serial.print(low[4]);
  }
  if (low[0] != -1 && low[1] != -1 && low[2] != -1 && low[3] == -1 && low[4] == -1 && low[5] == -1 && low[6] == -1 && low[7] == -1 && low[8] == -1 && low[9] == -1){
    low[3] = a;
    group[a] = muxValues[a];
  //Serial.println();
  //Serial.print("stored 4: ");
  //Serial.print(low[3]);
  }
  if (low[0] != -1 && low[1] != -1 && low[2] == -1 && low[3] == -1 && low[4] == -1 && low[5] == -1 && low[6] == -1 && low[7] == -1 && low[8] == -1 && low[9] == -1){
    low[2] = a;
    group[a] = muxValues[a];
  //Serial.println();
  //Serial.print("stored 3: ");
  //Serial.print(low[2]);
  }
  if (low[0] != -1 && low[1] == -1 && low[2] == -1 && low[3] == -1 && low[4] == -1 && low[5] == -1 && low[6] == -1 && low[7] == -1 && low[8] == -1 && low[9] == -1){
    low[1] = a;
    group[a] = muxValues[a];
  //Serial.println();
  //Serial.print("stored 2: ");
  //Serial.print(low[1]);
  }
  if (low[0] == -1 && low[1] == -1 && low[2] == -1 && low[3] == -1 && low[4] == -1 && low[5] == -1 && low[6] == -1 && low[7] == -1 && low[8] == -1 && low[9] == -1){
    low[0] = a;
    group[a] = muxValues[a];
  //Serial.println();
  //Serial.print("stored 1: ");
  //Serial.print(low[0]);
  }
  done = true;
 }
  }

  
if(done == true){
  
/*if(lTtime + 50 >= lTclock && lTtime > 0 && lTclock > 0){
  if(lTouch != -1){

  for(int a = 0; a < 10; a++){
    if(low[a] >= lTouch + 3 || low[a] <= lTouch - 3){
      for(int b = 0; b < 24; b++){
      if(group[b] == muxValues[low[a]]){
        group[b] = -1;
      }
      }
      low[a] = -1;
    }
  }
  }

}*/
  
  for(int a = 0; a < sensorNumb; a++){
    if (group[a] > currentHighestGroup){
    currentHighestGroup = group[a];
    highestPoint = a; 
    }
  }
/*  
  Serial.println();
  Serial.print("Highest at: ");
  Serial.print(highestPoint);
  Serial.print(" With: ");
  Serial.print(currentHighestGroup);
  */
calibratedHighestPoint = calValues[highestPoint];
  //Serial.println();
  //Serial.print("Calibrated Highest Point at: ");
  //Serial.print(calibratedHighestPoint);
  
 if(currentHighestGroup > 0.00){
  
  if(low[0] > -1){
 groupCoef[low[0]] = calibratedHighestPoint/calValues[low[0]]; 
  //Serial.println();
  //Serial.print("Coefficient 1: ");
  //Serial.print(groupCoef[low[0]]);
 }
  
  if(low[1] > -1){
 groupCoef[low[1]] = calibratedHighestPoint/calValues[low[1]];
  //Serial.println();
  //Serial.print("Coefficient 2: ");
  //Serial.print(groupCoef[low[1]]);
 }
 
  if(low[2] > -1){
 groupCoef[low[2]] = calibratedHighestPoint/calValues[low[2]];
  //Serial.println();
  //Serial.print("Coefficient 3: ");
  //Serial.print(groupCoef[low[2]]);
  }

  if(low[3] > -1){
 groupCoef[low[3]] = calibratedHighestPoint/calValues[low[3]];
  //Serial.println();
  //Serial.print("Coefficient 4: ");
  //Serial.print(groupCoef[low[3]]);
  }
  
  if(low[4] > -1){
 groupCoef[low[4]] = calibratedHighestPoint/calValues[low[4]];
  //Serial.println();
  //Serial.print("Coefficient 4: ");
  //Serial.print(groupCoef[low[4]]);
  }
  if(low[5] > -1){
groupCoef[low[5]] = calibratedHighestPoint/calValues[low[5]];

//Serial.println();

//Serial.print("Coefficient 6: ");

//Serial.print(groupCoef[low[5]]);
}

if(low[6] > -1){
groupCoef[low[6]] = calibratedHighestPoint/calValues[low[6]];

//Serial.println();

//Serial.print("Coefficient 7: ");

//Serial.print(groupCoef[low[6]]);
}

if(low[7] > -1){
groupCoef[low[7]] = calibratedHighestPoint/calValues[low[7]];

//Serial.println();

//Serial.print("Coefficient 8: ");

//Serial.print(groupCoef[low[7]]);
}

if(low[8] > -1){
groupCoef[low[8]] = calibratedHighestPoint/calValues[low[8]];

//Serial.println();

//Serial.print("Coefficient 9: ");

//Serial.print(groupCoef[low[8]]);
}

if(low[9] > -1){

groupCoef[low[9]] = calibratedHighestPoint/calValues[low[9]];

//Serial.println();

//Serial.print("Coefficient 10: ");

//Serial.print(groupCoef[low[9]]);
}

 for (int a = 0; a < sensorNumb; a++){
  if(groupCoef[a] > 0.00){
    if(group[a] > -1){
      adjustedGroup[a] = groupCoef[a] * group[a];
    }
    adjustedCalibrated[a] = calValues[a] * groupCoef[a];
    adjustedDiff[a] = adjustedCalibrated[a] - adjustedGroup[a]; 
   }
 }

for(int a = 0; a < sensorNumb; a++){
if (adjustedDiff[a] > adjustedDiff[touch]){
touch = a;
}
}

//Serial.println();
//Serial.print("Secondary touch: ");
//Serial.print(calculatedReplace);

for (int a = 0; a < sensorNumb; a++){
  if (adjustedDiff[a] > adjustedDiff[secondTouch] && adjustedDiff[a] != adjustedDiff[touch]){
secondTouch = a;
}
}

if(secondTouch > -1 && d != true){
Serial.println();
Serial.print("secondary touch: ");
Serial.print(secondTouch + 25);
}


Serial.println();
Serial.print("Last Touch: ");
Serial.print(lTouch);

if(currentDiff > 0){
  lastDiff = currentDiff;
  currentDiff = adjustedDiff[touch];
}

if(currentDiff == 0){
  currentDiff = adjustedDiff[touch];
}

for(int a = 0; a <sensorNumb; a++){
  if(adjustedDiff[a] > calculatedReplace && adjustedDiff[a] < touch){
    calculatedReplace = a;
  }
}



lTrend = touch - lTouch;


currentDiff = adjustedDiff[touch];

int difference = lTouch - touch; 
int rdifference = sqrt(sq(difference));
  
if(lTtime + 500 >= lTclock && lTtime > 0 && lTclock > 0 && r != true){
///int closeTouch = 0;
int closeGroup[] = {0,0,0,0,0};
//int highestClose = 0;
//int closeCoef[] = {0,0,0,0,0,0};
//int calHighestClose = 0;
//int adjCalClose[] = {0,0,0,0,0};
//int adjCloseGroup[] = {0,0,0,0,0};
int closeTouch = -1;
int rcloseTouch = 0;

if(moddedTouch == true){
 if(lTouch <= 23){
  Serial.println();
  Serial.print("Finding replacement modded touch under 24!");
  if(lTouch >= 2){
closeGroup[0] = lTouch + 2;
closeGroup[1] = lTouch + 1;
closeGroup[2] = lTouch;
closeGroup[3] = lTouch - 1;
closeGroup[4] = lTouch - 2; 
  }
  else{
    if(lTouch == 1){
closeGroup[0] = 3;
closeGroup[1] = 2;
closeGroup[2] = 1;
closeGroup[3] = 0;
closeGroup[4] = 47; 
    }
if(lTouch == 0){
closeGroup[0] = 2;
closeGroup[1] = 1;
closeGroup[2] = 0;
closeGroup[3] = 47;
closeGroup[4] = 46;   
}
  }
 }
else{
  if(lTouch >= 24){
      Serial.println();
  Serial.print("Finding replacement modded touch over 25!");
if(lTouch <= 45 && lTouch >= 26){
closeGroup[0] = lTouch + 2;
closeGroup[1] = lTouch + 1;
closeGroup[2] = lTouch;
closeGroup[3] = lTouch - 1;
closeGroup[4] = lTouch - 2;  
}
if(lTouch == 46){
closeGroup[0] = 0;
closeGroup[1] = 47;
closeGroup[2] = 46;
closeGroup[3] = 45;
closeGroup[4] = 44;  
}
if(lTouch == 47){
closeGroup[0] = 1;
closeGroup[1] = 0;
closeGroup[2] = 47;
closeGroup[3] = 46;
closeGroup[4] = 45;  
}
if(lTouch == 24){
closeGroup[0] = 26;
closeGroup[1] = 25;
closeGroup[2] = 24;
closeGroup[3] = 24;
closeGroup[4] = 24; 
}
if(lTouch == 25){
closeGroup[0] = 27;
closeGroup[1] = 26;
closeGroup[2] = 25;
closeGroup[3] = 24;
closeGroup[4] = 24; 
}

  }
}
}

else{
closeGroup[0] = lTouch + 2;
closeGroup[1] = lTouch + 1;
closeGroup[2] = lTouch;
closeGroup[3] = lTouch - 1;
closeGroup[4] = lTouch - 2 ;  
}

closeTouch = 0;
int zeroCounter = 0;
for (int a = 0; a < 5; a++){
  if(adjustedDiff[closeGroup[a]] == 0.00){
    zeroCounter = zeroCounter + 1;
  }
 if(adjustedDiff[closeGroup[a]] > adjustedDiff[closeTouch]){
  closeTouch = a;
 }
}

  Serial.println();
  Serial.print(closeTouch);

if (moddedTouch == false){
  if(closeTouch == 0){
    rcloseTouch = lTouch + 2;
  }
  if(closeTouch == 1){
    rcloseTouch = lTouch + 1;
  }
  if(closeTouch == 2){
    rcloseTouch = lTouch;
  }
  if(closeTouch == 3){
    rcloseTouch = lTouch - 1;
  }
  if(closeTouch == 4){
    rcloseTouch = lTouch - 2;
  }
}

else{

  if(lTouch <= 45 && lTouch >= 26){
  if(closeTouch == 0){
    rcloseTouch = lTouch + 2;
  }
  if(closeTouch == 1){
    rcloseTouch = lTouch + 1;
  }
  if(closeTouch == 2){
    rcloseTouch = lTouch;
  }
  if(closeTouch == 3){
    rcloseTouch = lTouch - 1;
  }
  if(closeTouch == 4){
    rcloseTouch = lTouch - 2;
  }
  }
   if(lTouch <= 22 && lTouch >= 2){
  if(closeTouch == 0){
    rcloseTouch = lTouch + 2;
  }
  if(closeTouch == 1){
    rcloseTouch = lTouch + 1;
  }
  if(closeTouch == 2){
    rcloseTouch = lTouch;
  }
  if(closeTouch == 3){
    rcloseTouch = lTouch - 1;
  }
  if(closeTouch == 4){
    rcloseTouch = lTouch - 2;
  }
   }
   
  if(lTouch == 1){
  if(closeTouch == 0){
    rcloseTouch = 3;
  }
  if(closeTouch == 1){
    rcloseTouch = 2;
  }
  if(closeTouch == 2){
    rcloseTouch = 1;
  }
  if(closeTouch == 3){
    rcloseTouch = 0;
  }
  if(closeTouch == 4){
    rcloseTouch = 47;
  }
}

  if(lTouch == 0){
  if(closeTouch == 0){
    rcloseTouch = 2;
  }
  if(closeTouch == 1){
    rcloseTouch = 1;
  }
  if(closeTouch == 2){
    rcloseTouch = 0;
  }
  if(closeTouch == 3){
    rcloseTouch = 47;
  }
  if(closeTouch == 4){
    rcloseTouch =  46;
  }
}

  if(lTouch == 46){
  if(closeTouch == 0){
    rcloseTouch = 0;
  }
  if(closeTouch == 1){
    rcloseTouch = 47;
  }
  if(closeTouch == 2){
    rcloseTouch = 46;
  }
  if(closeTouch == 3){
    rcloseTouch = 45;
  }
  if(closeTouch == 4){
    rcloseTouch = 44;
  }
}

  if(lTouch == 47){
  if(closeTouch == 0){
    rcloseTouch = 1;
  }
  if(closeTouch == 1){
    rcloseTouch = 0;
  }
  if(closeTouch == 2){
    rcloseTouch = 47;
  }
  if(closeTouch == 3){
    rcloseTouch = 46;
  }
  if(closeTouch == 4){
    rcloseTouch = 45;
  }
}


}

/*if(rcloseTouch == lTouch + 2 || rcloseTouch == lTouch - 2){
  int closeTouch2 =0;
  int rcloseTouchRep =0;
   for (int a = 1; a < 4; a++){
if(adjustedDiff[closeGroup[a]] > adjustedDiff[closeTouch2]){
  closeTouch2 = a;
}
}
if(closeTouch == 1){
  rcloseTouchRep = lTouch - 1;
}
if(closeTouch == 2){
 rcloseTouchRep = lTouch; 
}
if(closeTouch == 3){
  rcloseTouchRep = lTouch + 1;
}
}*/

if(touch >= lTouch + 3 && lTouch != 0 || touch <= lTouch - 3 && lTouch != 0 ){
  Serial.println();
  Serial.println(lTouch);
  Serial.print("Changed from ");
  Serial.print(touch);
  Serial.print(" to ");
  if(zeroCounter != 5){
  Serial.println(rcloseTouch);
  touch = /*secondTouch*/rcloseTouch;
  }
  else{
    Serial.println(touch);
    touch = touch;
  }
}


  currentDiff = adjustedDiff[touch];


if(touch == lTouch){
  if(currentDiff - lastDiff > 0 && lastDiff > 0){
    addHalf = true;
  }
  if(lastDiff - currentDiff > 0 && lastDiff > 0){
    subHalf = true;
  }
}





//else{


//reset = false;

//}

}
  
  if(touch > -1 && noPrint == false && d != true){
  Serial.println();
  Serial.print("Touch at: ");

  //if(addHalf == false && subHalf == false){  

  if(sensorNumb > 24 && touch >= 24) {
    int ctouch = abs(touch - 24);
    moddedTouch = true;
    Serial.print(ctouch);
    sending[0] = ctouch + 24;
    lTouch = touch;
  }
  else{
  if(sensorNumb > 24 && touch <= 23) {
    int ctouch = abs(touch + 24);
    moddedTouch = true;
    Serial.print(ctouch);
    sending[0] = ctouch + 24;
    lTouch = touch;
  }
   if (sensorNumb < 24){
  Serial.print(touch);
    sending[0] = touch;
  lTouch = touch; 
  moddedTouch = false;
  }
  }

  //if (touch >= 25) touch = abs(touch - 24)
  // if touch <= 24) touch = touch + 24
  //}
  /*if(addHalf == true){
  if(sensorNumb > 24 && touch < 25){
    moddedTouch = true;
    Serial.print(touch);
    //lTouch = touch + 24; 
  }
    else{
  Serial.print(touch);
  lTouch = touch; 
  moddedTouch = false;
  }
    sending[0] = touch + 24.5;
  }
  if(subHalf == true){    
    if(sensorNumb > 24 && touch < 25){
    moddedTouch = true;
    Serial.print(touch);
    //lTouch = touch + 24; 
  }
    else{
  Serial.print(touch);
  lTouch = touch; 
  moddedTouch = false;
  }
    sending[0] = touch + 48;
  }*/

      sending[1] = 1;
   if (sending[0] != 0 && r == false){
     radio.stopListening();
    if (!radio.write(sending, sizeof(sending))){
      Serial.println();
      Serial.print(F("Failed Sending X Coordinate"));
    }
    else {
      Serial.println();
      Serial.print(F("Sent touch: "));
      Serial.print(sending[0]);
    }
    radio.startListening();
  }

}
 }
lTtime =  millis();

}
}

if(lTtime + 2000 <= lTclock && lTtime > 0 && lTclock > 0){
lTouch = 0;
}
/* 
bool count1 = false;   
bool count2 = false; 
bool count3 = false; 
bool count4 = false; 
bool count5 = false; 
bool count6 = false; 
bool count7 = false;   
bool count8 = false; 
bool count9 = false; 
bool count10 = false; 
bool count11 = false; 
bool count12 = false; 
bool count13 = false;   
bool count14 = false; 
bool count15 = false; 
bool count16 = false; 
bool count17 = false; 
bool count18 = false; 
bool count19 = false;   
bool count20 = false; 
bool count21 = false; 
bool count22 = false; 
bool count23 = false; 
bool count24 = false; 
for (int z:touchedValues){
if (z == 1) count1 = true
}
*/  

if (Touch == true){ 
  fingerDown = true; 
} 
     
  
  /*else if( lightSetting == 22 && DarkTotal >= 502 || lightSetting == 23 && DarkTotal >= ){ 
    aligned = true; 
  } 
 
  if (aligned != true){ 
    lightSetting != DarkAvg; 
  } 
   
  LightIntervals(); 
*/

 if (Serial.available()){
  input = Serial.read();

    if(input =='m'){
    bool m = true;
    Update(m);
  }
  
  if (input == 'n'){
    n = true;
    t = false;
    c = false;
    d = false;
    r = false;
    wrote = false;
  }

 if (input == 't'){
  t = true;
  n = false;
  c = false;
  d = false;
  r = false;
  wrote = false;
  }
  
  if (input == 'd'){
  dPrinted = false;
  d = true;
  n = false;
  c = false;
  t = false;
  r = false;
  wrote = false;
  }
  
if (input == 'c'){
  cPrinted = false;
  c = true;
  n = false;
  t = false;
  d = false;
  r = false;
  wrote = false;
}

 if (input == 'r'){
  if(adjusted == true){
    rStart = millis();
   Serial.println();
   Serial.print("Starting self-touch adjustment!"); 
   Serial.println();
   Serial.print("Hands off the touch area please!");
  }
  if(wrote == false){
    written = false;
  }
  else{
    written = true;
  }
  cPrinted = false;
  r = true;
  n = false;
  t = false;
  d = false;
  //z = false;
  //y = false;
  //c = false;
}

if (input == 'a'){
  autocalibration = true;
}
}

if (n == true){
  if (CurrentTime - BaseTime >= OutputInterval /* && pushed == false*/){ 
  r = false;
  muxVals();  
  BaseTime = CurrentTime; 
  printing = true; 
 // singlePrint(); 
 // delay(500); 
}
else {printing = false;} 
} 

if (t == true){
  if (CurrentTime - BaseTime >= OutputInterval /* && pushed == false*/){
  if (fingerDown == true){
  Serial.println();
  Serial.print(F("Touch detected at: "));
  /*for (int g:touchedValues){
    if (X1 == 1){
      Serial.print(F(" 1 ")); 
    }
    if (X2 == 2){
      Serial.print(F(" 2 ")); 
    }
    if (X3 == 3){
      Serial.print(F(" 3 ")); 
    }
    if (X4 == 4){
      Serial.print(F(" 4 ")); 
    }
    if (X5 == 5){
      Serial.print(F(" 5 ")); 
    }
    if (X6 == 6){
      Serial.print(F(" 6 ")); 
    }
     if (X7 == 7){
      Serial.print(F(" 7 ")); 
    }
    if (X8 == 8){
      Serial.print(F(" 8 ")); 
    }
    if (X9 == 9){
      Serial.print(F(" 9 ")); 
    }
    if (X10 == 10){
      Serial.print(F(" 10 ")); 
    }
    if (X11 == 11){
      Serial.print(F(" 11 ")); 
    }
    if (X12 == 12){
      Serial.print(F(" 12 ")); 
    }
     if (X13 == 13){
      Serial.print(F(" 13 ")); 
    }
    if (X14 == 14){
      Serial.print(F(" 14 ")); 
    }
    if (X15 == 15){
      Serial.print(F(" 15 ")); 
    }
    if (X16 == 16){
      Serial.print(F(" 16 ")); 
    }
    if (X17 == 17){
      Serial.print(F(" 17 ")); 
    }
    if (X18 == 18){
      Serial.print(F(" 18 ")); 
    }
     if (X19 == 19){
      Serial.print(F(" 19 ")); 
    }
    if (X20 == 20){
      Serial.print(F(" 20 ")); 
    }
    if (X21 == 21){
      Serial.print(F(" 21 ")); 
    }
    if (X22 == 22){
      Serial.print(F(" 22 ")); 
    }
    if (X23 == 23){
      Serial.print(F(" 23 ")); 
    }
    if (X24 == 24){
      Serial.print(F(" 24 ")); 
    }
  } */

/*  if (X1 == 1){
      Serial.print(F(" 1 ")); 
    }
    if (X2 == 2){
      Serial.print(F(" 2 ")); 
    }
    if (X3 == 3){
      Serial.print(F(" 3 ")); 
    }
    if (X4 == 4){
      Serial.print(F(" 4 ")); 
    }
    if (X5 == 5){
      Serial.print(F(" 5 ")); 
    }
    if (X6 == 6){
      Serial.print(F(" 6 ")); 
    }
     if (X7 == 7){
      Serial.print(F(" 7 ")); 
    }
    if (X8 == 8){
      Serial.print(F(" 8 ")); 
    }
    if (X9 == 9){
      Serial.print(F(" 9 ")); 
    }
    if (X10 == 10){
      Serial.print(F(" 10 ")); 
    }
    if (X11 == 11){
      Serial.print(F(" 11 ")); 
    }
    if (X12 == 12){
      Serial.print(F(" 12 ")); 
    }
     if (X13 == 13){
      Serial.print(F(" 13 ")); 
    }
    if (X14 == 14){
      Serial.print(F(" 14 ")); 
    }
    if (X15 == 15){
      Serial.print(F(" 15 ")); 
    }
    if (X16 == 16){
      Serial.print(F(" 16 ")); 
    }
    if (X17 == 17){
      Serial.print(F(" 17 ")); 
    }
    if (X18 == 18){
      Serial.print(F(" 18 ")); 
    }
     if (X19 == 19){
      Serial.print(F(" 19 ")); 
    }
    if (X20 == 20){
      Serial.print(F(" 20 ")); 
    }
    if (X21 == 21){
      Serial.print(F(" 21 ")); 
    }
    if (X22 == 22){
      Serial.print(F(" 22 ")); 
    }
    if (X23 == 23){
      Serial.print(F(" 23 ")); 
    }
    if (X24 == 24){
      Serial.print(F(" 24 ")); 
    }*/
}
else {
  Serial.println();
  Serial.print(F("No touch detected!"));
}

BaseTime = CurrentTime; 
printing = true; 
}
else {printing = false;} 
}

if (c == true && cPrinted == false){  
  calVals1(); 
  calVals2(); 
  calVals3(); 
  cPrinted = true; 
 // singlePrint(); 
 // delay(500); 
}

if (d == true){
  if (calibrationStored == true){
  if (CurrentTime - BaseTime >= OutputInterval /* && pushed == false*/){ 
  calMuxDiffA(); 
  calMuxDiffB(); 
  calMuxDiffC(); 
  BaseTime = CurrentTime; 
  printing = true; 
 // singlePrint(); 
 // delay(500); 
}
else {printing = false;} 
  }

  else {
  if (dPrinted == false){
  Serial.println();
  Serial.print(F("The sensors have not been calibrated hence there is no difference available!"));
  dPrinted = true;
  }
} 
}

if (r == true){
  
if(CurrentTime - rStart >= rIntrvl && CurrentTime > rStart && rStart != 0){
  lTouch = 0;
  n = true;
  r = false;
  reset = true;
  Serial.println();
  Serial.print("Ending self-touch adjustment!");
  adjusted = true;
  //digitalWrite(10, LOW);
}
  
if(written == false){
  //digitalWrite(10, HIGH);
  rStart = millis();
  Serial.println();
  Serial.print("Starting self-touch adjustment!"); 
  Serial.println();
  Serial.print("Hands off the touch area please!");
  written = true;
  wrote = true;
}
if(touch != -1){
  calValues[touch] = muxValues[touch];
}
}
lTclock = millis();

}

//if (CurrentTime - BaseTime >= OutputInterval /* && pushed == false*/){ 
  //muxVals1(); 
  //muxVals2(); 
  //muxVals3(); 
 //PrintMuxA(); 
 //PrintMuxB(); 
 //PrintMuxC(); 
  //PrintSystemVariables(); 
  //if (sent == true){
      //Serial.println();
      //Serial.print(F("Sucess Sending Byte!"));
  //}
/*if (Touch == true){
  Serial.println();
  Serial.print(F("Touch detected at: "));
  for (int g:touchedValues){
    if (g == 1){
      Serial.print(F(" 1 ")); 
    }
    if (g == 2){
      Serial.print(F(" 2 ")); 
    }
    if (g == 3){
      Serial.print(F(" 3 ")); 
    }
    if (g == 4){
      Serial.print(F(" 4 ")); 
    }
    if (g == 5){
      Serial.print(F(" 5 ")); 
    }
    if (g == 6){
      Serial.print(F(" 6 ")); 
    }
     if (g == 7){
      Serial.print(F(" 7 ")); 
    }
    if (g == 8){
      Serial.print(F(" 8 ")); 
    }
    if (g == 9){
      Serial.print(F(" 9 ")); 
    }
    if (g == 10){
      Serial.print(F(" 10 ")); 
    }
    if (g == 11){
      Serial.print(F(" 11 ")); 
    }
    if (g == 12){
      Serial.print(F(" 12 ")); 
    }
     if (g == 13){
      Serial.print(F(" 13 ")); 
    }
    if (g == 14){
      Serial.print(F(" 14 ")); 
    }
    if (g == 15){
      Serial.print(F(" 15 ")); 
    }
    if (g == 16){
      Serial.print(F(" 16 ")); 
    }
    if (g == 17){
      Serial.print(F(" 17 ")); 
    }
    if (g == 18){
      Serial.print(F(" 18 ")); 
    }
     if (g == 19){
      Serial.print(F(" 19 ")); 
    }
    if (g == 20){
      Serial.print(F(" 20 ")); 
    }
    if (g == 21){
      Serial.print(F(" 21 ")); 
    }
    if (g == 22){
      Serial.print(F(" 22 ")); 
    }
    if (g == 23){
      Serial.print(F(" 23 ")); 
    }
    if (g == 24){
      Serial.print(F(" 24 ")); 
    }
  }
}
  
/*if (lowSensors){
    if (Low != 0){
    Serial.println();
    Serial.print(F("The sensors that are low are: "));
    Serial.print(Low);
    if (Low1 != 0){
    Serial.print(F(" , "));
    Serial.print(Low1);
    if (Low2 != 0){
    Serial.print(F(" , "));  
    Serial.print(Low2);
    if (Low3 != 0){    
    Serial.print(F(" , "));
    Serial.print(Low3);
    if (Low4 != 0){
    Serial.print(F(" , "));
    Serial.print(Low4);
       }
      }
     }
    }
  }
}
*/ 
  //BaseTime = CurrentTime; 
  //printing = true; 
 // singlePrint(); 
 // delay(500); 
//} 
 
//else {printing = false;} 
//} 
 
 
 
 
 
 
//MAKE lightSetting A VALUE THAT DOES NOT ALWAYS DEPEND ON DarkTotal 
 
 
 
/* have a calibration button that takes avg of all values  
sets it as the base for different times of the day when the values  
may differ. dark ( night ): 17-19, light ( day ): 22-24 
CAN PUT BASETIME = millis after calibration is executed to avoid the non printing glitch 
*/ 
 
// THE auto recalibration glitch is most likely due to expired being 0 on the first approach 
 
 
 
 
 
 
 
 


