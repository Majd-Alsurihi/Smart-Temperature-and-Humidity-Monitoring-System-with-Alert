#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

/* =======================
Pin Definitions
======================= */
#define DHTPIN 2
#define DHTTYPE DHT11

#define RED_LED 8
#define GREEN_LED 9
#define BUZZER 10

/* =======================
System Constants
======================= */
#define THRESHOLD_TEMP 30.0 // Alert threshold in °C
#define READ_INTERVAL 2000  // 2 seconds (DHT11 safe rate)

/* =======================
Object Initialization
======================= */
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

/* =======================
Function Prototypes
======================= */
void checkAlert(float temperature);

/* =======================
Setup Function
======================= */
void setup()
{
    Serial.begin(9600);

    pinMode(RED_LED, OUTPUT);
    pinMode(GREEN_LED, OUTPUT);
    pinMode(BUZZER, OUTPUT);

    digitalWrite(GREEN_LED, HIGH); // Normal state on startup
    digitalWrite(RED_LED, LOW);

    dht.begin();

    lcd.init();
    lcd.backlight();
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Initializing...");
    lcd.setCursor(0, 1);
    lcd.print("Please wait");

    Serial.println("Smart Temp & Humidity Monitor");
    Serial.println("System Initializing...");

    delay(2000);
    lcd.clear();
}

/* =======================
Main Loop
======================= */
void loop()
{
    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature(); // Celsius

    // Sensor error handling
    if (isnan(humidity) || isnan(temperature))
    {
        Serial.println("Failed to read from DHT sensor!");

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Sensor Error!");
        lcd.setCursor(0, 1);
        lcd.print("Check DHT11");

        digitalWrite(RED_LED, HIGH);
        digitalWrite(GREEN_LED, LOW);
        noTone(BUZZER);

        delay(READ_INTERVAL);
        return;
    }

    // Serial output (logging / debugging)
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.print(" °C  |  Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    // LCD Display
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperature, 1);
    lcd.print((char)223); // Degree symbol
    lcd.print("C");

    lcd.setCursor(0, 1);
    lcd.print("Hum:  ");
    lcd.print(humidity, 0);
    lcd.print("%");

    // Alert Logic
    checkAlert(temperature);

    delay(READ_INTERVAL);
}

/* =======================
Alert Check Function
======================= */
void checkAlert(float temperature)
{
    if (temperature > THRESHOLD_TEMP)
    {
        digitalWrite(RED_LED, HIGH);
        digitalWrite(GREEN_LED, LOW);
        tone(BUZZER, 1000); // 1 kHz warning tone

        lcd.setCursor(10, 0);
        lcd.print("ALRT");
    }
    else
    {
        digitalWrite(RED_LED, LOW);
        digitalWrite(GREEN_LED, HIGH);
        noTone(BUZZER);
    }
}
