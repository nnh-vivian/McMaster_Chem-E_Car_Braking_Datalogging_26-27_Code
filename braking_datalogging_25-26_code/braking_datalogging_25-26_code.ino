// McMaster Chem-E Car Team
// Braking Datalogging Code - 26/27

/*
Insert a description here! 
- main notes: we're using Adafruit Feather RP2040 Adalogger + mention the colour sensor model we are using + any additional hardware for the setup
- describe the kind of data we are getting from our setup (ie. time and ROYGBV channel readings)
- note that it is currently appending to the same csv everytime! so braking will have to like... delete the info off the csv if they want to clear it
  (maybe we should talk to them more and see if this is what they want.........)

Tazmeen To Do:
- write description
- update the file name + folder on github to be 2026-2027
- maybe clean up the part where we write the commas and sensor readings? i think we could use a loop of some sort to make it look cleaner or like a helper
  function :) it would look nicer imo
- decide: ambient mode or no? do we want to use built in LED? later on we might not use the breakout board for the colour sensor...
  (you can design your own perhaps!)
- look into classical machine learning techniques (ideally something where we don't need to label the data because i (Vivian) am lazy...) like clustering to see
  if we can categorize colours based on some training data in diff lighting conditions of the reaction :)
- maybe consider adding some error checking in case the file is not opening? or sd card removed? (uhhh tbh idk if we will really encounter this but just to be safe)
- pink, green, orange machine learning
*/

// Included libraries
#include <Wire.h>
#include "Adafruit_AS726x.h"

// UPDATED: We use SDFat (not Arduino's standard SD library)
#include <SPI.h>
#include "SdFat.h"

// SD card configs (so it's easier to update the pin when we are developing)
#define SD_CS_PIN 23      
#define SD_CLOCK_SPEED SD_SCK_MHZ(16)

// Data logging configs (easier to update while we are developing!)
#define BAUD_RATE 115200
#define LOG_FILE_NAME "colourSensorData.csv"

// Colour sensor
Adafruit_AS726x colour_sensor;
float sensor_values[AS726x_NUM_CHANNELS]; 

// SD card
SdFat SD; //UPDATED: made object for our library
FsFile file;
SdSpiConfig config(SD_CS_PIN, DEDICATED_SPI, SD_CLOCK_SPEED, &SPI); //SPI1 if using RP2040, SPI if arduino

// TO DO: maybe we will update this algorithm using machine learning techniques.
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
  Serial.begin(BAUD_RATE); // Start serial communication (adjust baud rate as needed)

  // Begin and make sure we can talk to the sensor
  if (!colour_sensor.begin())
  {
    Serial.println("Could not connect to sensor! Please check your wiring :()");
    while (1);
  }

  // // Make sure we can talk to SD card!
  // if (!SD.begin(config))
  // {
  //     Serial.println("SD card initialization failed!");
  //     while (1);
  // }

  // // Opening the CSV file to be able to write to it
  // file = SD.open(LOG_FILE_NAME, FILE_WRITE);
  // // TODO: Maybe error check if we can open file here.
  // file.println("TIME,PREDICTED COLOUR,RED,ORANGE,YELLOW,GREEN,BLUE,VIOLET");
  // file.close();
}

void loop()
{
  // Not sure if this is important, maybe delete this later if it's not necessary - not necessary!
  // uint8_t temp = colour_sensor.readTemperature(); // Read the device temperature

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
  double timestamp = (double)micros() * 1e-6;
  Serial.print(timestamp, 6);

  // Then the dominant colour of the object
  Serial.print(",Colour:");
  String prediction = predict_colour(sensor_values);
  Serial.print(prediction);

  // Then the calibrated spectral readings for violet, blue, green, yellow, orange, and red and end the line to start another on the next loop with println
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

  // //Writing to the file
  // file = SD.open(LOG_FILE_NAME, FILE_WRITE);
  // file.print(timestamp, 6); //Writing the timestamp of the reading to the file
  // file.print(",");
  // file.print(prediction); //Writing the dominant colour to the file
  // file.print(",");

  // //Writing the values of the colour readings to the file
  // file.print(sensor_values[AS726x_RED]);
  // file.print(",");
  // file.print(sensor_values[AS726x_ORANGE]);
  // file.print(",");
  // file.print(sensor_values[AS726x_YELLOW]);
  // file.print(",");
  // file.print(sensor_values[AS726x_GREEN]);
  // file.print(",");
  // file.print(sensor_values[AS726x_BLUE]);
  // file.print(",");
  // file.print(sensor_values[AS726x_VIOLET]);
  // file.println();

  // file.close();

  delay(10); // Delay for data streamer
}
