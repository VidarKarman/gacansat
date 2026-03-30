#include <SPI.h>
#include <SD.h>
#include <TinyGPSPlus.h>
#include <Wire.h>
#include <Adafruit_ADXL345_U.h>
#include <Adafruit_BMP085.h>


// Pins
#define SD_CS 13   

// Objects
TinyGPSPlus gps;
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified();
Adafruit_BMP085 bmp;

File logfile;

void setup() {
  Serial.begin(115200);
  while (!Serial) {}
  delay(1000);

  Serial.println("Logger Start");

  // SD chip select
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);

  // SPI for SD
  SPI.setSCK(14);
  SPI.setTX(15);
  SPI.setRX(8);
  SPI.begin();
  Serial.println("SPI ready");

  // Init SD
  Serial.println("Initializing SD...");
  if (!SD.begin(SD_CS)) {
    Serial.println("SD FAILED");
    while (1);
  }

  logfile = SD.open("log.csv", FILE_WRITE);
  if (!logfile) {
    Serial.println("File open failed");
    while (1);
  }

  logfile.println("ms,lat,lon,pitch,roll,tempC,altM");
  logfile.flush();
  Serial.println("SD OK");

  // GPS UART

  Serial1.setRX(1);   
  Serial1.setTX(0);   
  Serial1.begin(9600);
  Serial.println("GPS OK");

  
  Serial.println("Logger READY");
}

void loop() {
  // GPS
  while (Serial1.available()) gps.encode(Serial1.read());

  double lat = gps.location.isValid() ? gps.location.lat() : NAN;
  double lon = gps.location.isValid() ? gps.location.lng() : NAN;

  // SERIAL OUTPUT
  Serial.print("Lat: ");
  if (!isnan(lat)) Serial.print(lat, 6); else Serial.print("N/A");
  Serial.print(" Lon: ");
  if (!isnan(lon)) Serial.print(lon, 6); else Serial.print("N/A");

  Serial.print(" | P: "); Serial.print(pitch);
  Serial.print(" R: "); Serial.println(roll);

  // SD LOG
  unsigned long t = millis();
  logfile.print(t); logfile.print(",");
  if (!isnan(lat)) logfile.print(lat, 6);
  logfile.print(",");
  if (!isnan(lon)) logfile.print(lon, 6);
  logfile.println(",");
  logfile.flush();

  delay(500);
}
