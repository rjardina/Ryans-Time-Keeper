// Made by Ryan Jardina ~ KF5EKB
// Released under the GNU GPL v2
// Nov 15, 2025

// This example uses the RTK - Ryan's Time Keeper library. Takes the time from
// RTC & outputs it to serial

#include <RTK.h>                                                                // To talk to RTC
RTK Clock;                                                                      // Creates object named RTK

#include <Jab.h>                                                                // Library for button inputs
Jab GroupOne(INPUT_PULLUP, 2, 3, 4, 5);                                         // Creates object to read button inputs

void setup(void) {
  pinMode(LED_BUILTIN, OUTPUT);                                                 // Output for Heartbeat
  Serial.begin();                                                               // Start serial read/write
  Wire.setSDA(0); Wire.setSCL(1); Wire.begin();                                 // Set Data & Clock Pins then start I2C/TWI
  Clock.TimeCycling(); }                                                        // Checks to see if clock is running and if not starts it 

void loop(void) {
  digitalWrite(LED_BUILTIN, millis() >> 9 & 1);                                 // Heartbeat to see if code is cycling

  Clock.GetTime();                                                              // Puts time in microcontroller array
  Serial.print("Date: ");                                                       // Prints text
  Serial.print(Clock.Month);                                                    // Prints variable value
  Serial.print("/");                                                            // Prints text
  Serial.print(Clock.Date);                                                     // Prints variable value
  Serial.print("/");                                                            // Prints text
  Serial.print(Clock.Year);                                                     // Prints variable value
  Serial.print(" Week: ");                                                      // Prints text
  Serial.print(Clock.Weekday);                                                  // Prints variable value
  Serial.print(" Time: ");                                                      // Prints text
  Serial.print(Clock.Hours);                                                    // Prints variable value
  Serial.print(":");                                                            // Prints text
  Serial.print(Clock.Minutes);                                                  // Prints variable value
  Serial.print(":");                                                            // Prints text
  Serial.println(Clock.Seconds);                                                // Prints variable value & starts new line

  if (GroupOne.UserInput()) {                                                   // Checks to see if buttons were pressed
    switch (GroupOne.LastInput) {                                               // Check user's input from group's ONE buttons than goes to that case
      default: case 0: break;                                                   // Do nothing
      case 1:   if (++Clock.Hours > 23)   {Clock.Hours = 0;}    break;          // Adds 1 to Hour
      case 2:   if (++Clock.Minutes > 59) {Clock.Minutes = 0;}  break;          //     "     Minute
      case 3:   if (++Clock.Date > 31)    {Clock.Date = 1;}     break;          //     "     Date
      case 4:   if (++Clock.Seconds > 59) {Clock.Seconds = 0;}  break;          //     "     Second
      case 6:   if (++Clock.Month > 12)   {Clock.Month = 1;}    break;          //     "     Month
      case 8:   if (++Clock.Weekday > 7)  {Clock.Weekday = 1;}  break;          //     "     Weekday
      case 12:  if (++Clock.Year > 99)    {Clock.Year = 0;}     break;          //     "     Year
      case 257: if (Clock.Hours-- <= 0)   {Clock.Hours = 23;}   break;          // Subtracts 1 from Hour
      case 258: if (Clock.Minutes-- <= 0) {Clock.Minutes = 59;} break;          //         "        Minute
      case 259: if (Clock.Date-- <= 1)    {Clock.Date = 31;}    break;          //         "        Date
      case 260: if (Clock.Seconds-- <= 0) {Clock.Seconds = 59;} break;          //         "        Second
      case 262: if (Clock.Month-- <= 1)   {Clock.Month = 12;}   break;          //         "        Month
      case 264: if (Clock.Weekday-- <= 1) {Clock.Weekday = 7;}  break;          //         "        Weekday
      case 268: if (Clock.Year-- <= 0)    {Clock.Year = 99;}    break; }        //         "        Year
    Clock.SetTime(); } }                                                        // Writes changes to RTC
