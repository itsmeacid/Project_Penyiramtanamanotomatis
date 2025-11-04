

int sensorTanah = A0;   
int relayPompa = 7;     

int nilaiSensor;
int batasKering = 600;  
int batasBasah  = 400;  
int hysteresis  = 30;

void setup() {
  Serial.begin(9600);          
  pinMode(sensorTanah, INPUT);
  pinMode(relayPompa, OUTPUT);
  digitalWrite(relayPompa, HIGH); 
  Serial.println("Arduino siap!");
}

void loop() {
  
  int total = 0;
  for(int i = 0; i < 5; i++) {
    total += analogRead(sensorTanah);
    delay(10);
  }
  nilaiSensor = total / 5;

  
  String statusPompa;
  String statusTanah;

  if (nilaiSensor > batasKering + hysteresis) {
    digitalWrite(relayPompa, LOW); 
    statusPompa = "HIDUP 💧";
    statusTanah = "KERING";
  } else if (nilaiSensor < batasBasah - hysteresis) {
    digitalWrite(relayPompa, HIGH); 
    statusPompa = "MATI 🌱";
    statusTanah = "BASAH";
  } else {
    // Pertahankan status pompa sebelumnya
    statusPompa = digitalRead(relayPompa) == LOW ? "HIDUP 💧" : "MATI 🌱";
    statusTanah = "SEDANG ⏳";
  }

  
  Serial.print("DATA:");
  Serial.print(nilaiSensor);
  Serial.print(",");
  Serial.println(statusPompa);

  
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if(cmd == "HIDUP") {
      digitalWrite(relayPompa, LOW);
      Serial.println("💡 Pompa hidup (manual)");
    } else if(cmd == "MATI") {
      digitalWrite(relayPompa, HIGH);
      Serial.println("💡 Pompa mati (manual)");
    }
  }

  delay(1000);
}
