
// Arduino A: sends a fixed expression and displays the returned result on an LCD.
#include <LiquidCrystal.h>

// LCD connections: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

// Expression to send and variables used to track the response.
String expression = "-sqrt(2+4.25*8)";
String response;

unsigned long startTime;
bool responseReceived = false;
bool responseTimedOut = false;

// Initialize UART and the 16x2 LCD.
void setup()
{
    Serial.begin(9600);

    lcd.begin(16, 2);
    lcd.clear();
}

void loop()
{
    // Display the expression
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(expression);

    // Send expression to Arduino B
    Serial.println(expression);

    // Clear the previous response and start the two-second timeout.
    startTime = millis();
    response = "";
    responseReceived = false;
    responseTimedOut = false;

    // Wait up to 2 seconds for a complete response (newline)
    while (millis() - startTime < 2000)
    {
        if (Serial.available() > 0)
        {
            char c = Serial.read();
            if (c == '\n')
            {
                response.trim();
                responseReceived = true;
                break;
            }
            if (response.length() < 63)
            {
                response += c;
            }
        }
    }

    // Show a timeout if Arduino B did not send a complete response.
    if (!responseReceived)
    {
        responseTimedOut = true;
        response = "";
    }

    // Display the result on the LCD
    lcd.setCursor(0, 1);

    if (responseTimedOut)
    {
        lcd.print("Timeout!");
    }
    else
    {
        lcd.print(response.substring(0, 16));
    }

    // No Serial.println here: it would send debug text to Arduino B.
    delay(2000);
}
