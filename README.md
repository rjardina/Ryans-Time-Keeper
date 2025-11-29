RTK = Ryan's Time Keeper / Real Time Klock<br>
Made by Ryan Jardina ~ KF5EKB<br>
Released under the GNU GPL v2<br>
Version: 1 ~ Nov 24th 2025<p>

Counting this there's a million & one libraries to talk to Real Time Clock, for
the DS1307. Wanted to learn how to use the Wire library to talk with I2C/TWI
chips that comes with the Arduino IDE. This is the first library I've made to do
that.<br>
This might work for the DS3231 too but is untested, plus the datasheets says
that has a different start/stop bits for the clock<p>

Fragmented numbering is how the RTC stores the number, the first 4 bits is the
one's place & next 4 (or less) is the 10's places<br>
Fragmented example: "1001 1000" is 98 even though it's 152 in binary.<br>
I've learned this is called BCD: Binary Coded Decimal.<p>

Public:<p>

<tt>ObjectName.{Seconds, Minutes, Hours, Weekday, Month, Date, Year}</tt> returns whole
number value.<p>

<tt>ObjectName.Dati[0][7]</tt> : Fragmented numbering / Binary Coded Decimal<p>

<tt>ObjectName.Dati[1][7]</tt> : Whole numberings<p>

<tt>ObjectName.SetTime()</tt> : Sets time from what's in local memory<br>
A boolean argument of 1 reset clock, default is 0<p>

<tt>ObjectName.GetTime()</tt> : Get time from RTC & places in memory<p>

<tt>ObjectName.TimeCycling()</tt> : Checks to see if the clock is ticking away & if not
sets it. & returns 1 if it was<p>

<tt>ObjectName.MaxDaTi[0][7]</tt> : Returns Biggest Fragmented able to be in that time<p>

<tt>ObjectName.MaxDaTi[1][7]</tt> : Returns Biggest whole able to be in that time<p>

<tt>ObjectName.MinDaTi[7]</tt> : Returns smallest value in that time<p>
