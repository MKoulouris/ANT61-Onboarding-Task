// Arduino B: receives expressions over UART, evaluates them, and returns a result or error.
// Parser state and accepted input characters.
int pos;
String expression;
float result;
bool hasError = false;
const String allowedChars = "0123456789.+-*/^()sqrt";  //accepted characters alphabet
// Initialize UART communication with Arduino A.
void setup() {
  Serial.begin(9600);
}

// Read one newline-terminated expression, validate it, and send the response.
void loop() {
  hasError = false;
  if (Serial.available() > 0) {
    expression = Serial.readStringUntil('\n');
    expression.trim();
    pos = 0;

    // Reject unsupported characters before evaluating the expression.
    if (!validateCharacters()) {
      hasError = true;
    } else {
      result = parseExpression();
      //Check whetehr the expression is valuid and has been properly evaluated
      if (pos != expression.length() || !isfinite(result)) {
        hasError = true;
      }
    }

    // Return an error, or format numerical results with up to six decimal places.
    if (hasError) {
      Serial.println("Error expression");
    } else {
      //Significant figures check
      if (abs(result - round(result)) < 0.001f) {
        Serial.println(result, 0);
      } else {
        Serial.println(result, 6);
      }
    }
  }
}

// Parse individual numbers, unary minus, parentheses, and square roots.
float ParseFactor() {
  bool isSQRT = false;

  if (pos >= expression.length()) {
    hasError = true;
    return 0;
  }

  if (expression[pos] == '-') {
    pos++;
    return -ParseFactor();
  }

  if (expression[pos] == 's') {
    String test = expression.substring(pos, pos + 4);
    if (test == "sqrt") {
      pos += 4;
      if (pos >= expression.length() || expression[pos] != '(') {
        hasError = true;
        return 0;
      }
      isSQRT = true;
    } else {
      hasError = true;
      return 0;
    }
  }

  if (expression[pos] == '(') {
    pos++;

    float result = parseExpression();

    if (pos < expression.length() && expression[pos] == ')') {
      pos++;
    } else {
      hasError = true;
      return 0;
    }

    if (isSQRT) {
      if (result < 0) {
        hasError = true;
        return 0;
      }
      return sqrt(result);
    }

    return result;
  }

  // Read the integer and optional fractional digits of a number.
  float number = 0;

  if (pos >= expression.length() || (!isDigit(expression[pos]) && expression[pos] != '.')) {
    hasError = true;
    return 0;
  }

  while (pos < expression.length() && isDigit(expression[pos])) {
    number = number * 10 + (expression[pos] - '0');
    pos++;
  }

  if (pos < expression.length() && expression[pos] == '.') {
    float decimalPlace = 0.1;
    pos++;
    if (pos >= expression.length() || !isDigit(expression[pos])) {
      hasError = true;
      return 0;
    }

    while (pos < expression.length() && isDigit(expression[pos])) {
      number += (expression[pos] - '0') * decimalPlace;
      decimalPlace /= 10;
      pos++;
    }
  }

  if (!isfinite(number)) {
    hasError = true;
    return 0;
  }
  return number;
}

// Power has higher precedence than multiplication and division.
// A chain such as 2^3^2 is evaluated as 2^(3^2).
float ParsePower() {
  float result = ParseFactor();
  if (pos < expression.length() && expression[pos] == '^') {
    pos++;
    float exponent = ParsePower();
    if (hasError || (result == 0 && exponent <= 0) || (result < 0 && floor(exponent) != exponent)) {
      hasError = true;
      return 0;
    }
    // Evaluate exponentiation and correct small rounding errors near integers.
    float powerResult = pow(result, exponent);

    if (result == floor(result) && exponent == floor(exponent) && abs(powerResult - round(powerResult)) < 0.001f) {
      powerResult = round(powerResult);
    }

    result = powerResult;
    if (!isfinite(result)) {
      hasError = true;
      return 0;
    }
  }
  return result;
}

// Evaluate multiplication and division after higher-precedence powers.
float ParseTerm() {
  float result = ParsePower();
  while (pos < expression.length()) {
    char op = expression[pos];
    if (op != '*' && op != '/') {
      break;
    }
    pos++;
    float nextNumber = ParsePower();

    if (op == '*') {
      result *= nextNumber;
    } else {
      if (nextNumber == 0) {
        hasError = true;
        return 0;
      }
      result /= nextNumber;
    }
  }
  return result;
}

// Evaluate addition and subtraction at the lowest precedence level.
float parseExpression() {
  float result = ParseTerm();
  while (pos < expression.length()) {
    char op = expression[pos];
    if (op != '+' && op != '-') {
      break;
    }
    pos++;
    float nextNumber = ParseTerm();
    if (op == '+') {
      result += nextNumber;
    } else {
      result -= nextNumber;
    }
  }
  return result;
}

// Check that every character belongs to the supported expression alphabet.
bool validateCharacters() {
  for (int i = 0; i < expression.length(); i++) {
    if (allowedChars.indexOf(expression[i]) == -1) {
      return false;
    }
  }

  return true;
}