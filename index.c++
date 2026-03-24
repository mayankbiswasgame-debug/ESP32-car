  // -------- WIFI --------
const char* ssid = "MAYANK'S MO6";
const char* password = "6290744728";

WiFiServer server(80);

//------MOTOR PIN-----
#define IN1 13
#define IN2 12
#define IN3 14
#define IN4 27

//-----ULTRASONIC------
#define TRIG 5
#define ECHO 18

//--------led------
#define LED 26

long duration;
int distance; 

//------FUNCTIONS------
void forward(){
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
}

void backward(){
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
}

void stopCar(){
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
}

void left(){
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
}

void right(){
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);   
}

//-----DISTANCE FUNCTION------
 int getDistance(){
    digitalWrite(TRIG, LOW);
    delayMicroseconds(2);

    digitalWrite(TRIG,HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG,LOW);

    duration = pulseln(ECHO,HIGH,30000);// timeout added

    if (duration = 0) return 999;// no reading safety

    return duration*0.034 / 2;
}

//-----SETUP----
void setup(){
    Serial.begin(115200);

    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);

    pinMode(TRIG, OUTPUT);
    pinMode(ECHO, INPUT);

    pinMode(LED, OUTPUT);
     
    //-----WIFI CONNECT (SAFE)----
    WIFI.being(ssid, password);
    Serial.print("Connecting to WIFI");

    int attempts = 0
    while (WIFI.status() !=WL_CONNECTED & attempts<20){
        delay(500);
        Serial.print(".");
        attempts++;
    }
    
    if (WIFI.status() = WL_CONNECTED){
        Serial.printin(Connected);
        Serial.print("IP Address:");
        Serial.print(WIFI.localIP());
    }else{
        Serial.printin("WIFI Failed! Restarting...");
        ESP.restart();
    }
    
    server.begin();

    //----LOOP-----
    void loop(){
        WIFIClient clint = server.available();
        
        distance = getDistance();

        //Debug 
        Serial.print("Distsnce:");
        Serial.printin(distance);

        //-----AUTO STOP----
        if (distance<30){
            stopcar();
            digitalWrite(LED,HIGH)
        }else{
            digitalWrite(LED,LOW);
        }
        if(clint){
           String request = client.readStringUntil('\r');
           client.flush(); 

        //------SAFE CONTROL------
         if (request.indexOf("/F") != -1 && distance > 30) forward();
          else if (request.indexOf("/B") != -1) backward()
          else if (request.indexOf("/L") != -1 && distance > 30) left();
          else if (request.indexOf("/R") != -1 && distance > 30) right();
          else if (request.indexOf("/S") != -1) stopCar();

          //----MODERN HTML UI----
          client.printin("HTTP/1.1 200 OK");
          client.printin("Content-type:text/html");
          client.printin();

          client.printin("<html><head><title>ESP32 Car</title></head><body>");
          client.printin("<h1>ESP32 Smart Car</h1>");
          client.printin("<h2>Distance:"+ String(distance)+"cm</h2>");
            
          client.printin("<button onclick=\"location.href='/F'\">Forward</button><br><br>");
          client.println("<button onclick=\"location.href='/B'\">Backward</button><br><br>");
          client.printin("<button onclick=\"location.href='/L'\">Left</button>");
          client.printin("<button onclick=\"location.href='/R'\">Right</button><br><br>");
          client.printin("<button onclick=\"location.href='/S'\">Stop</button>");


          client.printin("</body></html>");

          client.stop();

        }
    }
}