#include <Bluepad32.h>

const int blueLED = 2;  // replace 2 with the pin you connected your LED to
#define LED1_PIN 2 //testing


//Real
int ENApin = 14;
int IN1pin = 27;
int IN2pin = 26;
int IN3pin = 25;
int IN4pin = 33;
int ENBpin = 32;
int DirectMotorDirPin = 4;  // example, set your wire pin
int DirectMotorPWMPin = 15; // MUST be a PWM-capable pin on ESP32

//Variables to Hold LED States
bool led1State = false;


ControllerPtr myControllers[BP32_MAX_GAMEPADS];


// This callback gets called any time a new gamepad is connected.
// Up to 4 gamepads can be connected at the same time.
void onConnectedController(ControllerPtr ctl) {
  bool foundEmptySlot = false;
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == nullptr) {
      Serial.printf("CALLBACK: Controller is connected, index=%d\n", i);
      // Additionally, you can get certain gamepad properties like:
      // Model, VID, PID, BTAddr, flags, etc.
      ControllerProperties properties = ctl->getProperties();
      Serial.printf("Controller model: %s, VID=0x%04x, PID=0x%04x\n", ctl->getModelName().c_str(), properties.vendor_id, properties.product_id);
      myControllers[i] = ctl;
      foundEmptySlot = true;
      break;
      }
    }

    if (!foundEmptySlot) {
      Serial.println("CALLBACK: Controller connected, but could not found empty slot");
    }
}

void onDisconnectedController(ControllerPtr ctl) {
  bool foundController = false;

  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == ctl) {
      Serial.printf("CALLBACK: Controller disconnected from index=%d\n", i);
      myControllers[i] = nullptr;
      foundController = true;
      break;
    }
  }

    if (!foundController) {
      Serial.println("CALLBACK: Controller disconnected, but not found in myControllers");
    }
}

// ========= SEE CONTROLLER VALUES IN SERIAL MONITOR ========= //

void dumpGamepad(ControllerPtr ctl) {
  Serial.printf(
  "idx=%d, dpad: 0x%02x, buttons: 0x%04x, axis L: %4d, %4d, axis R: %4d, %4d, brake: %4d, throttle: %4d, "
  "misc: 0x%02x, gyro x:%6d y:%6d z:%6d, accel x:%6d y:%6d z:%6d\n",
  ctl->index(),        // Controller Index
  ctl->dpad(),         // D-pad
  ctl->buttons(),      // bitmask of pressed buttons
  ctl->axisX(),        // (-511 - 512) left X Axis
  ctl->axisY(),        // (-511 - 512) left Y axis
  ctl->axisRX(),       // (-511 - 512) right X axis
  ctl->axisRY(),       // (-511 - 512) right Y axis
  ctl->brake(),        // (0 - 1023): brake button
  ctl->throttle(),     // (0 - 1023): throttle (AKA gas) button
  ctl->miscButtons(),  // bitmask of pressed "misc" buttons
  ctl->gyroX(),        // Gyro X
  ctl->gyroY(),        // Gyro Y
  ctl->gyroZ(),        // Gyro Z
  ctl->accelX(),       // Accelerometer X
  ctl->accelY(),       // Accelerometer Y
  ctl->accelZ()        // Accelerometer Z
  );
}

// ========= GAME CONTROLLER ACTIONS SECTION ========= //

void processGamepad(ControllerPtr ctl) {
  // There are different ways to query whether a button is pressed.
  // By query each button individually:
  //  a(), b(), x(), y(), l1(), etc...
 
  //== PS4 X button = 0x0001 ==//
  // X button pressed
  if (ctl->buttons() & 0x0001) {  
      //digitalWrite(blueLED, HIGH);  // turn LED ON
      led1State = true;
      digitalWrite(LED1_PIN, led1State);
  } else {
      //digitalWrite(blueLED, LOW);   // turn LED OFF
      
      led1State = false;
      digitalWrite(LED1_PIN, led1State);
  }

  //== PS4 Square button = 0x0004 ==//
  if (ctl->buttons() == 0x0004) {
    // code for when square button is pushed
  }
  if (ctl->buttons() != 0x0004) {
  // code for when square button is released
  }

  //== PS4 Triangle button = 0x0008 ==//
  if (ctl->buttons() == 0x0008) {
    // code for when triangle button is pushed
    led2State = true;
    digitalWrite(LED2_PIN, led2State);
  }
  if (ctl->buttons() != 0x0008) {
    // code for when triangle button is released
    led2State = false;
    digitalWrite(LED2_PIN, led2State);
  }

  //== PS4 Circle button = 0x0002 ==//
  if (ctl->buttons() == 0x0002) {
    // code for when circle button is pushed
    led3State = true;
    digitalWrite(LED3_PIN, led3State);
  }
  if (ctl->buttons() != 0x0002) {
    // code for when circle button is released
    led3State = false;
    digitalWrite(LED3_PIN, led3State);
  }

  //== PS4 Dpad UP button = 0x01 ==//
  if (ctl->buttons() == 0x01) {
    // code for when dpad up button is pushed
  }
  if (ctl->buttons() != 0x01) {
    // code for when dpad up button is released
  }

  //==PS4 Dpad DOWN button = 0x02==//
  if (ctl->buttons() == 0x02) {
    // code for when dpad down button is pushed
  }
  if (ctl->buttons() != 0x02) {
    // code for when dpad down button is released
  }

  //== PS4 Dpad LEFT button = 0x08 ==//
  if (ctl->buttons() == 0x08) {
    // code for when dpad left button is pushed
  }
  if (ctl->buttons() != 0x08) {
    // code for when dpad left button is released
  }

  //== PS4 Dpad RIGHT button = 0x04 ==//
  if (ctl->buttons() == 0x04) {
    // code for when dpad right button is pushed
  }
  if (ctl->buttons() != 0x04) {
    // code for when dpad right button is released
  }

  //== PS4 R1 trigger button = 0x0020 ==//
  if (ctl->buttons() == 0x0020) {
    // code for when R1 button is pushed
  }
  if (ctl->buttons() != 0x0020) {
    // code for when R1 button is released
  }

  //== PS4 R2 trigger button = 0x0080 ==//
  if (ctl->buttons() == 0x0080) {
    // code for when R2 button is pushed
  }
  if (ctl->buttons() != 0x0080) {
    // code for when R2 button is released
  }

  //== PS4 L1 trigger button = 0x0010 ==//
  if (ctl->buttons() == 0x0010) {
    // code for when L1 button is pushed
  }
  if (ctl->buttons() != 0x0010) {
    // code for when L1 button is released
  }

  //== PS4 L2 trigger button = 0x0040 ==//
  if (ctl->buttons() == 0x0040) {
    // code for when L2 button is pushed
    int L2value = ctl->brake();   // 0 to 1023

    if (L2value > 20) {  // deadzone so motor stays still when untouched
      // Map L2 pressure to motor speed
      int motorSpeed = map(L2value, 20, 1023, 80, 255);
      motorSpeed = constrain(motorSpeed, 0, 255);

      digitalWrite(DirectMotorDirPin, HIGH); // direction
      analogWrite(DirectMotorPWMPin, motorSpeed);
    } 
 
  }
  if (ctl->buttons() != 0x0040) {
    // code for when L2 button is released
    analogWrite(DirectMotorPWMPin, 0); // stop motor
  }

  //== LEFT JOYSTICK - X AXIS ==//
  if (ctl->axisX()) {
    // code for when right joystick moves along x-axis
  }

  //== LEFT JOYSTICK - Y AXIS ==//
  if (ctl->axisY()) {
  // code for when right joystick moves along y-axis
  }

  //== RIGHT JOYSTICK - UP ==//
  if (ctl->axisRY() <= -25) {
    // code for when left joystick is pushed up
    int motorSpeed = map(ctl->axisR Y(), -25, -508, 70, 255); //at position -25, the speed is 70; at position -508, the speed is 255

    digitalWrite(IN1pin, HIGH); //motor 1
    digitalWrite(IN2pin, LOW); 
    digitalWrite(IN3pin, HIGH); //motor2   
    digitalWrite(IN4pin, LOW);
    analogWrite(ENApin, motorspeed);
    analogWrite(ENBpin, motorspeed);
    }

  //== RIGHT JOYSTICK - DOWN ==//
  if (ctl->axisRY() >= 25) {
    // code for when left joystick is pushed down
    int motorSpeed = map(ctl->axisRY(), 25, 512, 70, 255); //at position 25, the speed is 70; at position 508, the speed is 255

    digitalWrite(IN1pin, LOW); //motor 1
    digitalWrite(IN2pin, HIGH); 
    digitalWrite(IN3pin, LOW); //motor2   
    digitalWrite(IN4pin, HIGH);
    analogWrite(ENApin, motorspeed);
    analogWrite(ENBpin, motorspeed);
  }

  //== RIGHT JOYSTICK - LEFT ==//
  if (ctl->axisRX() <= -25) {
    // code for when left joystick is pushed left
    int motorSpeed = map(ctl->axisRX(), -25, -508, 70, 255); //at position 25, the speed is 70; at position 508, the speed is 255

    digitalWrite(IN1pin, LOW); //motor 1
    digitalWrite(IN2pin, LOW); 
    digitalWrite(IN3pin, HIGH); //motor2   
    digitalWrite(IN4pin, LOW);
    analogWrite(ENApin, 0);
    analogWrite(ENBpin, motorspeed);
  }

  //== RIGHT JOYSTICK - RIGHT ==//
  if (ctl->axisRX() >= 25) {
    // code for when left joystick is pushed right
    int motorSpeed = map(ctl->axisRX(), 25, 512, 70, 255); //at position 25, the speed is 70; at position 508, the speed is 255

    digitalWrite(IN1pin, HIGH); //motor 1; direction pin 1
    digitalWrite(IN2pin, LOW); //direction pin 2
    digitalWrite(IN3pin, LOW); //motor2   
    digitalWrite(IN4pin, LOW); //direction pin 2
    analogWrite(ENApin, motorspeed);
    analogWrite(ENBpin, 0);
  }

  //== RIGHT  JOYSTICK DEADZONE ==//
  if (ctl->axisRY() > -25 && ctl->axisRY() < 25 && ctl->axisRX() > -25 && ctl->axisRX() < 25) {
    // code for when left joystick is at idle
    analogWrite(ENApin, 0); //writing the spin pins off
    analogWrite(ENBpin, 0);
  }
  dumpGamepad(ctl);
}

void processControllers() {
  for (auto myController : myControllers) {
    if (myController && myController->isConnected() && myController->hasData()) {
      if (myController->isGamepad()) {
         processGamepad(myController);
      }
      else {
        Serial.println("Unsupported controller");
      }
    }
  }
}

// Arduino setup function. Runs in CPU 1
void setup() {
  //pinMode(blueLED, OUTPUT);
  pinMode(LED1_PIN, OUTPUT);
  pinMode(IN1pin, OUTPUT);
  pinMode(IN2pin, OUTPUT);
  pinMode(ENApin, OUTPUT);
  pinMode(IN3pin, OUTPUT);
  pinMode(IN4pin, OUTPUT);
  pinMode(ENBpin, OUTPUT);
  
  pinMode(DirectMotorDirPin, OUTPUT);
  pinMode(DirectMotorPWMPin, OUTPUT);


  Serial.begin(115200);
  Serial.printf("Firmware: %s\n", BP32.firmwareVersion());
  const uint8_t* addr = BP32.localBdAddress();
  Serial.printf("BD Addr: %2X:%2X:%2X:%2X:%2X:%2X\n", addr[0], addr[1], addr[2], addr[3], addr[4], addr[5]);

  // Setup the Bluepad32 callbacks
  BP32.setup(&onConnectedController, &onDisconnectedController);

  // "forgetBluetoothKeys()" should be called when the user performs
  // a "device factory reset", or similar.
  // Calling "forgetBluetoothKeys" in setup() just as an example.
  // Forgetting Bluetooth keys prevents "paired" gamepads to reconnect.
  // But it might also fix some connection / re-connection issues.
  BP32.forgetBluetoothKeys();

  // Enables mouse / touchpad support for gamepads that support them.
  // When enabled, controllers like DualSense and DualShock4 generate two connected devices:
  // - First one: the gamepad
  // - Second one, which is a "virtual device", is a mouse.
  // By default, it is disabled.
  BP32.enableVirtualDevice(false);
}

// Arduino loop function. Runs in CPU 1.
void loop() {
  // This call fetches all the controllers' data.
  // Call this function in your main loop.
  bool dataUpdated = BP32.update();
  if (dataUpdated)
    processControllers();

    // The main loop must have some kind of "yield to lower priority task" event.
    // Otherwise, the watchdog will get triggered.
    // If your main loop doesn't have one, just add a simple `vTaskDelay(1)`.
    // Detailed info here:
    // https://stackoverflow.com/questions/66278271/task-watchdog-got-triggered-the-tasks-did-not-reset-the-watchdog-in-time

    // vTaskDelay(1);
  delay(150);
}
