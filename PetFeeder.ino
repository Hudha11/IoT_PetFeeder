#include <Servo.h>

//ambil template_id, device_id dan token dari aplikasi blynk
#define BLYNK_TEMPLATE_ID "TMPL6W6AmF4pE"
#define BLYNK_TEMPLATE_NAME "Pet Feeder"
#define BLYNK_AUTH_TOKEN "Kr5r1k1khB-bQQDYhEyEblHSKmAMwNLD"

//include library Blynk
#include <BlynkSimpleEsp8266.h>

// buat sebuah object untuk servo
Servo myservo;

//buat sebuah variabel untuk menampung datastream StatusPakan
int StatusPakan;

void setup() {
  // pin yang digunakan untuk servo = D4 = 2
  myservo.attach(2);

  // posisi servo awal
  myservo.write(0); 

  Serial.begin(115200);

  //koneksi ke wifi
  WiFi.begin("Villa Bersama", "tanyajarot");
  //uji wifi
  while(WiFi.status() != WL_CONNECTED)
  {
    Serial.print(".");
    delay(500);
  }

  Serial.println("WiFi Terkoneksi");

  //apabila terkoneksi, koneksikan perangkat ke Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, "Villa Bersama", "tanyajarot");

  Serial.println("Blynk Terkoneksi");

}

void BeriPakan () {
  // proses perputaran t4 pakan secara halus
  for (int posisi = 0; posisi<=180; posisi++)
  {
    //set posisi servo berdasarkan variabel posisi
    myservo.write(posisi);
    delay(10);
  }

  //proses perputaran t4 pakan kembal keposisi awal
  for (int posisi = 180; posisi>=0; posisi--)
  {
    myservo.write(posisi);
    delay(10);
  }
}

void loop() {
  //jalankan aplikasi blynk dari NodeMCU
  Blynk.run();

  //tampilkan StatusPakan di serial monitor
  Serial.println("Status pakan: " + String(StatusPakan));

  //jika StatusPakan = 1 maka beri pakan
  if (StatusPakan == 1) {
    //panggil void BeriPakan, 1 siklus perputaran sampai kembali ke posisi awal
    BeriPakan();
    //kembalikan Status Pakan menjadi 0 setelah diberi pakan
    Blynk.virtualWrite(V0, 0);
    StatusPakan = 0;
    delay(2000);
  }
}

//baca datastream StatusPakan
BLYNK_WRITE(V0) {
  //baca datastream kemudian tampung kedalam variabel StatusPakan
  StatusPakan = param.asInt();
}
