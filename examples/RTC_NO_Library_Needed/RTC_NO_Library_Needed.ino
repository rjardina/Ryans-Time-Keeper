#include <Wire.h>                                                               // Used to talk to the I2C/TWI chips
#include <Jab.h>                                                                // Custom library to take button inputs & return
Jab GroupOne(INPUT_PULLUP, 2, 3, 4, 5);                                         // Object to read button inputs

uint8_t DaTi[] = {0, 0, 0, 1, 1, 1, 0};                                         // DaTi = DAte TIme ~ SECONDS/MINUTES/HOURS/WEEKDAY/DATE/MONTH/YEAR

uint8_t & SECONDS = DaTi[0];                                                    // Reference to variable name stored in array
uint8_t & MINUTES = DaTi[1];                                                    //             "                 "
uint8_t & HOURS = DaTi[2];                                                      //             "                 "
uint8_t & WEEKDAY = DaTi[3];                                                    //             "                 "
uint8_t & DATE = DaTi[4];                                                       //             "                 "
uint8_t & MONTH = DaTi[5];                                                      //             "                 "
uint8_t & YEAR = DaTi[6];                                                       //             "                 "

uint8_t RTCaddress = 0x68;                                                      // I2C address of the RTC

void SetRTCRegister(uint8_t Register=0) {
  Wire.beginTransmission(RTCaddress);                                           // Start comms to RTC
  Wire.write(Register);                                                         // Set which address to start at
  Wire.endTransmission(); }                                                     // Stops comms to RTC

uint8_t Fragmented2Whole(uint8_t Convert) {                                     // Takes a fragmented number that has it's Tens place in the last half of
  return (Convert & 0xF) + ((Convert >> 4 & 0xF) * 10); }                       // byte & ones in first half & returns a standard (binary) number

uint8_t Whole2Fragmented(uint8_t Convert) {                                     // Takes a number & split it across 8 bits. Returns
  return ((Convert / 10) << 4) + (Convert % 10); }                              // 1st four bits as Ones' place & rest as Tens' place

void SetTime(void) {
  Wire.beginTransmission(RTCaddress);                                           // Start comms
  Wire.write(0);                                                                // Set recieving address in RTC to 0
  for (uint8_t i = 0; i < sizeof(DaTi); i++) {                                  // Cycle through each byte of time
    Wire.write(Whole2Fragmented(DaTi[i])); }                                    // Write current byte
  Wire.endTransmission(); }                                                     // Kill comms

void GetTime(void) {
  SetRTCRegister();                                                             // Set transmitting start address to 0
  Wire.requestFrom(RTCaddress, 7);                                              // Tell RTC to prepare to send data
  for (uint8_t i = 0; i < sizeof(DaTi); i++) {                                  // Cycle through each byte of time
    DaTi[i] = Fragmented2Whole(Wire.read()); } }                                // Takes the Date+Time & places in array in whole number format

void setup(void) {
  pinMode(LED_BUILTIN, OUTPUT);                                                 // Output for Heartbeat
  Serial.begin();                                                               // Serial serial read/write
  Wire.setSDA(0);                                                               // Pin number of Data of I2C
  Wire.setSCL(1);                                                               // Pin number of clock of I2C
  Wire.begin();                                                                 // Start I2C
  SetRTCRegister();                                                             // Set starting address to 0
  Wire.requestFrom(RTCaddress, 1);                                              // Request first byte
  Wire.available();                                                             // Check to see if received
  if (Wire.read() >> 7 & 1) { SetTime(); } }                                    // Is 8th bit true then starts RTC at default time in array

void loop(void) {
  digitalWrite(LED_BUILTIN, millis() >> 9 & 1);                                 // Heartbeat to see if code is cycling

  GetTime();                                                                    // Puts time in microcontroller array
  Serial.print("Date: ");                                                       // Prints text
  Serial.print(MONTH);                                                          // Prints variable value
  Serial.print("/");                                                            // Prints text
  Serial.print(DATE);                                                           // Prints variable value
  Serial.print("/");                                                            // Prints text
  Serial.print(YEAR);                                                           // Prints variable value
  Serial.print(" Week: ");                                                      // Prints text
  Serial.print(WEEKDAY);                                                        // Prints variable value
  Serial.print(" Time: ");                                                      // Prints text
  Serial.print(HOURS);                                                          // Prints variable value
  Serial.print(":");                                                            // Prints text
  Serial.print(MINUTES);                                                        // Prints variable value
  Serial.print(":");                                                            // Prints text
  Serial.println(SECONDS);                                                      // Prints variable value & starts new line

  if (GroupOne.UserInput()) {                                                   //
    switch (GroupOne.LastInput) {                                               // Check user's input from group's ONE buttons than goes to that case
      default: case 0: break;                                                   // Do nothing
      case 1:   if (++HOURS > 23)   {HOURS = 0;}    break;                      // Adds 1 to Hour
      case 2:   if (++MINUTES > 59) {MINUTES = 0;}  break;                      //     "     Minute
      case 3:   if (++DATE > 31)    {DATE = 1;}     break;                      //     "     Date
      case 4:   if (++SECONDS > 59) {SECONDS = 0;}  break;                      //     "     Second
      case 6:   if (++MONTH > 12)   {MONTH = 1;}    break;                      //     "     Month
      case 8:   if (++WEEKDAY > 7)  {WEEKDAY = 1;}  break;                      //     "     Weekday
      case 12:  if (++YEAR > 99)    {YEAR = 0;}     break;                      //     "     Year
      case 257: if (HOURS-- <= 0)   {HOURS = 23;}   break;                      // Subtracts 1 from Hour
      case 258: if (MINUTES-- <= 0) {MINUTES = 59;} break;                      //         "        Minute
      case 259: if (DATE-- <= 1)    {DATE = 31;}    break;                      //         "        Date
      case 260: if (SECONDS-- <= 0) {SECONDS = 59;} break;                      //         "        Second
      case 262: if (MONTH-- <= 1)   {MONTH = 12;}   break;                      //         "        Month
      case 264: if (WEEKDAY-- <= 1) {WEEKDAY = 7;}  break;                      //         "        Weekday
      case 268: if (YEAR-- <= 0)    {YEAR = 99;}    break; }                    //         "        Year
    SetTime(); } }                                                              // Writes changes to RTC