#include <Arduino.h>

const short echo_pin = 10;
const short trig_pin = 11;
const short buzzer_pin = 2;
const short led_pin = 6;

unsigned long last_time_serial = 0;
unsigned long last_time = 0;
bool is_low_distance = false;

long dis = -1;

long getDuration()
{
  digitalWrite(trig_pin, LOW);
  delayMicroseconds(40);
  digitalWrite(trig_pin, HIGH);
  delayMicroseconds(20);
  digitalWrite(trig_pin, LOW);

  long dur = pulseIn(echo_pin, HIGH, 40000);

  if (dur == 0)
  {
    return -1;
  }

  return (dur * 0.034) / 2;
}

void setup()
{
  Serial.begin(9600);
  pinMode(led_pin, OUTPUT);
  pinMode(buzzer_pin, OUTPUT);
  pinMode(trig_pin, OUTPUT);
  pinMode(echo_pin, INPUT);
}

void loop()
{
  unsigned long cur_time = millis();

  if (cur_time - last_time_serial >= 500)
  {
    last_time_serial = cur_time;

    dis = getDuration();

    if (dis == -1)
    {
      Serial.println("Error: No Echo (Sensor Timeout)");
    }
    else if (dis <= 2)
    {
      Serial.println("Error: Object Too Close (<= 2 cm)");
    }
    else
    {
      Serial.print("Distance: ");
      Serial.print(dis);
      Serial.println(" cm");
    }
  }

  if (dis > 2 && dis < 45)
  {
    if (!is_low_distance)
    {
      // Запам'ятовуємо момент, коли вперше нахилилися
      is_low_distance = true;
      last_time = cur_time;
    }
    else if (cur_time - last_time >= 3000)
    {
      // Якщо сидимо нахиленими понад 3 секунди поспіль — вмикаємо сигнал
      tone(buzzer_pin, 1500);
      digitalWrite(led_pin, HIGH);
    }
  }
  else if (dis >= 45)
  {
    // Спина випрямлена — скидаємо таймер і вимикаємо сигнал
    is_low_distance = false;
    noTone(buzzer_pin);
    digitalWrite(led_pin, LOW);
  }
}
