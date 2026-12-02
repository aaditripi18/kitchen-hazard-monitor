#define MOTOR_PIN 23

// Initialize motor pin
void myDCMotor_initialise()
{
    pinMode(MOTOR_PIN, OUTPUT);
}

// Control motor using string command
void controlMotor(String state)
{
    state.toLowerCase();

    if (state == "on")
    {
        digitalWrite(MOTOR_PIN, HIGH);
    }
    else if (state == "off")
    {
        digitalWrite(MOTOR_PIN, LOW);
    }
}
