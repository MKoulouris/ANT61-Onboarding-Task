// Arduino A: sends a fixed expression and waits for Arduino B to respond.
String expression = "2^";
String response;

unsigned long startTime;
bool responseReceived = false;
bool responseTimedOut = false;

// Set up the UART connection.
void setup()
{
    Serial.begin(9600);
}

// Send the expression, wait for a complete response, and detect timeouts.
void loop()
{
    // Send expression to Arduino B
    Serial.println(expression);

    // Reset the response state and start the two-second timeout.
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

    // Mark a timeout if no newline-terminated response arrived.
    if (!responseReceived)
    {
        responseTimedOut = true;
        response = "";
    }

    // No Serial.println here: it would send debug text to Arduino B.
    delay(2000);
}
