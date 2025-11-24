// RTK = Ryan's Time Keeper / Real Time Klock
// by Ryan Jardina ~ KF5EKB
// Released under the GNU GPL v2
// Version: 1 ~ Nov 24th 2025

#ifndef RTK_H
#define RTK_H

#include "Arduino.h"
#include "Wire.h"

class RTK {
public:
  /// @brief Constructor
  RTK(uint8_t I2Caddress=0x68, TwoWire* TWI=&Wire); // TWI from wireInst

  /// @brief Sends time from memory to RTC
  void SetTime(bool Default=0);

  /// @brief Places time from RTC to memory
  void GetTime(void);

  /// @brief Checks to see if the time is moving
  bool TimeCycling(bool StartIfNot=1);

  /// @brief Array to story current TIme & DAte
  uint8_t DaTi[2][7] = { {0x0, 0x0, 0x0, 0x4, 0x11, 0x11, 0x54}, {0, 0, 0, 4, 11, 11, 54} };

  /// @brief Biggest values
  const uint8_t MaxDaTi[2][7] = { {0x59, 0x59, 0x23, 0x7, 0x31, 0x12, 0x99}, {59, 59, 23, 7, 31, 12, 99} };

  /// @brief Smallest values
  const uint8_t MinDaTi[7] = {0, 0, 0, 1, 1, 1, 0};                             // Numbers are the same in hex as in decimal & binary for that matter

  /// @brief Seconds
  uint8_t & Seconds = DaTi[1][0];

  /// @brief Minutes
  uint8_t & Minutes = DaTi[1][1];

  /// @brief Number of hours in 24 formatting
  uint8_t & Hours = DaTi[1][2];

  /// @brief Day of the week
  uint8_t & Weekday = DaTi[1][3];

  /// @brief Day of the month
  uint8_t & Date = DaTi[1][4];

  /// @brief Month's number
  uint8_t & Month = DaTi[1][5];

  /// @brief Year
  uint8_t & Year = DaTi[1][6];

private:
  /// @brief Takes the RTC numbers & puts in standard formatting
  uint8_t Fragmented2Whole(uint8_t Convert);

  /// @brief Takes standard numbering & puts into RTC formatting
  uint8_t Whole2Fragmented(uint8_t Convert);

  /// @brief Set starting address
  void SetRTCRegister(uint8_t Register=0);

  /// @brief I2C/TWI Address of Real Time Clock
  uint8_t RTCaddress;

  /// @brief Wire.h object's name
  TwoWire* TWI;
};

#endif // RTK_H
