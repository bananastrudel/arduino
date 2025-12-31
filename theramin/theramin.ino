#define TRIG_PIN 9
#define ECHO_PIN 10
#define BUZZER_PIN 3

long duration;
int distance;
int frequency;

void setup() {
pinMode(TRIG_PIN, OUTPUT);
pinMode(ECHO_PIN, INPUT);
pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
// Send ultrasonic pulse
digitalWrite(TRIG_PIN, LOW);
delayMicroseconds(2);
digitalWrite(TRIG_PIN, HIGH);
delayMicroseconds(10);
digitalWrite(TRIG_PIN, LOW);

// Read echo
duration = pulseIn(ECHO_PIN, HIGH, 30000); // timeout safety
if (duration == 0) return;

distance = duration * 0.034 / 2; // cm

// Limit usable range
distance = constrain(distance, 5, 50);

// Map distance to pitch
frequency = map(distance, 5, 50, 1200, 200);

tone(BUZZER_PIN, frequency);
delay(20);
}
