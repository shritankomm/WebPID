// BalanceLab — classroom draft for Arduino Uno/Nano + MPU6050 + DRV8833.
// Motor output is intentionally disabled until the teacher verifies the exact
// board, driver, motor ratings, IMU mounting, polarity, and safety procedures.
#include <Wire.h>
#include <math.h>

// STUDENT TUNING ZONE — edit ONLY these three values.
// Teacher supplies a bench-validated starting set; 0 is a disabled placeholder.
float Kp = 0.0f;   // present pitch error (PWM / radian)
float Ki = 0.0f;   // accumulated error (PWM / radian-second)
float Kd = 0.0f;   // angular rate damping (PWM / (radian/second))

// TEACHER-ONLY CONFIGURATION — do not change during the student activity.
constexpr bool MOTOR_OUTPUT_ENABLED = false;
constexpr int PWM_LIMIT = 60;       // provisional capped command; validate first
constexpr byte L1=5, L2=6, R1=9, R2=10;
constexpr byte IMU=0x68;
constexpr float DT=0.005f, FALL=0.35f, ARM_ANGLE=0.07f;
constexpr float PI_F=3.14159265f;
float pitch=0, gyroBias=0, zeroPitch=0, sum=0;
bool armed=false, ready=false;
uint32_t nextTick=0, lastLog=0;

bool readIMU(float& accelAngle,float& gyroRate) {
  Wire.beginTransmission(IMU); Wire.write(0x3B);
  if(Wire.endTransmission(false)!=0) return false;
  if(Wire.requestFrom(IMU,(byte)14)!=(byte)14) return false;
  int16_t a[7];
  for(byte i=0;i<7;i++) a[i]=(int16_t)((uint16_t)Wire.read()<<8 | (uint16_t)Wire.read());
  // Assumes an upright sensor with Z along vertical and +X forward; verify axes.
  accelAngle=atan2f(-(float)a[0], (float)a[2]);
  gyroRate=((float)a[5]/131.0f)*(PI_F/180.0f);
  return isfinite(accelAngle)&&isfinite(gyroRate);
}
void zeroMotors() {
  analogWrite(L1,0); analogWrite(L2,0); analogWrite(R1,0); analogWrite(R2,0);
}
void stopAndDisarm() {armed=false;sum=0;zeroMotors();}
void motorPair(byte a,byte b,int command){
  analogWrite(a,0);analogWrite(b,0);
  if(command>0) analogWrite(a,command);
  else if(command<0) analogWrite(b,-command);
}
void driveWheels(int command){
  // Mirrored motor mounting assumes opposite electrical signs.
  // With wheels lifted, verify positive command moves axle toward forward lean.
  if(!MOTOR_OUTPUT_ENABLED || !armed){zeroMotors();return;}
  motorPair(L1,L2,command);motorPair(R1,R2,-command);
}
void setup(){
  pinMode(L1,OUTPUT);pinMode(L2,OUTPUT);pinMode(R1,OUTPUT);pinMode(R2,OUTPUT);
  zeroMotors();Serial.begin(115200);Wire.begin();
#if defined(WIRE_HAS_TIMEOUT)
  Wire.setWireTimeout(3000,true);
#endif
  Wire.beginTransmission(IMU);Wire.write(0x6B);Wire.write(0);
  if(Wire.endTransmission()!=0) return;
  delay(100);
  float a=0,g=0;double z=0,b=0;
  // Teacher holds stationary upright with motor supply disconnected.
  for(int i=0;i<200;i++){if(!readIMU(a,g))return;z+=a;b+=g;delay(5);}
  zeroPitch=z/200.0;gyroBias=b/200.0;pitch=0;
  ready=true;nextTick=micros();
}
void loop(){
  if(!ready){stopAndDisarm();return;}
  if(Serial.available()){
    char c=Serial.read();
    if(c=='s')stopAndDisarm();
    if(c=='a' && MOTOR_OUTPUT_ENABLED && fabsf(pitch)<ARM_ANGLE){sum=0;armed=true;}
  }
  uint32_t now=micros();
  if((int32_t)(now-nextTick)<0)return;
  if((int32_t)(now-nextTick)>10000){stopAndDisarm();nextTick=now+5000;return;}
  nextTick+=5000;
  float a,g;
  if(!readIMU(a,g)){stopAndDisarm();return;}
  g-=gyroBias;
  pitch=0.98f*(pitch+g*DT)+0.02f*(a-zeroPitch);
  if(!isfinite(pitch)||fabsf(pitch)>FALL){stopAndDisarm();return;}

  // PID LOOP — observe but do not change.
  float error=0.0f-pitch;                 // target upright = 0 rad
  float P=Kp*error;
  float nextSum=constrain(sum+error*DT,-0.2f,0.2f);
  float D=-Kd*g;                          // damp measured angular motion
  float raw=-(P+Ki*nextSum+D);             // positive drives toward lean
  if(fabsf(raw)<PWM_LIMIT || raw*error>0) sum=nextSum;
  float I=Ki*sum;
  int command=(int)constrain(-(P+I+D),-(float)PWM_LIMIT,(float)PWM_LIMIT);
  driveWheels(command);
  if(millis()-lastLog>=100){lastLog=millis();
    // Plot pitch and command on Serial Plotter; physical motor command is zero
    // when unarmed or disabled. Units differ from simulation force.
    Serial.print("pitch_deg:");Serial.print(pitch*180.0f/PI_F);
    Serial.print("\tsetpoint_deg:0\tpwm:");Serial.println(armed&&MOTOR_OUTPUT_ENABLED?command:0);
  }
}
