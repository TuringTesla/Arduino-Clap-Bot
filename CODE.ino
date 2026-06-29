#define MicAO 8
int clap = 0;
long lastClap = 0;
const int CLAP_TIMEOUT = 1000;
const int DEBOUNCE = 150;
bool motorRunning = false;

void setup() {
  pinMode(MicAO, INPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  Serial.begin(9600);
}

void runMotor(int in1, int in2, int in3, int in4) {
  motorRunning = true;
  digitalWrite(4, in1);
  digitalWrite(5, in2);
  digitalWrite(6, in3);
  digitalWrite(7, in4);
  delay(2000);
  digitalWrite(4, LOW);
  digitalWrite(5, LOW);
  digitalWrite(6, LOW);
  digitalWrite(7, LOW);
  delay(500); // extra wait after stop before listening again
  motorRunning = false;
  clap = 0; // clear any noise picked up during motor run
}

void loop() {
  if (!motorRunning && digitalRead(MicAO) == LOW && millis() - lastClap > DEBOUNCE) {
    while (digitalRead(MicAO) == LOW);
    clap++;
    lastClap = millis();
  }

  if (!motorRunning && clap > 0 && millis() - lastClap >= CLAP_TIMEOUT) {
    Serial.print("Claps: ");
    Serial.println(clap);

    if (clap == 1) runMotor(HIGH, LOW, HIGH, LOW); // forward
    if (clap == 2) runMotor(LOW, HIGH, LOW, HIGH); // reverse
    if (clap == 3) runMotor(HIGH, LOW, LOW, HIGH); // right
    if (clap == 4) runMotor(LOW, HIGH, HIGH, LOW); // left

    clap = 0;
  }
}