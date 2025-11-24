// RTK = Ryan's Time Keeper / Real Time Klock
// by Ryan Jardina ~ KF5EKB
// Released under the GNU GPL v2
// Version: 1 ~ Nov 24th 2025

#include <RTK.h>

/// @brief Constructor
RTK::RTK(uint8_t I2Caddress, TwoWire* wireInst) {
  RTCaddress = I2Caddress;                                                      // Set RTC address
  TWI = wireInst; }                                                             // Set Wire object

uint8_t RTK::Fragmented2Whole(uint8_t Convert) {                                // Takes a fragmented number that has it's Tens place in the last half of
  return (Convert & 0xF) + ((Convert >> 4 & 0xF) * 10); }                       // byte & ones in first half & returns a standard (binary) number

uint8_t RTK::Whole2Fragmented(uint8_t Convert) {                                // Takes a number & split it across 8 bits. Returns
  return ((Convert / 10) << 4) + (Convert % 10); }                              // 1st four bits as Ones' place & rest as Tens' place

void RTK::SetRTCRegister(uint8_t Register) {
  TWI->beginTransmission(RTCaddress);                                           // Start comms
  TWI->write(Register);                                                         // Set where to start sending data
  TWI->endTransmission(); }                                                     // Kill comms

void RTK::SetTime(bool Default) {
  TWI->beginTransmission(RTCaddress);                                           // Start comms
  TWI->write(0);                                                                // Set recieving address in RTC to 0
  for (uint8_t i = 0; i < sizeof(DaTi[1]); i++) {                               // Cycle through each byte of time
    TWI->write(Whole2Fragmented(Default ? MinDaTi[i] : DaTi[1][i])); }          // Write current byte
  TWI->endTransmission(); }                                                     // Kill comms

void RTK::GetTime(void) {
  SetRTCRegister();                                                             // Set transmitting start address to 0
  TWI->requestFrom(RTCaddress, 7);                                              // Tell RTC to prepare to send data
  for (uint8_t i = 0; i < sizeof(DaTi[0]); i++) {                               // Cycle through each byte of time
    DaTi[0][i] = TWI->read(); }                                                 // Takes the Date+Time & places in array
  for (uint8_t i = 0; i < sizeof(DaTi[1]); i++) {                               // Cycle through each byte of time
    DaTi[1][i] = Fragmented2Whole(DaTi[0][i]); } }                              // Converts Fragmented numbers to whole

bool RTK::TimeCycling(bool StartIfNot) {
  SetRTCRegister();                                                             // Set starting address to 0
  TWI->requestFrom(RTCaddress, 1);                                              // Request first byte
  TWI->available();                                                             // Check to see if received
  if (TWI->read() >> 7 & 1 && StartIfNot) {                                     // Is 8th bit true then
    SetTime();                                                                  // starts RTC at default time in array
    return 0; }                                                                 // send back 0 if clock wasn't running
  return 1; }                                                                   // send back 1 if was
