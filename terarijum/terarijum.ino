
#include <Bonezegei_DHT11.h>
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include<Servo.h>

#define POT_PIN A5
#define HEAT_PIN 8
#define SERVO_PIN 6

//param = DHT11 signal pin
Bonezegei_DHT11 dht(7);

LiquidCrystal_I2C lcd(0x27,16,2);  // set the LCD address to 0x27 for a 16 chars and 2 line display

Servo my_servo;

String temperature = "Temperature: ";
String humidity = "Humidity: ";
int servo_start_position = 0;


void setup() 
{
  pinMode(HEAT_PIN, OUTPUT);
  digitalWrite(HEAT_PIN, 0);

  lcd. init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(temperature);
  lcd.setCursor(0, 1);
  lcd.print(humidity);

  dht.begin();

  my_servo.attach(SERVO_PIN);
  my_servo.write(servo_start_position);
}


void loop() 
{  
  if (dht.getData())
  {
    float temp_deg = dht.getTemperature(); //temperature in celsius
    float hum = dht.getHumidity(); // humidity
    print_on_lcd((int)temp_deg, (int)hum);

    //check humidity 
    if (hum < 60.0)
    {
      for(int i = 0; i < 3; i++)
      {
        press_servo();
      }
    }

    //check temperature
    if (temp_deg < 20.0)
    {
      digitalWrite(HEAT_PIN, 1);
    }
    else if (temp_deg > 30.0)
    {
      digitalWrite(HEAT_PIN, 0);
    }
  }
}


void press_servo()
{
  my_servo.write(servo_start_position + 70);
  delay(200);
  my_servo.write(servo_start_position);
  delay(200);
}


void print_on_lcd(int t, int h)
{
  lcd.setCursor(temperature.length() + 1, 0); 
  lcd.print(t);
  lcd.setCursor(humidity.length() + 1, 1);
  lcd.print(h);
}

