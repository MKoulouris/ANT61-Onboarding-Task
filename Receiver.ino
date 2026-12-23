int pos;
String expression;
float result;
bool hasError = false;
const String allowedChars = "0123456789.+-*/()sqrt";
bool start = false;
void setup()
{
    Serial.begin(9600);
}

void loop()
{
    hasError = false;
    if (Serial.available() > 0)
    {
        expression = Serial.readStringUntil('\n');
        expression.trim();
        if (!validateCharacters())
        {
            hasError = true;
        }
        pos = 0;

        result = parseExpression();
        if (pos != expression.length())
        {
            hasError = true;
        }

        if (hasError)
        {
            Serial.println("ERROR! Invalid expression.");
        }
        else
        {
            Serial.println(result);
        }
        start = false;
        delay(1000);
    }
}

float ParseFactor()
{
    bool isSQRT = false;

    if (expression[pos] == '-')
    {
        pos++;
        return -ParseFactor();
    }

    if (expression[pos] == 's')
    {
        String test = expression.substring(pos, pos + 4);
        if (test == "sqrt")
        {
            pos += 4;
            if (expression[pos] != '(')
            {
                hasError = true;
                return 0;
            }
            isSQRT = true;
        }
        else
        {
            hasError = true;
            return 0;
        }
    }

    if (expression[pos] == '(')
    {
        pos++;

        float result = parseExpression();

        if (pos < expression.length() && expression[pos] == ')')
        {
            pos++;
        }
        else
        {
            hasError = true;
            return 0;
        }

        if (isSQRT)
        {
            if (result < 0)
            {
                hasError = true;
                return 0;
            }
            return sqrt(result);
        }

        return result;
    }

    float number = 0;

    if (pos >= expression.length() ||
        (!isDigit(expression[pos]) && expression[pos] != '.'))
    {
        hasError = true;
        return 0;
    }

    while (pos < expression.length() && isDigit(expression[pos]))
    {
        number = number * 10 + (expression[pos] - '0');
        pos++;
    }

    if (pos < expression.length() && expression[pos] == '.')
    {
        float decimalPlace = 0.1;
        pos++;

        while (pos < expression.length() && isDigit(expression[pos]))
        {
            number += (expression[pos] - '0') * decimalPlace;
            decimalPlace /= 10;
            pos++;
        }
    }

    return number;
}

float ParseTerm()
{
    float result = ParseFactor();
    while (pos < expression.length())
    {
        char op = expression[pos];
        if (op != '*' && op != '/')
        {
            break;
        }
        pos++;
        float nextNumber = ParseFactor();

        if (op == '*')
        {
            result *= nextNumber;
        }
        else
        {
            if (nextNumber == 0)
            {
                hasError = true;
                return 0;
            }
            result /= nextNumber;
        }
    }
    return result;
}

float parseExpression()
{
    float result = ParseTerm();
    while (pos < expression.length())
    {
        char op = expression[pos];
        if (op != '+' && op != '-')
        {
            break;
        }
        pos++;
        float nextNumber = ParseTerm();
        if (op == '+')
        {
            result += nextNumber;
        }
        else
        {
            result -= nextNumber;
        }
    }
    return result;
}

bool validateCharacters()
{
    for (int i = 0; i < expression.length(); i++)
    {
        if (allowedChars.indexOf(expression[i]) == -1)
        {
            return false;
        }
    }

    return true;
}