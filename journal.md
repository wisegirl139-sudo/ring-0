*quick note: this whole project was lowk speed run bc it was amidst my exam season , but i cant resist schmatics*
# (all in a day so not really dates) p1: Planning the ring and picking parts

okay so starting off i did a strong little ali express +what tf acc is this project research spree, and came up with a main list of stuff id need and added it to the page :thumbs-up:
here what i thought off and saw
- **MCU:** nRF52832. Built in BLE, runs on 3V, and sleeps at very low current.
- **Touch:** AT42QT1010, a single-channel touch IC. It just gives me one output pin, so no firmware needed to read the sensor.
- **Charging:** MCP73831 (1 cell lipo charger, used before so not much needed there)
- **Regulator:** MCP1700-3002E (also not much research , im veryy experienced with charging circuits)
- **LEDs:** 5 of them, each with its own resistor.
**23mins to add everything to sheet (about an hour of reasearch but this is not included in given time)**
---

# p2:Microcontroller and clock

I started with the nRF52832 part of the sheet. Most of the work is the decoupling: (DEC is short for decoupling btw) DEC1, DEC3, and DEC4 each get their own capacitor, and VDD gets 100nF and 4.7uF bulk caps. I tied the unused GPIOs off with no-connect flags so KiCad's ERC stops complaining.(genuinely almost crashed out )

The 32 MHz crystal (Y1) needs 12pF load caps (C7, C8). The crystal is rated CL=8pF The but we have to include stray capacitance so CL>8pF

I also added the RF section: inductor (L1) and a cap (C9) and an antenna connector (J4).

![alt text](images/image.png)

![alt text](images/im2.png)

**Total time spent: 27 mins (this took a lot of thinkig time)**

---
# p3: touch sensor

next up was the touch part. the AT42QT1010 only needs a couple of bits around it which is nice. theres a small cap (C10, 10nF) on the SNSK side and a resistor (R1) between SNS and the electrode. 
fun fact : a BIGGER sense cap makes it LESS sensitive, so 10nF is just a starting **guess** and ill tune it when i need to.

the electrode is literally just a copper pad on the pcb (J5 / J6 on the sheet), so the "button" is free basically. #saving-money

![alt text](images/sensor.png)

arrow points to the touch thingy just for clarity 

**Total time spent: 15 mins**

# p4: battery charging circuit

this is the bit i said i was experienced at so it went fast (usain bolt ts). the MCP73831 sets its charge current with ONE resistor on the PROG pin, which works out as my R7 is 68k so thats about 14.7mA. 
sounds tiny Ah but a ring sized lipo is tiny too so its roughly 1C and thats the safe (i hope). id rather charge slow than have it explode with my finger

power comes in from 2 dock contacts (J1, 5V) and the battery plugs in through J2, which is a protected 1S pack so the protection circuit lives on the battery not my board. 
i added PWR_FLAG symbols too cause otherwise kicad yells that nothing is driving the power nets.(f you kicad)
![alt text](images/kic.png)

also the STAT pin is left as no connect. no charge LED, but space is super tight on a ring so i can live without.

![alt text](images/bat.png)

**Total time spent: 20 mins**

#p5: 3v regulator, run jumper + battery monitor

the MCP1700 takes the battery and gives a clean 3.0V for the nrf. the ring will be idle basically all the time. 
1uF caps on the input and output like the datasheet says.
i also added a run jumper between BAT and BAT_RUN. nothing gets power until its closed so i can store the ring without it draining, and its pretty lovely for debugging power stuff.

for battery level theres a divider, R8 + R9 are both 1M so it halves the battery voltage into BAT_SENSE (which goes to an ADC pin). full battery 4.2V -> 2.1V at the ADC so its safefor wear and C16 smooths out the reading.

![alt text](images/ahhh.png)

**Total time spent: 22 mins**

# p6: LEDs, reset + programming pads

5 LEDs, each on its own GPIO with a 2.2k resistor. at 3V thats only 0.5mA each so theyre gonna be dim but good for battery. if theyre too dim ill just swap the resistors for smaller ones but for rn its ok.

(also i accidentally deleted a load of labels(the sizing) on the LED section and couldnt undo it :( so theres a little note on the schematic about it lmao, **update: it forced me to add the diode numbering at a min**)
![alt text](images/led.png)

for programming theres a 5 pin SWD pad footprint

**Total time spent: 17 mins**

# p7: tidying up + ERC

last thing, i put everything in labeled boxes (mc + clock, touch, battery circuit, 3v regulator, rf, lights, rst (tried to do thid throughout but misjudged )) so the schematic is actually readable, then ran ERC and cleared the leftover warnings. next up is footprints and starting the pcb layout!

![alt text](images/fixer.png)
![alt text](images/fixed.png)

**Total time spent: 15 mins**

***Total time spent overall:2 hours 19 mins (3 hrs 19 mins if research included)***