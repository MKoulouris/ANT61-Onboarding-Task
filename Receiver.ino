int pos;
String expression;
float result;
bool hasError = false;
const String allowedChars = "0123456789.+-*/^()sqrt";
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
        if (pos != expression.length() || !isfinite(result))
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
    }
}

float ParseFactor()
{
    bool isSQRT = false;

    if (pos >= expression.length())
    {
        hasError = true;
        return 0;
    }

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
            if (pos >= expression.length() || expression[pos] != '(')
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
        if (pos >= expression.length() || !isDigit(expression[pos]))
        {
            hasError = true;
            return 0;
        }

        while (pos < expression.length() && isDigit(expression[pos]))
        {
            number += (expression[pos] - '0') * decimalPlace;
            decimalPlace /= 10;
            pos++;
        }
    }

    if (!isfinite(number))
    {
        hasError = true;
        return 0;
    }
    return number;
}

// Power has higher precedence than multiplication and division.
// A chain such as 2^3^2 is evaluated as 2^(3^2).
float ParsePower()
{
    float result = ParseFactor();
    if (pos < expression.length() && expression[pos] == '^')
    {
        pos++;
        float exponent = ParsePower();
        if (hasError || (result == 0 && exponent <= 0) ||
            (result < 0 && floor(exponent) != exponent))
        {
            hasError = true;
            return 0;
        }
        result = pow(result, exponent);
        if (!isfinite(result))
        {
            hasError = true;
            return 0;
        }
    }
    return result;
}

float ParseTerm()
{
    float result = ParsePower();
    while (pos < expression.length())
    {
        char op = expression[pos];
        if (op != '*' && op != '/')
        {
            break;
        }
        pos++;
        float nextNumber = ParsePower();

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