

/*//C:\Users\student\Documents\GitHub\TT_Driver_V1\.pio\libdeps\bluepill_f103c8\Simple FOC\src\drivers\hardware_specific\stm32
// Modify line 128*/


#include <SimpleFOC.h>

// BLDCMotor(pole pair number);
BLDCMotor motor = BLDCMotor(11); //GBM4108
//BLDCMotor motor = BLDCMotor(7); //GM2804

// BLDCDriver3PWM(pwmA, pwmB, pwmC, Enable(optional));

BLDCDriver3PWM driver = BLDCDriver3PWM(PB6, PB7, PB8, PB9);

// instantiate the commander
Commander command = Commander(Serial);
void doTarget(char* cmd) { command.scalar(&motor.target, cmd); }
void doLimit(char* cmd) { command.scalar(&motor.voltage_limit, cmd); }

void setup() {

  // use monitoring with serial 
  Serial.begin(115200);
  // enable more verbose output for debugging
  // comment out if not needed
  SimpleFOCDebug::enable(&Serial);

  // driver config
  // power supply voltage [V]
  //For the GM2804 I would start at 12
  driver.voltage_power_supply = 16; //set your power supply voltage;
  
  // limit the maximal dc voltage the driver can set
  //For the GM2804 I would start at 12
  driver.voltage_limit = 16; //set your voltage limit; Usually half of power supply voltage is a good 
  if(!driver.init()){
    Serial.println("Driver init failed!");
    return;
  }
  // link the motor and the driver
  motor.linkDriver(&driver);

  // limiting motor movements
  // start very low for high resistance motors
  // current = voltage / resistance, so try to be well under 1Amp
  //For the GM2804 I would start at 8
  motor.voltage_limit = 12; //set your voltage limit in volts;   // [V]
 
  // open loop control config
  motor.controller = MotionControlType::velocity_openloop;

  // init motor hardware
  if(!motor.init()){
    Serial.println("Motor init failed!");
    return;
  }

  // set the target velocity [rad/s]
  motor.target = 6.28; // one rotation per second

  // add target command T
  command.add('T', doTarget, "target velocity");
  command.add('L', doLimit, "voltage limit");

  Serial.println("Motor ready!");
  Serial.println("Set target velocity [rad/s]");
  _delay(1000);
}

void loop() {

  // loop FOC algorithm, should be called as 
  // frequently as possible for best 
  // performance (e.g. 1kHz+)
  motor.loopFOC();

  // open loop velocity movement
  motor.move();

  // user communication
  command.run();
}