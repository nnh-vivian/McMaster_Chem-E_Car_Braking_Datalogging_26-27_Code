// McMaster Chem-E Car Team
// Braking Datalogging Code - 25/26

/*
Some datalogging code for the Braking sub-team to run on a temporary
datalogging setup. It uses an arduino UNO platform so that they can complete
their testing of the reactions temporarily while the Mechanical sub-team
continues to work on getting this year's car chassis fabricated. The reaction
is a chameleon clock which varies in colour and is measured using a
colour sensor and LED light source across from each other with a beaker filled
with the reactants in the centre. All data is output via serial to Excel
Data Streamer.
*/

// Included libraries
#include <Wire.h>
#include "Adafruit_AS726x.h"
#include <SD.h>

//Note: I left these here since they're for pin assignment and it's easier to leave them in and just change their names/values later, once we have pins finalized
// Pins for the turbidity sensor
#define TURBIDITY_SENS1 A1
#define TURBIDITY_SENS2 A2

#define SD_CS_PIN 23      // Define chip select pin for SD card


//Variables
Adafruit_AS726x colour_sensor;

float sensor_values[AS726x_NUM_CHANNELS]; 

//Files
File file;
SdSpiConfig config(SD_CS_PIN, DEDICATED_SPI, SD_SCK_MHZ(16), &SPI1);

/*
lowpass_filter turbidity_filter(5); // low-pass filter to reduce oscillations from stir bar

// Variables to store turbidity information
double turbidity_raw;
double turbidity_filtered;
double turbidity_ldr;
double turbidity_ref;
*/

/*
Description: Arduino setup subroutine.
Inputs:      void
Outputs:     void
Parameters:  void
Returns:     void
*/


String predict_colour(float sensor_reading[])
{
  float max_value = sensor_reading[0]; // Let's assume the dominant colour is the first value for now

  // We'll loop over each remaining item in the array and if we find a higher value,
  // we'll assign that as the max value. 
  for (int i = 1; i < 6; i++)
  {
    // If the reading at index i is > than our current max value, let's update it!
    if (sensor_reading[i] > max_value)
    {
      max_value = sensor_reading[i];
    }
  }

  // Checking which colour our max value happens to be associated with and returning the
  // string of that colour. If it doesn't match any of the cases (just in case...), then we say the colour is unknown.
  if (max_value == sensor_reading[AS726x_VIOLET])
  {
    return "Violet";
  }
  else if (max_value == sensor_reading[AS726x_BLUE])
  {
    return "Blue";
  }
  else if (max_value == sensor_reading[AS726x_GREEN])
  {
    return "Green";
  }
  else if (max_value == sensor_reading[AS726x_YELLOW])
  {
    return "Yellow";
  }
  else if (max_value == sensor_reading[AS726x_ORANGE])
  {
    return "Orange";
  }
  else if (max_value == sensor_reading[AS726x_RED])
  {
    return "Red";
  }
  else
  {
    return "Unknown";
  }
}
void setup()
{
  Serial.begin(115200); // Start serial communication (adjust baud rate as needed)

  analogReference(EXTERNAL); // Use 3.3V reference instead of default 5V

  pinMode(TURBIDITY_SENS1, INPUT);
  pinMode(TURBIDITY_SENS2, INPUT);

  // Begin and make sure we can talk to the sensor
  if (!colour_sensor.begin())
  {
    Serial.println("could not connect to sensor! Please check your wiring.");
    while (1)
      ;
  }

  SD.begin(); //Update this once we know where the pin is

//Opening the CSV file to be able to write to it
  file = SD.open("colourSensorData.csv", FILE_WRITE);
  file.println("TIME,PREDICTED COLOUR,RED,ORANGE,YELLOW,GREEN,BLUE,VIOLET");
  file.close();
}

/*
Description: Arduino loop subroutine.
Inputs:      void
Outputs:     void
Parameters:  void
Returns:     void
*/
void loop()
{
  //Commented out the turbidity sensor code instead of deleting it for now
  /*
  turbidity_raw = 0.0f; // Reset turbidity reading

  // Loop for averaging to reduce random noise, differential signal from wheatstone bridge
  for (int i = 0; i < 10; i++)
  {
    turbidity_ldr = (double)analogRead(TURBIDITY_SENS1);
    turbidity_ref = (double)analogRead(TURBIDITY_SENS2);

    turbidity_raw += turbidity_ldr - turbidity_ref;
  }

  // Rescale to match range of RP2040's 12-bit ADC on final design
  // Gain of 1.5 and DC bias of 1.65V to be implemented in differential instrumentation amp in final version
  turbidity_raw = (turbidity_raw / 10.0f * 4095.0f / 1023.0f + 2047.0f) * 1.5f;
  turbidity_filtered = turbidity_filter.filter(turbidity_raw);

  Serial.print((double)micros() * 1e-6, 6);
  Serial.print(",");
  Serial.print(turbidity_raw);
  Serial.print(",");
  Serial.println(turbidity_filtered);
  */

  file = SD.open("colourSensorData.csv", FILE_WRITE);

  //Not sure if this is important, maybe delete this later if it's not necessary
  uint8_t temp = colour_sensor.readTemperature(); // Read the device temperature

  // We're viewing something that gives off it's own light, so no need to turn the built-in LED on
  // colour_sensor.drvOn();         // Unomment this if you want to use the LED on the sensor to find the colour of an object that isn't already illuminated or you're not using an external light source
  colour_sensor.startMeasurement(); // Begin a measurement

  bool rdy = false; // We're making a boolean value to check when the sensor is ready

  // While the sensor is not ready, we'll just wait.
  while (!rdy)
  {
    delay(5);
    rdy = colour_sensor.dataReady();
  }

  // colour_sensor.drvOff(); // Unomment this if you want to use the LED on the sensor to find the colour of an object that isn't already illuminated or you're not using an external light source

  // Read the values!
  colour_sensor.readCalibratedValues(sensor_values);

  //Printing the timestamp 
  Serial.print((double)micros() * 1e-6, 6);

  // Then the dominant colour of the object
  Serial.print(",Colour:");
  Serial.print(predict_colour(sensor_values));

  // Then the raw readings for violet, blue, green, yellow, orange, and red and end the line to start another on the next loop with println
  Serial.print(",R:");
  Serial.print(sensor_values[AS726x_RED]);
  Serial.print(",O:");
  Serial.print(sensor_values[AS726x_ORANGE]);
  Serial.print(",Y:");
  Serial.print(sensor_values[AS726x_YELLOW]);
  Serial.print(",G:");
  Serial.print(sensor_values[AS726x_GREEN]);
  Serial.print(",B:");
  Serial.print(sensor_values[AS726x_BLUE]);
  Serial.print(",V:");
  Serial.println(sensor_values[AS726x_VIOLET]);

  //Writing to the file
  file.print((double)micros() * 1e-6, 6); //Writing the timestamp of the reading to the file
  file.print(",");
  file.print(predict_colour(sensor_values)); //Writing the dominant colour to the file
  file.print(",");

  //Writing the values of the colour readings to the file
  file.print(sensor_values[AS726x_RED]);
  file.print(",");
  file.print(sensor_values[AS726x_ORANGE]);
  file.print(",");
  file.print(sensor_values[AS726x_YELLOW]);
  file.print(",");
  file.print(sensor_values[AS726x_GREEN]);
  file.print(",");
  file.print(sensor_values[AS726x_BLUE]);
  file.print(",");
  file.print(sensor_values[AS726x_VIOLET]);
  file.println();

  file.close();

  delay(10); // Delay for data streamer
}
