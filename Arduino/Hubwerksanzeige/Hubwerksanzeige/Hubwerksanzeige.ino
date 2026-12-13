#include <Arduino.h>
#include <U8g2lib.h>
#include <SPI.h>

// Spannungsmessung an Pin A0 und Ausgabe über die serielle Schnittstelle

const int analogPin0 = A0;       // Analoger Eingangspin AI0
const int analogPin1 = A1;       // Analoger Eingangspin AI1
const float refVoltage = 4.3;   // Referenzspannung in Volt (z. B. 5.0V beim Uno, 3.3V bei 3.3V-Boards)
const int adcResolution = 1023; // 10-Bit-ADC (0..1023); bei 12-Bit-Boards ggf. 4095 anpassen

// Filterfaktor alpha (0.0 bis 1.0): 
// Kleinerer Wert = stärkere Glättung, aber trägere Reaktion
const float ALPHA = 0.02; 

float AI0out = 0.0;
float AI1out = 0.0;
unsigned long letzteMessung = 0;
unsigned long letzteAusgabe = 0;

// Konstruktor für SSD1309 128x64 über Hardware-SPI: (Rotation, CS, DC, RESET)
U8G2_SSD1309_128X64_NONAME0_F_4W_HW_SPI u8g2(U8G2_R0, /* cs=*/ 10, /* dc=*/ 9, /* reset=*/ 8);

void setup(void) {
  u8g2.begin();
  analogReference(INTERNAL4V3);
}

void loop(void) {

  unsigned long aktuell = millis();

  // 1. Messung alle 1 ms + Tiefpassfilter
  if (aktuell - letzteMessung >= 1) {
    letzteMessung = aktuell;
    
    int rawAI0 = analogRead(analogPin0);
    int rawAI1 = analogRead(analogPin1);
    AI0out = (ALPHA * rawAI0) + ((1.0 - ALPHA) * AI0out);
    AI1out = (ALPHA * rawAI1) + ((1.0 - ALPHA) * AI1out);
  }

  // 2. Ausgabe alle 500 ms (0,5 s)
  if (aktuell - letzteAusgabe >= 500) {
    letzteAusgabe = aktuell;
    
    float stromAI0 = AI0out * (refVoltage / 1023.0) * 5.055;
    float stromAI1 = AI1out * (refVoltage / 1023.0) * 5.055;
      
    u8g2.clearBuffer();                 // Internen Speicher leeren
    u8g2.setFont(u8g2_font_ncenB10_tr); // Schriftart wählen
    String output = "AI 0 : " + String(stromAI0) + " mA";
    u8g2.drawStr(0, 14, output.c_str()); // Text an Position X=0, Y=24 schreiben
    output = "AI 1: " + String(stromAI1) + " mA";
    u8g2.drawStr(0, 34, output.c_str()); // Text an Position X=0, Y=24 schreiben
    u8g2.sendBuffer();                  // Bild an das Display senden
  }
}


