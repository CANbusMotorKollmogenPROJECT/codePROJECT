#include <SPI.h>
#include <mcp2515.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

struct can_frame canMessage;
MCP2515 mcp2515(10);
LiquidCrystal_I2C lcd(0x27, 20, 4);

void setup() {
  Serial.begin(115200);
  mcp2515.reset();
  mcp2515.setBitrate(CAN_125KBPS);
  mcp2515.setNormalMode();
  lcd.init();      
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("CAN Receiver (UNO)");
  lcd.setCursor(0, 1);
  lcd.print("Status: Connected");
}

void loop() {
  if (mcp2515.readMessage(&canMessage) == MCP2515::ERROR_OK) {
    float outputValue = 0.0 + (canMessage.data[0] / 255.0) * (10.0 - 0.0);
    float torque1 = 0.0 + (outputValue / 10.0) * (1.11- 0.0);
    float torque2 = 0.0 + (outputValue / 10.0) * (0.35- 0.0);
    float torque3 = 0.0 + (outputValue / 10.0) * 0.25;
    float torque4 = 0.0 + torque3 * 0.8888;
    Serial.println(outputValue, 2);

    // แสดงค่าแรงดันบน LCD
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("CAN Receiver (UNO)");
    lcd.setCursor(0, 1);
    lcd.print("Analog Input:");
    lcd.setCursor(14, 1);
    lcd.print(outputValue, 2);
    lcd.print("V");
    lcd.setCursor(0, 2);
    lcd.print("Torque:");
    lcd.setCursor(9, 2);
    lcd.print(torque1, 2);
    lcd.print(" Nm");
    //lcd.setCursor(0, 3);
    //lcd.print("In-wheel:");
    //lcd.setCursor(10, 3);
    //lcd.print(torque2, 2);
    //lcd.print(" Nm");

    delay(100); // หน่วงเวลา
  }
}