String expression = "-sqrt(2+4.25*8)";
String response;

unsigned long startTime;

void setup()
{
    Serial.begin(9600);
}

void loop()
{
    // Send expression to Arduino B
    Serial.println(expression);

    startTime = millis();

    // Wait up to 2 seconds for a response
    while (Serial.available() == 0 && millis() - startTime < 2000)
    {
    }

    if (Serial.available() > 0)
    {
        response = Serial.readStringUntil('\n');
        response.trim();
      	Serial.println("Result: "+response);
    }
    else
    {
        Serial.println("Error! No response received");
    }

    delay(2000);
}